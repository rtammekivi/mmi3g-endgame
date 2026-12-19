#include <errno.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include <sys/usbdi.h>
#include <time.h>
#include <unistd.h>

#include "../adblink/aoa.h"
#include "usb.h"

#define CHUNK 16384
#define URB_ABORT_MS 1000
#define CLOSE_BUSY_MS 100
#define ATTACH_BUSY_MS 2000

struct devslot {
	int present;
	unsigned gen, tried_gen;
	usbd_device_instance_t inst;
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
	pthread_mutex_t lock;
	pthread_cond_t cond;
	int gone;
	int closing;
	int active_devno;
	int probe;
} u;

static struct devslot devs[128];
static pthread_mutex_t dev_lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t dev_cond;

static int is_accessory(const usbd_device_instance_t *inst)
{
	return AOA_IS_ACCESSORY(inst->ident.vendor, inst->ident.device);
}

static int is_adb(const usbd_device_instance_t *inst)
{
	return inst->ident.dclass == 0xff && inst->ident.subclass == 0x42 && inst->ident.protocol == 1;
}

static void insertion(struct usbd_connection *c, usbd_device_instance_t *inst)
{
	struct devslot *d = &devs[inst->devno & 127];

	(void)c;
	logmsg("usb insert devno %u %04x:%04x class %x/%x/%x if %u", inst->devno, inst->ident.vendor,
	       inst->ident.device, inst->ident.dclass, inst->ident.subclass, inst->ident.protocol, inst->iface);
	if (inst->ident.dclass == 9)
		return;
	pthread_mutex_lock(&dev_lock);
	if (!d->present) {
		d->present = 1;
		d->gen++;
		d->inst = *inst;
		pthread_cond_broadcast(&dev_cond);
	} else if (is_adb(&d->inst) && !is_adb(inst))
		d->inst = *inst;
	pthread_mutex_unlock(&dev_lock);
}

static void removal(struct usbd_connection *c, usbd_device_instance_t *inst)
{
	(void)c;
	logmsg("usb remove devno %u %04x:%04x", inst->devno, inst->ident.vendor, inst->ident.device);
	pthread_mutex_lock(&dev_lock);
	devs[inst->devno & 127].present = 0;
	if ((int)inst->devno == u.active_devno) {
		pthread_mutex_lock(&u.lock);
		u.gone = 1;
		pthread_cond_broadcast(&u.cond);
		pthread_mutex_unlock(&u.lock);
	}
	pthread_mutex_unlock(&dev_lock);
}

static void event(struct usbd_connection *c, usbd_device_instance_t *inst, uint16_t type)
{
	(void)c;
	(void)inst;
	(void)type;
}

int usb_start(int probe)
{
	usbd_device_ident_t ident = {
		USBD_CONNECT_WILDCARD, USBD_CONNECT_WILDCARD, USBD_CONNECT_WILDCARD,
		USBD_CONNECT_WILDCARD, USBD_CONNECT_WILDCARD,
	};
	usbd_funcs_t funcs = { _USBDI_NFUNCS, insertion, removal, event };
	usbd_connect_parm_t parm;
	pthread_condattr_t attr;
	int rc;

	pthread_mutex_init(&u.lock, NULL);
	pthread_condattr_init(&attr);
	pthread_condattr_setclock(&attr, CLOCK_MONOTONIC);
	pthread_cond_init(&u.cond, &attr);
	pthread_cond_init(&dev_cond, &attr);
	pthread_condattr_destroy(&attr);
	u.active_devno = -1;
	u.closing = 1;
	u.probe = probe;
	memset(&parm, 0, sizeof(parm));
	parm.vusb = USB_VERSION;
	parm.vusbd = USBD_VERSION;
	parm.ident = &ident;
	parm.funcs = &funcs;
	parm.connect_wait = USBD_CONNECT_WAIT;
	rc = usbd_connect(&parm, &u.conn);
	logmsg("usbd_connect: %d %s", rc, strerror(rc));
	return rc == EOK ? 0 : -1;
}

static void urb_cb(struct usbd_urb *urb, struct usbd_pipe *pipe, void *handle)
{
	struct xfer_pipe *p = handle;

	(void)urb;
	(void)pipe;
	pthread_mutex_lock(&u.lock);
	p->io_pending = 0;
	pthread_cond_broadcast(&u.cond);
	pthread_mutex_unlock(&u.lock);
}

struct ctrl_wait {
	int pending;
};

