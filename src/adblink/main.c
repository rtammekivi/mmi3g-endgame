#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <pthread.h>
#include <sched.h>
#include <signal.h>
#include <spawn.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/usbdi.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

#include "adb.h"
#include "aoa.h"

#define MAX_SVC 8
#define MAX_FWD 4
#define KEYGEN_PRIO 5
#define USB_CHUNK 16384
#define ATTACH_TRIES 3
#define TCP_NODELAY 0x01
#define USB_ALIVE_S 5
#define URB_ABORT_MS 1000
#define CLOSE_BUSY_MS 100
#define IN_QUIET_MS 8000
#define IN_AGAIN_MS 60000
#define AOA_LEAVE_MS 5000
#define AOA_HOLDOFF_MS 60000
#define AOA_KEPT_MS 30000
#define AA_OFF "/HBpersistence/aa_off"

struct forward {
	int port;
	char dest[32];
};

struct devslot {
	int present;
	unsigned gen, failed_gen, fails, aoa_gen, held_gen;
	struct timespec since;
	usbd_device_instance_t inst;
};

struct xfer_count {
	unsigned submitted, completed;
	unsigned long bytes;
};

struct xfer_pipe {
	struct usbd_pipe *pipe;
	struct usbd_urb *urb;
	uint8_t *buf;
	unsigned mps;
	int zlp_broken;
	int caller_busy;
	int io_pending;
};

static struct {
	struct usbd_connection *conn;
	struct usbd_device *dev;
	struct xfer_pipe *in, *out;
	unsigned mps;
	pthread_mutex_t usb_lock;
	pthread_cond_t usb_cond;
	int gone;
	int closing;
	int active_devno;
	usbd_device_instance_t inst;
	unsigned xfers;
	struct xfer_count count[2];

	struct adb_service svc[MAX_SVC];
	int nsvc;
	struct forward fwd[MAX_FWD];
	int nfwd;
	struct adb *adb;
	pthread_mutex_t adb_lock;
	const char *self;
	int aoa;
	int storage;
} g;

extern char **environ;

static struct devslot devs[128];
static pthread_mutex_t dev_lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t dev_cond = PTHREAD_COND_INITIALIZER;
static int key_made;
static struct timespec aoa_last;
static int aoa_kept;

static long mono_ms_since(const struct timespec *t)
{
	struct timespec now;

	clock_gettime(CLOCK_MONOTONIC, &now);
	return (now.tv_sec - t->tv_sec) * 1000 + (now.tv_nsec - t->tv_nsec) / 1000000;
}

static long aoa_held_locked(void)
{
	long ms;

	if ((!aoa_last.tv_sec && !aoa_last.tv_nsec) || aoa_kept)
		return -1;
	ms = mono_ms_since(&aoa_last);
	return ms < AOA_HOLDOFF_MS ? ms : -1;
}

static void urb_cb(struct usbd_urb *urb, struct usbd_pipe *pipe, void *handle)
{
	struct xfer_pipe *p = handle;

	(void)urb;
	(void)pipe;
	pthread_mutex_lock(&g.usb_lock);
	p->io_pending = 0;
	pthread_cond_broadcast(&g.usb_cond);
	pthread_mutex_unlock(&g.usb_lock);
}

static void deadline_in(struct timespec *ts, int ms)
{
	clock_gettime(CLOCK_MONOTONIC, ts);
	ts->tv_sec += ms / 1000;
	ts->tv_nsec += (long)(ms % 1000) * 1000000L;
	if (ts->tv_nsec >= 1000000000L) {
		ts->tv_sec++;
		ts->tv_nsec -= 1000000000L;
	}
}

static struct xfer_pipe *pipe_claim(struct xfer_pipe **slot, int *err)
{
	struct xfer_pipe *p;

	pthread_mutex_lock(&g.usb_lock);
	p = *slot;
	if (g.closing || g.gone || !p) {
		*err = ENODEV;
		p = NULL;
	} else if (p->caller_busy || p->io_pending) {
		*err = EBUSY;
		p = NULL;
	} else {
		p->caller_busy = 1;
		*err = EOK;
	}
	pthread_mutex_unlock(&g.usb_lock);
	return p;
}

static void pipe_release(struct xfer_pipe *p)
{
	pthread_mutex_lock(&g.usb_lock);
	p->caller_busy = 0;
	pthread_cond_broadcast(&g.usb_cond);
	pthread_mutex_unlock(&g.usb_lock);
}

