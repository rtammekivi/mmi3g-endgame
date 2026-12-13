#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <pthread.h>
#include <signal.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/usbdi.h>
#include <time.h>
#include <unistd.h>

#include "adb.h"

#define MAX_SVC 8
#define MAX_FWD 4
#define KEY_SIZE 768
#define USB_CHUNK 16384
#define ATTACH_TRIES 3
#define TCP_NODELAY 0x01

struct forward {
	int port;
	char dest[32];
};

struct devslot {
	int present;
	unsigned gen, failed_gen, fails;
	usbd_device_instance_t inst;
};

static struct {
	struct usbd_connection *conn;
	struct usbd_device *dev;
	struct usbd_pipe *in, *out;
	struct usbd_urb *urb_in, *urb_out;
	uint8_t *buf_in, *buf_out;
	unsigned mps;
	pthread_mutex_t usb_lock;
	pthread_cond_t usb_cond;
	volatile int in_done, out_done;
	volatile int gone;
	volatile int active_devno;
	usbd_device_instance_t inst;
	int zlp_broken;
	unsigned xfers, polled;

	struct adb_service svc[MAX_SVC];
	int nsvc;
	struct forward fwd[MAX_FWD];
	int nfwd;
	struct adb *adb;
	pthread_mutex_t adb_lock;
	uint8_t key[KEY_SIZE];
	char *pubkey;
} g;

static struct devslot devs[128];
static pthread_mutex_t dev_lock = PTHREAD_MUTEX_INITIALIZER;


static char *slurp(const char *path, size_t *len)
{
	int fd = open(path, O_RDONLY);
	size_t cap = 4096, n = 0;
	char *p;

	if (fd < 0)
		return NULL;
	p = malloc(cap + 1);
	while (p) {
		ssize_t r = read(fd, p + n, cap - n);

		if (r <= 0)
			break;
		n += r;
		if (n == cap) {
			char *q = realloc(p, cap * 2 + 1);

			if (!q)
				free(p);
			p = q;
			cap *= 2;
		}
	}
	close(fd);
	if (!p)
		return NULL;
	p[n] = 0;
	*len = n;
	return p;
}

static void urb_cb(struct usbd_urb *urb, struct usbd_pipe *pipe, void *handle)
{
	(void)urb;
	(void)pipe;
	pthread_mutex_lock(&g.usb_lock);
	*(volatile int *)handle = 1;
	pthread_cond_broadcast(&g.usb_cond);
	pthread_mutex_unlock(&g.usb_lock);
}

static int bulk(struct usbd_pipe *pipe, struct usbd_urb *urb, volatile int *flag, uint32_t dir, void *buf,
		uint32_t len, uint32_t *got, int timeout_ms)
{
	uint32_t status = 0, n = 0;
	int waited = 0, step = 1, rc;

	*flag = 0;
	rc = usbd_setup_bulk(urb, dir, buf, len);
	if (rc == EOK)
		rc = usbd_io(urb, pipe, urb_cb, (void *)flag, USBD_TIME_INFINITY);
	if (rc != EOK)
		return rc;
	for (;;) {
		struct timespec ts;

		pthread_mutex_lock(&g.usb_lock);
		if (!*flag) {
			clock_gettime(CLOCK_REALTIME, &ts);
			ts.tv_nsec += step * 1000000;
			if (ts.tv_nsec >= 1000000000) {
				ts.tv_sec++;
				ts.tv_nsec -= 1000000000;
			}
			pthread_cond_timedwait(&g.usb_cond, &g.usb_lock, &ts);
		}
		pthread_mutex_unlock(&g.usb_lock);
		rc = usbd_urb_status(urb, &status, &n);
		if (rc != EBUSY)
			break;
		waited += step;
		if (step < 32)
			step *= 2;
		if (g.gone || (timeout_ms && waited >= timeout_ms)) {
			usbd_abort_pipe(pipe);
			return g.gone ? -1 : EBUSY;
		}
	}
	g.xfers++;
	if (!*flag)
		g.polled++;
	if (rc != EOK)
		return rc;
	if (got)
		*got = n;
	return (status & USBD_URB_STATUS_MASK) == USBD_STATUS_CMP ? EOK : (int)status;
}

static int t_send(void *ctx, const void *p, size_t len)
{
	const uint8_t *d = p;
	size_t done = 0;
	int rc;

	(void)ctx;
	while (done < len) {
		uint32_t n = len - done > USB_CHUNK ? USB_CHUNK : len - done;

		memcpy(g.buf_out, d + done, n);
		rc = bulk(g.out, g.urb_out, &g.out_done, URB_DIR_OUT, g.buf_out, n, NULL, 5000);
		if (rc != EOK) {
			logmsg("bulk out failed: %d", rc);
			return -1;
		}
		done += n;
	}
	if (len && g.mps && len % g.mps == 0 && !g.zlp_broken) {
		rc = bulk(g.out, g.urb_out, &g.out_done, URB_DIR_OUT, g.buf_out, 0, NULL, 1000);
		if (rc != EOK) {
			logmsg("zero-length packet failed: %d", rc);
			g.zlp_broken = 1;
		}
	}
	return (int)len;
}