static void ctrl_cb(struct usbd_urb *urb, struct usbd_pipe *pipe, void *handle)
{
	struct ctrl_wait *w = handle;

	(void)urb;
	(void)pipe;
	pthread_mutex_lock(&u.lock);
	w->pending = 0;
	pthread_cond_broadcast(&u.cond);
	pthread_mutex_unlock(&u.lock);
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

	pthread_mutex_lock(&u.lock);
	p = *slot;
	if (u.closing || u.gone || !p) {
		*err = ENODEV;
		p = NULL;
	} else if (p->caller_busy || p->io_pending) {
		*err = EBUSY;
		p = NULL;
	} else {
		p->caller_busy = 1;
		*err = EOK;
	}
	pthread_mutex_unlock(&u.lock);
	return p;
}

static void pipe_release(struct xfer_pipe *p)
{
	pthread_mutex_lock(&u.lock);
	p->caller_busy = 0;
	pthread_cond_broadcast(&u.cond);
	pthread_mutex_unlock(&u.lock);
}

static int pipe_xfer(struct xfer_pipe *p, uint32_t dir, uint32_t len, uint32_t *got, int timeout_ms)
{
	uint32_t status = 0, n = 0;
	struct timespec deadline;
	int rc, timed_out = 0, stop;

	rc = usbd_setup_bulk(p->urb, dir, p->buf, len);
	if (rc != EOK)
		return rc;
	pthread_mutex_lock(&u.lock);
	if (u.closing || u.gone) {
		pthread_mutex_unlock(&u.lock);
		return ENODEV;
	}
	p->io_pending = 1;
	pthread_mutex_unlock(&u.lock);
	rc = usbd_io(p->urb, p->pipe, urb_cb, p, USBD_TIME_INFINITY);
	pthread_mutex_lock(&u.lock);
	if (rc != EOK) {
		p->io_pending = 0;
		pthread_cond_broadcast(&u.cond);
		pthread_mutex_unlock(&u.lock);
		return rc;
	}
	if (timeout_ms)
		deadline_in(&deadline, timeout_ms);
	while (p->io_pending && !u.closing && !u.gone) {
		if (!timeout_ms)
			pthread_cond_wait(&u.cond, &u.lock);
		else if (pthread_cond_timedwait(&u.cond, &u.lock, &deadline) == ETIMEDOUT) {
			timed_out = 1;
			break;
		}
	}
	if (p->io_pending) {
		pthread_mutex_unlock(&u.lock);
		usbd_abort_pipe(p->pipe);
		pthread_mutex_lock(&u.lock);
		deadline_in(&deadline, URB_ABORT_MS);
		while (p->io_pending) {
			if (pthread_cond_timedwait(&u.cond, &u.lock, &deadline) == ETIMEDOUT) {
				pthread_mutex_unlock(&u.lock);
				logmsg("usb: an aborted transfer did not end in %u ms", URB_ABORT_MS);
				return -1;
			}
		}
		stop = u.closing || u.gone;
		pthread_mutex_unlock(&u.lock);
		return !stop && timed_out ? ETIMEDOUT : -1;
	}
	pthread_mutex_unlock(&u.lock);
	rc = usbd_urb_status(p->urb, &status, &n);
	if (rc != EOK)
		return rc;
	if (got)
		*got = n;
	return (status & USBD_URB_STATUS_MASK) == USBD_STATUS_CMP ? EOK : (int)status;
}

static usbd_descriptors_t *control_endpoint(struct usbd_device *dev)
{
	struct usbd_desc_node *dev_node, *cfg_node, *if_node, *ep_node;
	usbd_descriptors_t *d;
	int i;

	if (!usbd_parse_descriptors(dev, NULL, USB_DESC_DEVICE, 0, &dev_node) ||
	    !usbd_parse_descriptors(dev, dev_node, USB_DESC_CONFIGURATION, 0, &cfg_node) ||
	    !usbd_parse_descriptors(dev, cfg_node, USB_DESC_INTERFACE, 0, &if_node))
		return NULL;
	for (i = 0; (d = usbd_parse_descriptors(dev, if_node, USB_DESC_ENDPOINT, i, &ep_node)); i++)
		if ((d->endpoint.bmAttributes & 3) == 0)
			return d;
	return usbd_parse_descriptors(dev, NULL, USB_DESC_DEVICE, 0, &dev_node);
}