static int pipe_xfer(struct xfer_pipe *p, uint32_t dir, uint32_t len, uint32_t *got, int timeout_ms)
{
	struct xfer_count *count = &g.count[dir & URB_DIR_IN ? 0 : 1];
	uint32_t status = 0, n = 0;
	struct timespec deadline;
	int rc, timed_out = 0, stop;

	rc = usbd_setup_bulk(p->urb, dir, p->buf, len);
	if (rc != EOK)
		return rc;
	pthread_mutex_lock(&g.usb_lock);
	if (g.closing || g.gone) {
		pthread_mutex_unlock(&g.usb_lock);
		return ENODEV;
	}
	p->io_pending = 1;
	count->submitted++;
	pthread_mutex_unlock(&g.usb_lock);
	rc = usbd_io(p->urb, p->pipe, urb_cb, p, USBD_TIME_INFINITY);
	pthread_mutex_lock(&g.usb_lock);
	if (rc != EOK) {
		p->io_pending = 0;
		pthread_cond_broadcast(&g.usb_cond);
		pthread_mutex_unlock(&g.usb_lock);
		return rc;
	}
	if (timeout_ms)
		deadline_in(&deadline, timeout_ms);
	while (p->io_pending && !g.closing && !g.gone) {
		if (!timeout_ms)
			pthread_cond_wait(&g.usb_cond, &g.usb_lock);
		else if (pthread_cond_timedwait(&g.usb_cond, &g.usb_lock, &deadline) == ETIMEDOUT) {
			timed_out = 1;
			break;
		}
	}
	if (p->io_pending) {
		pthread_mutex_unlock(&g.usb_lock);
		usbd_abort_pipe(p->pipe);
		pthread_mutex_lock(&g.usb_lock);
		deadline_in(&deadline, URB_ABORT_MS);
		while (p->io_pending) {
			if (pthread_cond_timedwait(&g.usb_cond, &g.usb_lock, &deadline) == ETIMEDOUT) {
				pthread_mutex_unlock(&g.usb_lock);
				logmsg("usb: an aborted transfer did not end in %u ms", URB_ABORT_MS);
				return -1;
			}
		}
		stop = g.closing || g.gone;
		pthread_mutex_unlock(&g.usb_lock);
		return !stop && timed_out ? ETIMEDOUT : -1;
	}
	g.xfers++;
	count->completed++;
	pthread_mutex_unlock(&g.usb_lock);
	rc = usbd_urb_status(p->urb, &status, &n);
	if (rc != EOK)
		return rc;
	count->bytes += n;
	if (got)
		*got = n;
	return (status & USBD_URB_STATUS_MASK) == USBD_STATUS_CMP ? EOK : (int)status;
}

static int t_send(void *ctx, const void *p, size_t len)
{
	const uint8_t *d = p;
	struct xfer_pipe *out;
	size_t done = 0;
	int rc;

	(void)ctx;
	out = pipe_claim(&g.out, &rc);
	if (!out) {
		logmsg("bulk out failed: %d", rc);
		return -1;
	}
	while (done < len) {
		uint32_t n = len - done > USB_CHUNK ? USB_CHUNK : len - done;

		memcpy(out->buf, d + done, n);
		rc = pipe_xfer(out, URB_DIR_OUT, n, NULL, 5000);
		if (rc != EOK) {
			logmsg("bulk out failed: %d", rc);
			pipe_release(out);
			return -1;
		}
		done += n;
	}
	if (len && out->mps && len % out->mps == 0 && !out->zlp_broken) {
		rc = pipe_xfer(out, URB_DIR_OUT, 0, NULL, 1000);
		if (rc != EOK) {
			logmsg("zero-length packet failed: %d", rc);
			if (rc != ETIMEDOUT) {
				pipe_release(out);
				return -1;
			}
			out->zlp_broken = 1;
		}
	}
	pipe_release(out);
	return (int)len;
}

static const char *pipe_state(const struct xfer_pipe *p)
{
	return !p ? "closed" : p->io_pending ? "outstanding" : p->caller_busy ? "claimed" : "idle";
}

static void usb_watch(void)
{
	static struct xfer_count last[2];
	static uint64_t since[2], next;
	static int quiet;
	struct xfer_count now[2];
	const char *state[2];
	struct timespec ts;
	uint64_t t;
	int i, open, waiting;

	clock_gettime(CLOCK_MONOTONIC, &ts);
	t = (uint64_t)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
	pthread_mutex_lock(&g.usb_lock);
	memcpy(now, g.count, sizeof(now));
	state[0] = pipe_state(g.in);
	state[1] = pipe_state(g.out);
	open = g.in && !g.closing && !g.gone;
	waiting = open && g.in->io_pending;
	pthread_mutex_unlock(&g.usb_lock);
	for (i = 0; i < 2; i++)
		if (now[i].completed != last[i].completed || !since[i]) {
			if (!i && quiet)
				logmsg("usb in: data again after %lu ms", (unsigned long)(t - since[0]));
			if (!i)
				quiet = 0;
			last[i] = now[i];
			since[i] = t;
		}
	if (!open) {
		since[0] = t;
		quiet = 0;
		return;
	}
	if (t - since[0] < IN_QUIET_MS || (quiet && t < next))
		return;
	quiet = 1;
	next = t + IN_AGAIN_MS;
	logmsg("usb in: nothing from the phone for %lu ms%s: in %s (%u submitted, %u completed, %lu bytes), out %s (%u "
	       "submitted, %u completed, %lu bytes, the last %lu ms ago)",
	       (unsigned long)(t - since[0]), waiting ? "" : ", no transfer waiting for it", state[0], now[0].submitted,
	       now[0].completed, now[0].bytes, state[1], now[1].submitted, now[1].completed, now[1].bytes,
	       (unsigned long)(t - since[1]));
}

static void t_log(void *ctx, const char *msg)
{
	(void)ctx;
	logmsg("adb: %s", msg);
}