static int t_sign(void *ctx, const uint8_t *token, size_t n, uint8_t *sig)
{
	(void)ctx;
	return rsa_sign_sha1(g.key, token, n, sig);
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
	} else if (is_adb(inst) && !is_adb(&d->inst))
		d->inst = *inst;
	pthread_mutex_unlock(&dev_lock);
}

static void removal(struct usbd_connection *c, usbd_device_instance_t *inst)
{
	(void)c;
	logmsg("usb remove devno %u gen %u %04x:%04x", inst->devno, inst->generation, inst->ident.vendor,
	       inst->ident.device);
	pthread_mutex_lock(&dev_lock);
	devs[inst->devno & 127].present = 0;
	if (inst->devno == g.active_devno)
		g.gone = 1;
	pthread_mutex_unlock(&dev_lock);
}

static void event(struct usbd_connection *c, usbd_device_instance_t *inst, uint16_t type)
{
	(void)c;
	(void)inst;
	(void)type;
}

static int pick(unsigned *gen)
{
	int i;

	pthread_mutex_lock(&dev_lock);
	for (i = 0; i < 128; i++)
		if (devs[i].present && devs[i].failed_gen != devs[i].gen)
			break;
	if (i < 128) {
		g.inst = devs[i].inst;
		g.active_devno = g.inst.devno;
		g.gone = 0;
		*gen = devs[i].gen;
	}
	pthread_mutex_unlock(&dev_lock);
	return i < 128;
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

static int open_adb(void)
{
	struct usbd_desc_node *dev_node, *cfg_node, *if_node, *ep_node;
	usbd_descriptors_t *d;
	int i, j, rc;

	rc = usbd_attach(g.conn, &g.inst, 0, &g.dev);
	if (rc != EOK) {
		logmsg("attach devno %u gen %u failed: %d %s", g.inst.devno, g.inst.generation, rc, strerror(rc));
		g.dev = NULL;
		return -1;
	}
	if (!usbd_parse_descriptors(g.dev, NULL, USB_DESC_DEVICE, 0, &dev_node) ||
	    !usbd_parse_descriptors(g.dev, dev_node, USB_DESC_CONFIGURATION, 0, &cfg_node)) {
		logmsg("no configuration descriptor");
		return -1;
	}
	for (i = 0; i < 16; i++) {
		d = usbd_parse_descriptors(g.dev, cfg_node, USB_DESC_INTERFACE, i, &if_node);
		if (!d)
			break;
		logmsg("interface %u class %x/%x/%x", d->interface.bInterfaceNumber, d->interface.bInterfaceClass,
		       d->interface.bInterfaceSubClass, d->interface.bInterfaceProtocol);
		if (d->interface.bInterfaceClass != 0xff || d->interface.bInterfaceSubClass != 0x42 ||
		    d->interface.bInterfaceProtocol != 0x01)
			continue;
		for (j = 0; j < 4; j++) {
			struct usbd_pipe **pp;

			d = usbd_parse_descriptors(g.dev, if_node, USB_DESC_ENDPOINT, j, &ep_node);
			if (!d)
				break;
			if ((d->endpoint.bmAttributes & 3) != 2)
				continue;
			pp = (d->endpoint.bEndpointAddress & 0x80) ? &g.in : &g.out;
			if (!(d->endpoint.bEndpointAddress & 0x80))
				g.mps = d->endpoint.wMaxPacketSize;
			rc = usbd_open_pipe(g.dev, d, pp);
			logmsg("endpoint %02x mps %u open: %d", d->endpoint.bEndpointAddress, d->endpoint.wMaxPacketSize,
			       rc);
		}
		break;
	}
	if (!g.in || !g.out) {
		logmsg("no adb interface with bulk pipes");
		return -2;
	}
	g.urb_in = usbd_alloc_urb(NULL);
	g.urb_out = usbd_alloc_urb(NULL);
	g.buf_in = usbd_alloc(USB_CHUNK);
	g.buf_out = usbd_alloc(USB_CHUNK);
	if (!g.urb_in || !g.urb_out || !g.buf_in || !g.buf_out) {
		logmsg("usb buffer allocation failed");
		return -1;
	}
	return 0;
}

static void close_adb(void)
{
	if (g.in)
		usbd_close_pipe(g.in);
	if (g.out)
		usbd_close_pipe(g.out);
	if (g.urb_in)
		usbd_free_urb(g.urb_in);
	if (g.urb_out)
		usbd_free_urb(g.urb_out);
	if (g.buf_in)
		usbd_free(g.buf_in);
	if (g.buf_out)
		usbd_free(g.buf_out);
	if (g.dev)
		usbd_detach(g.dev);
	g.in = g.out = NULL;
	g.urb_in = g.urb_out = NULL;
	g.buf_in = g.buf_out = NULL;
	g.dev = NULL;
	g.mps = 0;
}

static void run_session(void)
{
	struct adb_ops ops;
	const char *rev[MAX_SVC];
	struct adb *a;
	int i, heard = 0;

	memset(&ops, 0, sizeof(ops));
	ops.mps = g.mps;
	ops.pubkey = g.pubkey;
	ops.send = t_send;
	ops.sign = t_sign;
	ops.open = chan_open;
	ops.shut = chan_shut;
	ops.stop = chan_stop;
	ops.reap = chan_reap;
	ops.log = t_log;
	for (i = 0; i < g.nsvc; i++)
		rev[i] = g.svc[i].spec;
	a = adb_new(&ops, rev, g.nsvc);
	if (!a)
		return;
	pthread_mutex_lock(&g.adb_lock);
	g.adb = a;
	pthread_mutex_unlock(&g.adb_lock);
	g.xfers = g.polled = 0;
	logmsg("session start, mps %u", g.mps);
	if (adb_start(a) < 0) {
		logmsg("adb start failed");
		pthread_mutex_lock(&g.adb_lock);
		g.adb = NULL;
		pthread_mutex_unlock(&g.adb_lock);
		adb_free(a);
		return;
	}
	while (!g.gone) {
		uint32_t got = 0, want = adb_want(a);
		int rc;

		if (want > USB_CHUNK)
			want = USB_CHUNK;
		rc = bulk(g.in, g.urb_in, &g.in_done, URB_DIR_IN | URB_SHORT_XFER_OK, g.buf_in, want, &got,
			  heard ? 0 : 5000);
		if (rc == EBUSY && !heard) {
			logmsg("no answer from the phone, CNXN again");
			if (adb_start(a) < 0)
				break;
			continue;
		}
		if (rc != EOK) {
			logmsg("bulk in failed: %d", rc);
			break;
		}
		heard |= got > 0;
		if (adb_feed(a, g.buf_in, got) < 0) {
			logmsg("protocol error");
			break;
		}
	}
	pthread_mutex_lock(&g.adb_lock);
	g.adb = NULL;
	pthread_mutex_unlock(&g.adb_lock);
	adb_free(a);
	logmsg("usb: %u transfers, %u completed without a callback", g.xfers, g.polled);
}

static void usage(void)
{
	logmsg("usage: adblink [-k adbkey] [-r phoneport=pty|sh|xfer|mmiport]... [-f mmiport=tcp:phoneport]...");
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
	const char *keypath = "/mnt/efs-system/etc/adbkey";
	char pubpath[256];
	size_t klen = 0, plen = 0;
	struct stat st;
	unsigned gen;
	char *key;
	int i, rc, usbfd, tick;

	for (i = 1; i < argc; i++) {
		if (!strcmp(argv[i], "-k") && i + 1 < argc)
			keypath = argv[++i];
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
	key = slurp(keypath, &klen);
	snprintf(pubpath, sizeof(pubpath), "%s.pub", keypath);
	g.pubkey = slurp(pubpath, &plen);
	if (!key || !g.pubkey || !plen) {
		logmsg("cannot read %s and %s", keypath, pubpath);
		return 1;
	}
	if (klen != KEY_SIZE) {
		logmsg("%s: %u bytes, want %u", keypath, (unsigned)klen, KEY_SIZE);
		return 1;
	}
	memcpy(g.key, key, KEY_SIZE);
	free(key);
	g.pubkey[strcspn(g.pubkey, "\n")] = 0;

	signal(SIGPIPE, SIG_IGN);
	cksum_init();
	chan_services(g.svc, g.nsvc);
	pthread_mutex_init(&g.usb_lock, NULL);
	pthread_cond_init(&g.usb_cond, NULL);
	pthread_mutex_init(&g.adb_lock, NULL);
	g.active_devno = -1;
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
	logmsg("adblink: connected to io-usb, %d services", g.nsvc);
	usbfd = open("/dev/io-usb/io-usb", O_RDONLY);
	if (usbfd >= 0)
		fcntl(usbfd, F_SETFD, FD_CLOEXEC);

	for (tick = 0;; tick++) {
		if (usbfd >= 0 && tick % 25 == 0 && fstat(usbfd, &st) < 0) {
			logmsg("io-usb went away (%s), exiting", strerror(errno));
			return 1;
		}
		if (!pick(&gen)) {
			delay(200);
			continue;
		}
		rc = open_adb();
		if (rc == 0) {
			run_session();
			close_adb();
			logmsg("session ended");
			pthread_mutex_lock(&dev_lock);
			g.active_devno = -1;
			pthread_mutex_unlock(&dev_lock);
			if (!g.gone)
				sleep(2);
			continue;
		}
		close_adb();
		attempt_failed(gen, rc == -2);
		delay(1000);
	}
	return 0;
}