static int control(struct usbd_device *dev, struct usbd_pipe *pipe, uint32_t dir, uint8_t req, uint8_t rtype,
		   uint16_t index, void *data, uint32_t len)
{
	struct usbd_urb *urb = usbd_alloc_urb(NULL);
	uint8_t *buf = usbd_alloc(256);
	struct ctrl_wait *w = calloc(1, sizeof(*w));
	struct timespec deadline;
	uint32_t got = 0, status = 0;
	int rc, timed_out = 0, gone;

	(void)dev;
	if (!urb || !buf || !w) {
		rc = ENOMEM;
		goto out;
	}
	if (len)
		memcpy(buf, data, len);
	rc = usbd_setup_vendor(urb, dir, req, rtype, 0, index, buf, len);
	if (rc != EOK)
		goto out;
	pthread_mutex_lock(&u.lock);
	if (u.gone) {
		pthread_mutex_unlock(&u.lock);
		rc = ENODEV;
		goto out;
	}
	w->pending = 1;
	pthread_mutex_unlock(&u.lock);
	rc = usbd_io(urb, pipe, ctrl_cb, w, USBD_TIME_INFINITY);
	pthread_mutex_lock(&u.lock);
	if (rc != EOK) {
		w->pending = 0;
		pthread_mutex_unlock(&u.lock);
		goto out;
	}
	deadline_in(&deadline, 1000);
	while (w->pending && !u.gone) {
		if (pthread_cond_timedwait(&u.cond, &u.lock, &deadline) == ETIMEDOUT) {
			timed_out = 1;
			break;
		}
	}
	if (w->pending) {
		pthread_mutex_unlock(&u.lock);
		usbd_abort_pipe(pipe);
		pthread_mutex_lock(&u.lock);
		deadline_in(&deadline, URB_ABORT_MS);
		while (w->pending) {
			if (pthread_cond_timedwait(&u.cond, &u.lock, &deadline) == ETIMEDOUT) {
				pthread_mutex_unlock(&u.lock);
				logmsg("usb: an aborted control transfer did not end in %u ms", URB_ABORT_MS);
				return ETIMEDOUT;
			}
		}
		gone = u.gone;
		pthread_mutex_unlock(&u.lock);
		rc = !gone && timed_out ? ETIMEDOUT : ENODEV;
		goto out;
	}
	pthread_mutex_unlock(&u.lock);
	rc = usbd_urb_status(urb, &status, &got);
	if (rc == EOK && (status & USBD_URB_STATUS_MASK) != USBD_STATUS_CMP)
		rc = EIO;
	if (rc == EOK && (dir & URB_DIR_IN))
		memcpy(data, buf, got < len ? got : len);
out:
	free(w);
	if (buf)
		usbd_free(buf);
	if (urb)
		usbd_free_urb(urb);
	return rc;
}

static int attach_retry(usbd_device_instance_t *inst, struct usbd_device **dev)
{
	int rc, waited = 0;

	while ((rc = usbd_attach(u.conn, inst, 0, dev)) == EBUSY && waited < ATTACH_BUSY_MS) {
		if (!waited)
			logmsg("devno %u interface %u is attached by another driver, trying for %u ms", inst->devno,
			       inst->iface, ATTACH_BUSY_MS);
		delay(100);
		waited += 100;
	}
	return rc;
}

static void aoa_switch(usbd_device_instance_t *inst)
{
	struct usbd_device *dev = NULL;
	struct usbd_pipe *pipe = NULL;
	usbd_descriptors_t *ep;
	uint8_t ver[2] = { 0, 0 };
	int i, rc;

	rc = attach_retry(inst, &dev);
	if (rc != EOK) {
		logmsg("devno %u: attach for AOA failed: %d %s", inst->devno, rc, strerror(rc));
		return;
	}
	ep = control_endpoint(dev);
	rc = ep ? usbd_open_pipe(dev, ep, &pipe) : ENODEV;
	if (rc != EOK) {
		logmsg("devno %u: no control pipe: %d", inst->devno, rc);
		usbd_detach(dev);
		return;
	}
	rc = control(dev, pipe, URB_DIR_IN | URB_SHORT_XFER_OK, AOA_GET_PROTOCOL, 0xc0, 0, ver, 2);
	if (rc == EOK && (ver[0] | ver[1] << 8)) {
		logmsg("devno %u %04x:%04x speaks AOA %d, switching", inst->devno, inst->ident.vendor,
		       inst->ident.device, ver[0] | ver[1] << 8);
		for (i = 0; i < 6; i++)
			control(dev, pipe, URB_DIR_OUT, AOA_SEND_STRING, 0x40, i, (void *)aoa_strings[i],
				strlen(aoa_strings[i]) + 1);
		rc = control(dev, pipe, URB_DIR_OUT, AOA_START, 0x40, 0, NULL, 0);
		logmsg("devno %u: AOA start: %d", inst->devno, rc);
	} else {
		logmsg("devno %u %04x:%04x: no AOA (%d)", inst->devno, inst->ident.vendor, inst->ident.device, rc);
	}
	usbd_close_pipe(pipe);
	usbd_detach(dev);
}