static void *forward_thread(void *arg)
{
	const struct forward *f = arg;
	struct sockaddr_in sa;
	int s, c, h, one = 1;

	s = socket(AF_INET, SOCK_STREAM, 0);
	if (s < 0)
		return NULL;
	own_fd(s, 0);
	setsockopt(s, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one));
	memset(&sa, 0, sizeof(sa));
	sa.sin_len = sizeof(sa);
	sa.sin_family = AF_INET;
	sa.sin_port = htons(f->port);
	sa.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
	if (bind(s, (struct sockaddr *)&sa, sizeof(sa)) < 0 || listen(s, 4) < 0) {
		logmsg("forward 127.0.0.1:%d: %s", f->port, strerror(errno));
		close(s);
		return NULL;
	}
	logmsg("forward 127.0.0.1:%d to the phone's %s", f->port, f->dest);
	for (;;) {
		c = accept(s, NULL, NULL);
		if (c < 0) {
			if (errno != EINTR)
				delay(100);
			continue;
		}
		setsockopt(c, IPPROTO_TCP, TCP_NODELAY, &one, sizeof(one));
		h = -1;
		pthread_mutex_lock(&g.adb_lock);
		if (g.adb && adb_online(g.adb)) {
			h = chan_socket(c);
			if (h >= 0 && adb_connect(g.adb, f->dest, h, c, c) < 0) {
				chan_reap(NULL, h);
				h = -2;
			}
		}
		pthread_mutex_unlock(&g.adb_lock);
		if (h == -1) {
			logmsg("forward %d: no phone session", f->port);
			close(c);
		}
	}
	return NULL;
}

static int forward_parse(struct forward *f, const char *arg)
{
	char *e;

	f->port = strtol(arg, &e, 10);
	if (f->port <= 0 || f->port > 65535 || *e != '=' || !e[1] || strlen(e + 1) >= sizeof(f->dest))
		return -1;
	strcpy(f->dest, e + 1);
	return 0;
}

static int is_adb(const usbd_device_instance_t *inst)
{
	return inst->ident.dclass == 0xff && inst->ident.subclass == 0x42 && inst->ident.protocol == 1;
}

static void insertion(struct usbd_connection *c, usbd_device_instance_t *inst)
{
	struct devslot *d = &devs[inst->devno & 127];

	(void)c;
	logmsg("usb insert devno %u gen %u %04x:%04x class %x/%x/%x if %u", inst->devno, inst->generation,
	       inst->ident.vendor, inst->ident.device, inst->ident.dclass, inst->ident.subclass, inst->ident.protocol,
	       inst->iface);
	if (inst->ident.dclass == 9)
		return;
	pthread_mutex_lock(&dev_lock);
	if (!d->present) {
		d->present = 1;
		d->gen++;
		d->fails = 0;
		d->inst = *inst;
		clock_gettime(CLOCK_MONOTONIC, &d->since);
	} else if (is_adb(inst) && !is_adb(&d->inst))
		d->inst = *inst;
	pthread_cond_signal(&dev_cond);
	pthread_mutex_unlock(&dev_lock);
}

static void removal(struct usbd_connection *c, usbd_device_instance_t *inst)
{
	struct devslot *d = &devs[inst->devno & 127];
	long ms;

	(void)c;
	logmsg("usb remove devno %u gen %u %04x:%04x", inst->devno, inst->generation, inst->ident.vendor,
	       inst->ident.device);
	pthread_mutex_lock(&dev_lock);
	if (d->present && AOA_IS_ACCESSORY(d->inst.ident.vendor, d->inst.ident.device) &&
	    (ms = mono_ms_since(&d->since)) >= AOA_KEPT_MS && !aoa_kept) {
		aoa_kept = 1;
		logmsg("aoa: accessory devno %u stayed %ld ms", inst->devno, ms);
	}
	d->present = 0;
	if ((int)inst->devno == g.active_devno) {
		pthread_mutex_lock(&g.usb_lock);
		g.gone = 1;
		pthread_cond_broadcast(&g.usb_cond);
		pthread_mutex_unlock(&g.usb_lock);
	}
	pthread_mutex_unlock(&dev_lock);
}

static void event(struct usbd_connection *c, usbd_device_instance_t *inst, uint16_t type)
{
	(void)c;
	(void)inst;
	(void)type;
}

static int pick(unsigned *gen, int usbfd)
{
	struct timespec ts;
	struct stat st;
	int i, idle = 0;

	pthread_mutex_lock(&dev_lock);
	for (;;) {
		if (key_made) {
			key_made = 0;
			auth_refresh();
		}
		for (i = 0; i < 128; i++) {
			if (devs[i].present && devs[i].held_gen == devs[i].gen && devs[i].failed_gen == devs[i].gen &&
			    aoa_held_locked() < 0) {
				logmsg("aoa: hold-off over, asking devno %u again", i);
				devs[i].failed_gen = devs[i].held_gen = 0;
			}
			if (devs[i].present && devs[i].failed_gen != devs[i].gen)
				break;
		}
		if (i < 128 && auth_ready())
			break;
		if (usbfd >= 0 && fstat(usbfd, &st) < 0) {
			pthread_mutex_unlock(&dev_lock);
			return 0;
		}
		if (!idle)
			logmsg(i < 128 ? "idle: a device is there, waiting for the first key" :
					 "idle: waiting for a USB device");
		idle = 1;
		clock_gettime(CLOCK_REALTIME, &ts);
		ts.tv_sec += USB_ALIVE_S;
		pthread_cond_timedwait(&dev_cond, &dev_lock, &ts);
	}
	g.inst = devs[i].inst;
	g.active_devno = g.inst.devno;
	pthread_mutex_lock(&g.usb_lock);
	g.gone = 0;
	pthread_mutex_unlock(&g.usb_lock);
	*gen = devs[i].gen;
	pthread_mutex_unlock(&dev_lock);
	if (idle)
		logmsg("woken for devno %u gen %u", g.inst.devno, *gen);
	return 1;
}

static void attempt_failed(unsigned gen, int permanent)
{
	struct devslot *d = &devs[g.inst.devno & 127];

	pthread_mutex_lock(&dev_lock);
	if (d->gen == gen && (permanent || ++d->fails >= ATTACH_TRIES)) {
		d->failed_gen = gen;
		logmsg("ignoring devno %u until it is replugged", g.inst.devno);
	}
	g.active_devno = -1;
	pthread_mutex_unlock(&dev_lock);
}

static int close_retry(int (*fn)(void *), void *arg)
{
	int rc = EBUSY, waited = 0;

	while ((rc = fn(arg)) == EBUSY && waited < CLOSE_BUSY_MS) {
		delay(5);
		waited += 5;
	}
	return rc;
}

static int close_pipe_fn(void *p)
{
	return usbd_close_pipe(p);
}

static int detach_dev_fn(void *p)
{
	return usbd_detach(p);
}

static int open_adb(void)
{
	struct usbd_desc_node *dev_node, *cfg_node, *if_node = NULL, *ep_node;
	usbd_descriptors_t *d;
	struct usbd_pipe *pin = NULL, *pout = NULL;
	struct xfer_pipe *in = NULL, *out = NULL;
	unsigned mps = 0, ifnum = 0;
	int i, j, rc, pass, found;

	g.storage = g.inst.ident.dclass == 8;
	for (pass = 0;; pass++) {
		rc = usbd_attach(g.conn, &g.inst, 0, &g.dev);
		if (rc == EBUSY && !pass && AOA_IS_ACCESSORY(g.inst.ident.vendor, g.inst.ident.device) &&
		    !is_adb(&g.inst)) {
			logmsg("devno %u interface %u is held, attaching the accessory's adb interface 1", g.inst.devno,
			       g.inst.iface);
			g.inst.iface = 1;
			g.inst.ident.dclass = 0xff;
			g.inst.ident.subclass = 0x42;
			g.inst.ident.protocol = 1;
			rc = usbd_attach(g.conn, &g.inst, 0, &g.dev);
			pass = 1;
		}
		if (rc != EOK) {
			logmsg("attach devno %u gen %u if %u failed: %d %s", g.inst.devno, g.inst.generation,
			       g.inst.iface, rc, strerror(rc));
			g.dev = NULL;
			return -1;
		}
		if (!usbd_parse_descriptors(g.dev, NULL, USB_DESC_DEVICE, 0, &dev_node) ||
		    !usbd_parse_descriptors(g.dev, dev_node, USB_DESC_CONFIGURATION, 0, &cfg_node)) {
			logmsg("no configuration descriptor");
			return -1;
		}
		found = 0;
		for (i = 0; i < 16 && !found; i++) {
			d = usbd_parse_descriptors(g.dev, cfg_node, USB_DESC_INTERFACE, i, &if_node);
			if (!d)
				break;
			if (!pass)
				logmsg("interface %u class %x/%x/%x", d->interface.bInterfaceNumber,
				       d->interface.bInterfaceClass, d->interface.bInterfaceSubClass,
				       d->interface.bInterfaceProtocol);
			if (d->interface.bInterfaceClass == 8)
				g.storage = 1;
			if (d->interface.bInterfaceClass != 0xff || d->interface.bInterfaceSubClass != 0x42 ||
			    d->interface.bInterfaceProtocol != 0x01)
				continue;
			ifnum = d->interface.bInterfaceNumber;
			found = 1;
		}
		if (!found) {
			logmsg("no adb interface with bulk pipes");
			return -2;
		}
		if (pass || (is_adb(&g.inst) && g.inst.iface == ifnum))
			break;
		logmsg("devno %u was reported as interface %u class %x/%x/%x, attaching its adb interface %u instead",
		       g.inst.devno, g.inst.iface, g.inst.ident.dclass, g.inst.ident.subclass, g.inst.ident.protocol,
		       ifnum);
		if (close_retry(detach_dev_fn, g.dev) == EBUSY) {
			logmsg("usb: the device stays busy, its attachment is kept");
			g.dev = NULL;
			return -1;
		}
		g.dev = NULL;
		g.inst.iface = ifnum;
		g.inst.ident.dclass = 0xff;
		g.inst.ident.subclass = 0x42;
		g.inst.ident.protocol = 1;
	}
	for (j = 0; j < 4; j++) {
		struct usbd_pipe **pp;

		d = usbd_parse_descriptors(g.dev, if_node, USB_DESC_ENDPOINT, j, &ep_node);
		if (!d)
			break;
		if ((d->endpoint.bmAttributes & 3) != 2)
			continue;
		pp = (d->endpoint.bEndpointAddress & 0x80) ? &pin : &pout;
		if (!(d->endpoint.bEndpointAddress & 0x80))
			mps = d->endpoint.wMaxPacketSize;
		rc = usbd_open_pipe(g.dev, d, pp);
		logmsg("endpoint %02x mps %u open: %d", d->endpoint.bEndpointAddress, d->endpoint.wMaxPacketSize, rc);
	}
	if (!pin || !pout) {
		if (pin)
			usbd_close_pipe(pin);
		if (pout)
			usbd_close_pipe(pout);
		logmsg("no adb interface with bulk pipes");
		return -2;
	}
	in = calloc(1, sizeof(*in));
	out = calloc(1, sizeof(*out));
	if (!in || !out) {
		free(in);
		free(out);
		usbd_close_pipe(pin);
		usbd_close_pipe(pout);
		logmsg("usb pipe allocation failed");
		return -1;
	}
	in->pipe = pin;
	out->pipe = pout;
	out->mps = mps;
	in->urb = usbd_alloc_urb(NULL);
	out->urb = usbd_alloc_urb(NULL);
	in->buf = usbd_alloc(USB_CHUNK);
	out->buf = usbd_alloc(USB_CHUNK);
	g.in = in;
	g.out = out;
	g.mps = mps;
	if (!in->urb || !out->urb || !in->buf || !out->buf) {
		logmsg("usb buffer allocation failed");
		return -1;
	}
	pthread_mutex_lock(&g.usb_lock);
	g.closing = 0;
	pthread_mutex_unlock(&g.usb_lock);
	return 0;
}