static struct xfer_pipe *pipe_new(struct usbd_pipe *pipe, unsigned mps)
{
	struct xfer_pipe *p = calloc(1, sizeof(*p));

	if (!p) {
		usbd_close_pipe(pipe);
		return NULL;
	}
	p->pipe = pipe;
	p->mps = mps;
	p->urb = usbd_alloc_urb(NULL);
	p->buf = usbd_alloc(CHUNK);
	return p;
}

static int open_accessory(const usbd_device_instance_t *inst)
{
	struct usbd_desc_node *dev_node, *cfg_node, *if_node, *ep_node;
	usbd_device_instance_t ai = *inst;
	usbd_descriptors_t *d;
	struct xfer_pipe *in = NULL, *out = NULL;
	int i, j, rc;

	if (is_adb(&ai)) {
		ai.iface = 0;
		ai.ident.dclass = 0xff;
		ai.ident.subclass = 0xff;
		ai.ident.protocol = 0;
	}
	rc = attach_retry(&ai, &u.dev);
	if (rc != EOK) {
		logmsg("accessory devno %u interface %u attach failed: %d %s", ai.devno, ai.iface, rc, strerror(rc));
		u.dev = NULL;
		return -1;
	}
	if (!usbd_parse_descriptors(u.dev, NULL, USB_DESC_DEVICE, 0, &dev_node) ||
	    !usbd_parse_descriptors(u.dev, dev_node, USB_DESC_CONFIGURATION, 0, &cfg_node)) {
		logmsg("accessory: no configuration descriptor");
		return -1;
	}
	for (i = 0; i < 8; i++) {
		d = usbd_parse_descriptors(u.dev, cfg_node, USB_DESC_INTERFACE, i, &if_node);
		if (!d)
			break;
		if (d->interface.bInterfaceClass != 0xff || d->interface.bInterfaceSubClass != 0xff)
			continue;
		for (j = 0; j < 4; j++) {
			struct xfer_pipe **pp;
			struct usbd_pipe *pipe;

			d = usbd_parse_descriptors(u.dev, if_node, USB_DESC_ENDPOINT, j, &ep_node);
			if (!d)
				break;
			if ((d->endpoint.bmAttributes & 3) != 2)
				continue;
			pp = (d->endpoint.bEndpointAddress & 0x80) ? &in : &out;
			if (*pp)
				continue;
			rc = usbd_open_pipe(u.dev, d, &pipe);
			logmsg("accessory endpoint %02x mps %u open: %d", d->endpoint.bEndpointAddress,
			       d->endpoint.wMaxPacketSize, rc);
			if (rc == EOK)
				*pp = pipe_new(pipe, d->endpoint.wMaxPacketSize);
		}
		break;
	}
	pthread_mutex_lock(&u.lock);
	u.in = in;
	u.out = out;
	pthread_mutex_unlock(&u.lock);
	if (!in || !out) {
		logmsg("accessory: no bulk pipes");
		return -1;
	}
	if (!in->urb || !in->buf || !out->urb || !out->buf)
		return -1;
	pthread_mutex_lock(&u.lock);
	u.closing = 0;
	pthread_mutex_unlock(&u.lock);
	return 0;
}

static int pick_dev_locked(int *is_acc)
{
	int i, probe = -1;

	for (i = 0; i < 128; i++) {
		if (!devs[i].present || devs[i].tried_gen == devs[i].gen)
			continue;
		if (is_accessory(&devs[i].inst)) {
			if (is_acc)
				*is_acc = 1;
			return i;
		}
		if (probe < 0 && u.probe && devs[i].inst.ident.vendor != 0x05ac &&
		    devs[i].inst.ident.vendor != 0x0b95)
			probe = i;
	}
	if (is_acc)
		*is_acc = 0;
	return probe;
}

void usb_wait(int timeout_ms)
{
	struct timespec deadline;

	pthread_mutex_lock(&dev_lock);
	if (timeout_ms > 0)
		deadline_in(&deadline, timeout_ms);
	while (pick_dev_locked(NULL) < 0) {
		if (timeout_ms <= 0)
			pthread_cond_wait(&dev_cond, &dev_lock);
		else if (pthread_cond_timedwait(&dev_cond, &dev_lock, &deadline) == ETIMEDOUT)
			break;
	}
	pthread_mutex_unlock(&dev_lock);
}