static int pipe_close(struct xfer_pipe *p)
{
	int pending;

	if (!p)
		return 0;
	pthread_mutex_lock(&g.usb_lock);
	pending = p->io_pending;
	pthread_mutex_unlock(&g.usb_lock);
	if (pending) {
		logmsg("usb: a transfer never ended, its memory is kept");
		return -1;
	}
	if (p->pipe && close_retry(close_pipe_fn, p->pipe) == EBUSY) {
		logmsg("usb: a pipe stays busy, its transfer memory is kept");
		return -1;
	}
	if (p->urb)
		usbd_free_urb(p->urb);
	if (p->buf)
		usbd_free(p->buf);
	free(p);
	return 0;
}

static void close_adb(void)
{
	struct xfer_pipe *in, *out;
	int kept;

	pthread_mutex_lock(&g.usb_lock);
	g.closing = 1;
	pthread_cond_broadcast(&g.usb_cond);
	while ((g.in && g.in->caller_busy) || (g.out && g.out->caller_busy))
		pthread_cond_wait(&g.usb_cond, &g.usb_lock);
	in = g.in;
	out = g.out;
	g.in = g.out = NULL;
	pthread_mutex_unlock(&g.usb_lock);
	kept = pipe_close(in) < 0;
	kept |= pipe_close(out) < 0;
	if (g.dev && (kept || close_retry(detach_dev_fn, g.dev) == EBUSY))
		logmsg("usb: the device stays busy, its attachment is kept");
	g.dev = NULL;
	g.mps = 0;
}

static int control(struct usbd_pipe *pipe, uint32_t dir, uint8_t req, uint8_t rtype, uint16_t index, void *data,
		   uint32_t len)
{
	struct usbd_urb *urb = usbd_alloc_urb(NULL);
	uint8_t *buf = usbd_alloc(256);
	uint32_t got = 0, status = 0;
	int rc, st = EOK, gone, tries;

	if (!urb || !buf || len > 256) {
		rc = ENOMEM;
		goto out;
	}
	if (len && !(dir & URB_DIR_IN))
		memcpy(buf, data, len);
	rc = usbd_setup_vendor(urb, dir, req, rtype, 0, index, buf, len);
	if (rc != EOK)
		goto out;
	pthread_mutex_lock(&g.usb_lock);
	gone = g.gone;
	pthread_mutex_unlock(&g.usb_lock);
	if (gone) {
		rc = ENODEV;
		goto out;
	}
	rc = usbd_io(urb, pipe, NULL, NULL, USBD_TIME_DEFAULT);
	for (tries = 0; rc == EOK && (st = usbd_urb_status(urb, &status, &got)) == EBUSY && tries < 10; tries++)
		delay(100);
	logmsg("usb: control request %u index %u: io %d, status %d %#x, %u of %u bytes", req, index, rc, st,
	       (unsigned)status, (unsigned)got, (unsigned)len);
	if (rc == EOK)
		rc = st;
	if (rc == EOK && (status & USBD_URB_STATUS_MASK) != USBD_STATUS_CMP)
		rc = EIO;
	if (rc == EOK && (dir & URB_DIR_IN))
		memcpy(data, buf, got < len ? got : len);
out:
	if (buf)
		usbd_free(buf);
	if (urb)
		usbd_free_urb(urb);
	return rc;
}

static usbd_descriptors_t *control_endpoint(void)
{
	struct usbd_desc_node *dev_node, *cfg_node, *if_node, *ep_node;
	usbd_descriptors_t *d;
	int i;

	if (!usbd_parse_descriptors(g.dev, NULL, USB_DESC_DEVICE, 0, &dev_node) ||
	    !usbd_parse_descriptors(g.dev, dev_node, USB_DESC_CONFIGURATION, 0, &cfg_node) ||
	    !usbd_parse_descriptors(g.dev, cfg_node, USB_DESC_INTERFACE, 0, &if_node))
		return NULL;
	for (i = 0; (d = usbd_parse_descriptors(g.dev, if_node, USB_DESC_ENDPOINT, i, &ep_node)); i++)
		if ((d->endpoint.bmAttributes & 3) == 0)
			return d;
	return usbd_parse_descriptors(g.dev, NULL, USB_DESC_DEVICE, 0, &dev_node);
}

static const char *aoa_else(int adb)
{
	return adb ? "adb only" : "left alone";
}

static int aoa_wanted(unsigned gen, int adb)
{
	struct devslot *d = &devs[g.inst.devno & 127];
	long ms;
	int want;

	if (!g.aoa || AOA_IS_ACCESSORY(g.inst.ident.vendor, g.inst.ident.device) ||
	    access("/tmp/adblink.noaoa", F_OK) == 0)
		return 0;
	pthread_mutex_lock(&dev_lock);
	ms = aoa_held_locked();
	if (ms >= 0) {
		if (!adb && d->gen == gen)
			d->held_gen = gen;
		pthread_mutex_unlock(&dev_lock);
		logmsg("aoa: devno %u switched %ld ms ago without a lasting accessory session, %s", g.inst.devno, ms,
		       adb ? "adb only" : "asking again after the hold-off");
		return 0;
	}
	want = d->gen == gen && d->aoa_gen != gen;
	d->aoa_gen = gen;
	if (want) {
		clock_gettime(CLOCK_MONOTONIC, &aoa_last);
		aoa_kept = 0;
	}
	pthread_mutex_unlock(&dev_lock);
	return want;
}

static int aoa_plain(unsigned gen)
{
	const char *why = NULL;

	if (!g.aoa || AOA_IS_ACCESSORY(g.inst.ident.vendor, g.inst.ident.device))
		return 0;
	if (g.inst.ident.vendor == 0x05ac)
		why = "an Apple device";
	else if (g.inst.ident.vendor == 0x0b95)
		why = "an ASIX network adapter";
	else if (g.storage)
		why = "mass storage";
	else if (access(AA_OFF, F_OK) == 0)
		why = "without adb and Android Auto is off (" AA_OFF ")";
	if (why) {
		logmsg("aoa: devno %u %04x:%04x is %s, not asked", g.inst.devno, g.inst.ident.vendor,
		       g.inst.ident.device, why);
		return 0;
	}
	return aoa_wanted(gen, 0);
}

static int aoa_switch(int adb)
{
	struct usbd_pipe *pipe = NULL;
	usbd_descriptors_t *ep = control_endpoint();
	struct timespec deadline;
	uint8_t ver[2] = { 0, 0 };
	unsigned i;
	int rc, gone;

	rc = ep ? usbd_open_pipe(g.dev, ep, &pipe) : ENODEV;
	if (rc != EOK) {
		logmsg("aoa: devno %u: no control pipe: %d", g.inst.devno, rc);
		return 0;
	}
	rc = control(pipe, URB_DIR_IN | URB_SHORT_XFER_OK, AOA_GET_PROTOCOL, 0xc0, 0, ver, 2);
	if (rc != EOK || !(ver[0] | ver[1] << 8)) {
		logmsg("aoa: devno %u %04x:%04x does not speak AOA (%d), %s", g.inst.devno, g.inst.ident.vendor,
		       g.inst.ident.device, rc, aoa_else(adb));
		close_retry(close_pipe_fn, pipe);
		return 0;
	}
	logmsg("aoa: devno %u %04x:%04x speaks AOA %d, switching it to accessory mode", g.inst.devno,
	       g.inst.ident.vendor, g.inst.ident.device, ver[0] | ver[1] << 8);
	for (i = 0; i < sizeof(aoa_strings) / sizeof(aoa_strings[0]) && rc == EOK; i++)
		rc = control(pipe, URB_DIR_OUT, AOA_SEND_STRING, 0x40, i, (void *)aoa_strings[i],
			     strlen(aoa_strings[i]) + 1);
	if (rc != EOK) {
		logmsg("aoa: devno %u: string %u failed: %d, %s", g.inst.devno, i - 1, rc, aoa_else(adb));
		close_retry(close_pipe_fn, pipe);
		return 0;
	}
	rc = control(pipe, URB_DIR_OUT, AOA_START, 0x40, 0, NULL, 0);
	logmsg("aoa: devno %u: start: %d", g.inst.devno, rc);
	close_retry(close_pipe_fn, pipe);
	pthread_mutex_lock(&g.usb_lock);
	deadline_in(&deadline, AOA_LEAVE_MS);
	while (!g.gone && pthread_cond_timedwait(&g.usb_cond, &g.usb_lock, &deadline) != ETIMEDOUT)
		;
	gone = g.gone;
	pthread_mutex_unlock(&g.usb_lock);
	if (gone)
		logmsg("aoa: devno %u left, waiting for it as an accessory", g.inst.devno);
	else
		logmsg("aoa: devno %u is still there after %u ms, %s", g.inst.devno, AOA_LEAVE_MS, aoa_else(adb));
	return gone;
}

static void run_session(void)
{
	struct adb_ops ops;
	const char *rev[MAX_SVC];
	struct adb *a;
	int i, heard = 0, online = 0;

	memset(&ops, 0, sizeof(ops));
	ops.mps = g.mps;
	ops.pubkey = auth_begin();
	ops.send = t_send;
	ops.sign = auth_sign;
	ops.open = chan_open;
	ops.shut = chan_shut;
	ops.stop = chan_stop;
	ops.reap = chan_reap;
	ops.log = t_log;
	for (i = 0; i < g.nsvc; i++)
		rev[i] = g.svc[i].spec;
	a = adb_new(&ops, rev, g.nsvc);
	if (!a) {
		logmsg("no adb session state");
		return;
	}
	pthread_mutex_lock(&g.adb_lock);
	g.adb = a;
	pthread_mutex_unlock(&g.adb_lock);
	pthread_mutex_lock(&g.usb_lock);
	g.xfers = 0;
	pthread_mutex_unlock(&g.usb_lock);
	logmsg("session start, mps %u", g.mps);
	if (adb_start(a) < 0) {
		logmsg("adb start failed");
		pthread_mutex_lock(&g.usb_lock);
		g.closing = 1;
		pthread_cond_broadcast(&g.usb_cond);
		pthread_mutex_unlock(&g.usb_lock);
		pthread_mutex_lock(&g.adb_lock);
		g.adb = NULL;
		pthread_mutex_unlock(&g.adb_lock);
		adb_free(a);
		return;
	}
	for (;;) {
		struct xfer_pipe *in;
		uint32_t got = 0, want = adb_want(a);
		int rc, feed_rc = 0;

		if (want > USB_CHUNK)
			want = USB_CHUNK;
		in = pipe_claim(&g.in, &rc);
		if (!in)
			break;
		rc = pipe_xfer(in, URB_DIR_IN | URB_SHORT_XFER_OK, want, &got, heard ? 0 : 5000);
		if (rc == EOK) {
			heard |= got > 0;
			feed_rc = adb_feed(a, in->buf, got);
		}
		pipe_release(in);
		if (rc == ETIMEDOUT && !heard) {
			logmsg("no answer from the phone, CNXN again");
			if (adb_start(a) < 0)
				break;
			continue;
		}
		if (rc != EOK) {
			logmsg("bulk in failed: %d", rc);
			break;
		}
		if (feed_rc < 0) {
			logmsg("protocol error");
			break;
		}
		if (!online && adb_online(a)) {
			online = 1;
			auth_accepted();
		}
	}
	pthread_mutex_lock(&g.usb_lock);
	g.closing = 1;
	pthread_cond_broadcast(&g.usb_cond);
	pthread_mutex_unlock(&g.usb_lock);
	pthread_mutex_lock(&g.adb_lock);
	g.adb = NULL;
	pthread_mutex_unlock(&g.adb_lock);
	adb_free(a);
	logmsg("usb: %u transfers", g.xfers);
}