int usb_open(void)
{
	usbd_device_instance_t inst;
	int i, acc = 0;

	pthread_mutex_lock(&dev_lock);
	i = pick_dev_locked(&acc);
	if (i >= 0) {
		devs[i].tried_gen = devs[i].gen;
		inst = devs[i].inst;
		u.active_devno = inst.devno;
		pthread_mutex_lock(&u.lock);
		u.gone = 0;
		pthread_mutex_unlock(&u.lock);
	}
	pthread_mutex_unlock(&dev_lock);
	if (i < 0)
		return -1;
	if (!acc) {
		aoa_switch(&inst);
		pthread_mutex_lock(&dev_lock);
		u.active_devno = -1;
		pthread_mutex_unlock(&dev_lock);
		return -1;
	}
	if (open_accessory(&inst) < 0) {
		usb_close();
		return -1;
	}
	return 0;
}

int usb_send(const uint8_t *data, size_t len)
{
	struct xfer_pipe *p;
	size_t done = 0;
	int rc;

	p = pipe_claim(&u.out, &rc);
	if (!p) {
		logmsg("bulk out failed: %d", rc);
		return -1;
	}
	while (done < len) {
		uint32_t n = len - done > CHUNK ? CHUNK : len - done;

		memcpy(p->buf, data + done, n);
		rc = pipe_xfer(p, URB_DIR_OUT, n, NULL, 5000);
		if (rc != EOK) {
			logmsg("bulk out failed: %d", rc);
			pipe_release(p);
			return -1;
		}
		done += n;
	}
	if (len && p->mps && len % p->mps == 0 && !p->zlp_broken) {
		rc = pipe_xfer(p, URB_DIR_OUT, 0, NULL, 1000);
		if (rc != EOK) {
			logmsg("zero-length packet failed: %d", rc);
			if (rc != ETIMEDOUT) {
				pipe_release(p);
				return -1;
			}
			p->zlp_broken = 1;
		}
	}
	pipe_release(p);
	return (int)len;
}

int usb_recv(uint8_t *buf, size_t len)
{
	struct xfer_pipe *p;
	uint32_t got = 0;
	int rc, gone;

	if (len > CHUNK)
		len = CHUNK;
	p = pipe_claim(&u.in, &rc);
	if (p) {
		rc = pipe_xfer(p, URB_DIR_IN | URB_SHORT_XFER_OK, len, &got, 0);
		if (rc == EOK)
			memcpy(buf, p->buf, got);
		pipe_release(p);
	}
	if (rc != EOK) {
		pthread_mutex_lock(&u.lock);
		gone = u.gone;
		pthread_mutex_unlock(&u.lock);
		logmsg(gone ? "accessory removed" : "bulk in failed: %d", rc);
		return -1;
	}
	return (int)got;
}

static int close_retry(int (*fn)(void *), void *p)
{
	int rc, i;

	for (i = 0; (rc = fn(p)) == EBUSY && i < CLOSE_BUSY_MS; i++)
		delay(1);
	return rc;
}

static int close_pipe(void *p)
{
	return usbd_close_pipe(p);
}

static int detach(void *p)
{
	return usbd_detach(p);
}

static int pipe_close(struct xfer_pipe *p)
{
	int pending;

	if (!p)
		return 0;
	pthread_mutex_lock(&u.lock);
	pending = p->io_pending;
	pthread_mutex_unlock(&u.lock);
	if (pending) {
		logmsg("usb: a transfer never ended, its memory is kept");
		return -1;
	}
	if (close_retry(close_pipe, p->pipe) == EBUSY) {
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

void usb_close(void)
{
	struct xfer_pipe *in, *out;
	int kept;

	pthread_mutex_lock(&u.lock);
	u.closing = 1;
	pthread_cond_broadcast(&u.cond);
	while ((u.in && u.in->caller_busy) || (u.out && u.out->caller_busy))
		pthread_cond_wait(&u.cond, &u.lock);
	in = u.in;
	out = u.out;
	u.in = u.out = NULL;
	pthread_mutex_unlock(&u.lock);
	kept = pipe_close(in) < 0;
	kept |= pipe_close(out) < 0;
	if (u.dev && (kept || close_retry(detach, u.dev) == EBUSY))
		logmsg("usb: the device stays busy, its attachment is kept");
	u.dev = NULL;
	pthread_mutex_lock(&dev_lock);
	u.active_devno = -1;
	pthread_mutex_unlock(&dev_lock);
}

void usb_stop(void)
{
	usbd_disconnect(u.conn);
}