static int put(const char *path, const void *data, size_t n, int mode)
{
	char tmp[256];
	int fd, ok;

	snprintf(tmp, sizeof(tmp), "%s.tmp", path);
	fd = open(tmp, O_WRONLY | O_CREAT | O_TRUNC, mode);
	ok = fd >= 0 && write(fd, data, n) == (ssize_t)n && fsync(fd) == 0;
	if (fd >= 0)
		close(fd);
	if (ok && rename(tmp, path) == 0)
		return 0;
	logmsg("keygen: writing %s failed: %s", path, strerror(errno));
	unlink(tmp);
	return -1;
}

static unsigned ms_since(const struct timespec *t0)
{
	struct timespec t;

	clock_gettime(CLOCK_REALTIME, &t);
	return (t.tv_sec - t0->tv_sec) * 1000 + (t.tv_nsec - t0->tv_nsec) / 1000000;
}

static int generate(const char *path)
{
	struct pool pool;
	struct timespec t0;
	uint8_t key[RSA_KEY], token[20], sig[4 * RSA_WORDS];
	char pub[RSA_PUB + 2], pubpath[256], sources[160];
	unsigned tried, tested, ms;
	int prio = getprio(0);
	clock_t cpu;

	setprio(0, KEYGEN_PRIO);
	logmsg("keygen: making an RSA-2048 key for %s at priority %d", path, getprio(0));
	clock_gettime(CLOCK_REALTIME, &t0);
	memset(&pool, 0, sizeof(pool));
	pool_seed(&pool, sources, sizeof(sources));
	logmsg("keygen: random numbers from %s, gathered in %u ms", sources, ms_since(&t0));
	clock_gettime(CLOCK_REALTIME, &t0);
	cpu = clock();
	if (rsa_generate(key, pool_random, &pool, &tried, &tested) < 0) {
		logmsg("keygen: no key came out, nothing written");
		return 1;
	}
	ms = ms_since(&t0);
	cpu = clock() - cpu;
	logmsg("keygen: key made in %u.%03u s, %u ms of CPU: %u numbers tried, %u prime tests", ms / 1000, ms % 1000,
	       (unsigned)(cpu / (CLOCKS_PER_SEC / 1000)), tried, tested);
	clock_gettime(CLOCK_REALTIME, &t0);
	pool_random(&pool, token, sizeof(token));
	if (rsa_sign_sha1(key, token, sizeof(token), sig) != sizeof(sig) || rsa_verify_sha1(key, token, sig) < 0 ||
	    rsa_public(key, pub, RSA_PUB) < 0) {
		logmsg("keygen: the new key does not sign, nothing written");
		return 1;
	}
	logmsg("keygen: signed and checked with the new key in %u ms", ms_since(&t0));
	setprio(0, prio);
	if (auth_is_key(path)) {
		logmsg("keygen: %s is there by now, kept", path);
		return 0;
	}
	strcat(pub, "\n");
	snprintf(pubpath, sizeof(pubpath), "%s.pub", path);
	if (put(pubpath, pub, strlen(pub), 0644) < 0 || put(path, key, sizeof(key), 0600) < 0)
		return 1;
	logmsg("keygen: %s and %s written", path, pubpath);
	return 0;
}

static void *keygen_wait(void *arg)
{
	pid_t pid = (pid_t)(intptr_t)arg;
	int st = 0;

	while (waitpid(pid, &st, 0) < 0 && errno == EINTR)
		;
	if (WIFEXITED(st))
		logmsg("keygen: process %d ended with %d", (int)pid, WEXITSTATUS(st));
	else
		logmsg("keygen: process %d died, status 0x%x", (int)pid, st);
	pthread_mutex_lock(&dev_lock);
	key_made = 1;
	pthread_cond_signal(&dev_cond);
	pthread_mutex_unlock(&dev_lock);
	return NULL;
}

static void keygen_start(const char *path)
{
	char *argv[] = { (char *)g.self, "-g", (char *)path, NULL };
	struct inheritance inh;
	pthread_t t;
	pid_t pid;

	memset(&inh, 0, sizeof(inh));
	pid = spawnp(g.self, 0, NULL, &inh, argv, environ);
	if (pid <= 0) {
		logmsg("keygen: cannot start %s: %s", g.self, strerror(errno));
		return;
	}
	logmsg("keygen: no key in %s, process %d makes one", path, (int)pid);
	pthread_create(&t, NULL, keygen_wait, (void *)(intptr_t)pid);
}

static void usage(void)
{
	logmsg("usage: adblink [-a] [-d device key] [-r phoneport=pty|sh|xfer|mmiport]..."
	       " [-f mmiport=tcp:phoneport]...");
	logmsg("       adblink -g <new key file>");
	exit(2);
}

int main(int argc, char **argv)
{
	usbd_device_ident_t ident = {
		USBD_CONNECT_WILDCARD, USBD_CONNECT_WILDCARD, USBD_CONNECT_WILDCARD,
		USBD_CONNECT_WILDCARD, USBD_CONNECT_WILDCARD,
	};
	usbd_funcs_t funcs = { _USBDI_NFUNCS, insertion, removal, event };
	usbd_connect_parm_t parm;
	pthread_condattr_t attr;
	struct timespec t0;
	const char *device = "/HBpersistence/adbkey";
	unsigned gen;
	int i, rc, usbfd, gone;

	if (argc == 3 && !strcmp(argv[1], "-g"))
		return generate(argv[2]);
	g.self = argv[0];
	for (i = 1; i < argc; i++) {
		if (!strcmp(argv[i], "-a"))
			g.aoa = 1;
		else if (!strcmp(argv[i], "-d") && i + 1 < argc && *argv[i + 1])
			device = argv[++i];
		else if (!strcmp(argv[i], "-r") && i + 1 < argc && g.nsvc < MAX_SVC) {
			if (adb_service_parse(&g.svc[g.nsvc], argv[++i]) < 0)
				usage();
			g.nsvc++;
		} else if (!strcmp(argv[i], "-f") && i + 1 < argc && g.nfwd < MAX_FWD) {
			if (forward_parse(&g.fwd[g.nfwd], argv[++i]) < 0)
				usage();
			g.nfwd++;
		} else
			usage();
	}
	if (!g.nsvc) {
		adb_service_parse(&g.svc[g.nsvc++], "2323=pty");
		adb_service_parse(&g.svc[g.nsvc++], "2324=sh");
		adb_service_parse(&g.svc[g.nsvc++], "2326=xfer");
	}
	signal(SIGPIPE, SIG_IGN);
	if (auth_start(device))
		keygen_start(device);

	cksum_init();
	chan_services(g.svc, g.nsvc);
	pthread_mutex_init(&g.usb_lock, NULL);
	pthread_condattr_init(&attr);
	pthread_condattr_setclock(&attr, CLOCK_MONOTONIC);
	pthread_cond_init(&g.usb_cond, &attr);
	pthread_condattr_destroy(&attr);
	pthread_mutex_init(&g.adb_lock, NULL);
	g.closing = 1;
	g.active_devno = -1;
	sdlog_start(usb_watch);
	for (i = 0; i < g.nfwd; i++) {
		pthread_t t;

		pthread_create(&t, NULL, forward_thread, &g.fwd[i]);
	}

	memset(&parm, 0, sizeof(parm));
	parm.vusb = USB_VERSION;
	parm.vusbd = USBD_VERSION;
	parm.ident = &ident;
	parm.funcs = &funcs;
	parm.connect_wait = USBD_CONNECT_WAIT;
	for (;;) {
		rc = usbd_connect(&parm, &g.conn);
		if (rc == EOK)
			break;
		logmsg("usbd_connect: %d %s, retrying", rc, strerror(rc));
		sleep(5);
	}
	logmsg("adblink: connected to io-usb, %d services%s", g.nsvc, g.aoa ? ", AOA switch on" : "");
	usbfd = open("/dev/io-usb/io-usb", O_RDONLY);
	if (usbfd >= 0)
		fcntl(usbfd, F_SETFD, FD_CLOEXEC);

	for (;;) {
		if (!pick(&gen, usbfd)) {
			logmsg("io-usb went away (%s), exiting", strerror(errno));
			return 1;
		}
		if (g.inst.ident.vendor == AOA_VENDOR && g.inst.ident.device == 0x2d00) {
			logmsg("devno %u is an accessory without adb, left to aad", g.inst.devno);
			attempt_failed(gen, 1);
			continue;
		}
		rc = open_adb();
		if (rc == 0) {
			if (aoa_wanted(gen, 1) && aoa_switch(1)) {
				close_adb();
				pthread_mutex_lock(&dev_lock);
				g.active_devno = -1;
				pthread_mutex_unlock(&dev_lock);
				continue;
			}
			clock_gettime(CLOCK_MONOTONIC, &t0);
			run_session();
			close_adb();
			logmsg("session ended");
			pthread_mutex_lock(&dev_lock);
			if (AOA_IS_ACCESSORY(g.inst.ident.vendor, g.inst.ident.device) &&
			    mono_ms_since(&t0) >= AOA_KEPT_MS)
				aoa_kept = 1;
			g.active_devno = -1;
			pthread_mutex_unlock(&dev_lock);
			pthread_mutex_lock(&g.usb_lock);
			gone = g.gone;
			pthread_mutex_unlock(&g.usb_lock);
			if (!gone)
				sleep(2);
			continue;
		}
		if (rc == -2 && aoa_plain(gen) && aoa_switch(0)) {
			close_adb();
			pthread_mutex_lock(&dev_lock);
			g.active_devno = -1;
			pthread_mutex_unlock(&dev_lock);
			continue;
		}
		close_adb();
		attempt_failed(gen, rc == -2);
		delay(1000);
	}
	return 0;
}
