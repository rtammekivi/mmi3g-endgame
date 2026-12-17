#include <errno.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include <sys/usbdi.h>
#include <time.h>
#include <unistd.h>

#include "usb.h"

#define GOOGLE_VID 0x18d1
#define CHUNK 16384
#define URB_ABORT_MS 1000
#define CLOSE_BUSY_MS 100

struct devslot {
	int present;
	unsigned gen, tried_gen;
	usbd_device_instance_t inst;
};

static struct {
	struct usbd_connection *conn;
	struct usbd_device *dev;
	struct usbd_pipe *in, *out;
	struct usbd_urb *urb_in, *urb_out;
	uint8_t *buf_in, *buf_out;
	unsigned mps;
	int zlp_broken;
	pthread_mutex_t lock;
	pthread_cond_t cond;
	volatile int *in_busy, *out_busy;
	volatile int gone;
	int closing;
	int active_devno;
} u;

static struct devslot devs[128];
static pthread_mutex_t dev_lock = PTHREAD_MUTEX_INITIALIZER;

static const char *aoa_strings[] = {
	"Android", "Android Auto", "Android Auto", "2.0.1", "https://github.com", "mmi3g-aa",
};

static int is_accessory(const usbd_device_instance_t *inst)
{
	return inst->ident.vendor == GOOGLE_VID && (inst->ident.device & 0xfffe) == 0x2d00;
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
	if ((int)inst->devno == u.active_devno)
		u.gone = 1;
	pthread_mutex_unlock(&dev_lock);
	pthread_mutex_lock(&u.lock);
	pthread_cond_broadcast(&u.cond);
	pthread_mutex_unlock(&u.lock);
}

static void event(struct usbd_connection *c, usbd_device_instance_t *inst, uint16_t type)
{
	(void)c;
	(void)inst;
	(void)type;
}

int usb_start(void)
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
	pthread_condattr_destroy(&attr);
	u.active_devno = -1;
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
	(void)urb;
	(void)pipe;
	pthread_mutex_lock(&u.lock);
	*(volatile int *)handle = 0;
	pthread_cond_broadcast(&u.cond);
	pthread_mutex_unlock(&u.lock);
}

static unsigned long usb_ms(void)
{
	struct timespec t;

	clock_gettime(CLOCK_MONOTONIC, &t);
	return (unsigned long)t.tv_sec * 1000UL + t.tv_nsec / 1000000;
}

static void urb_wait(volatile int *busy, int ms)
{
	struct timespec ts;

	pthread_mutex_lock(&u.lock);
	if (*busy) {
		clock_gettime(CLOCK_MONOTONIC, &ts);
		ts.tv_nsec += ms * 1000000;
		if (ts.tv_nsec >= 1000000000) {
			ts.tv_sec++;
			ts.tv_nsec -= 1000000000;
		}
		pthread_cond_timedwait(&u.cond, &u.lock, &ts);
	}
	pthread_mutex_unlock(&u.lock);
}

static int urb_abort(struct usbd_pipe *pipe, volatile int *busy)
{
	unsigned long t0 = usb_ms();

	usbd_abort_pipe(pipe);
	while (*busy) {
		if (usb_ms() - t0 >= URB_ABORT_MS) {
			logmsg("usb: an aborted transfer did not end in %u ms", URB_ABORT_MS);
			return -1;
		}
		urb_wait(busy, 10);
	}
	return 0;
}

static int urb_claim(volatile int *busy)
{
	int rc = EOK;

	pthread_mutex_lock(&u.lock);
	if (u.closing || !busy)
		rc = ENODEV;
	else if (*busy)
		rc = EBUSY;
	else
		*busy = 1;
	pthread_mutex_unlock(&u.lock);
	return rc;
}

static int bulk_claimed(struct usbd_pipe *pipe, struct usbd_urb *urb, volatile int *busy, uint32_t dir, void *buf,
			uint32_t len, uint32_t *got, int timeout_ms)
{
	uint32_t status = 0, n = 0;
	unsigned long t0 = usb_ms();
	int step = 1, rc;

	rc = usbd_setup_bulk(urb, dir, buf, len);
	if (rc == EOK)
		rc = usbd_io(urb, pipe, urb_cb, (void *)busy, USBD_TIME_INFINITY);
	if (rc != EOK) {
		*busy = 0;
		return rc;
	}
	while (*busy) {
		if (u.gone || (timeout_ms && usb_ms() - t0 >= (unsigned long)timeout_ms)) {
			if (urb_abort(pipe, busy) < 0 || u.gone)
				return -1;
			return ETIMEDOUT;
		}
		urb_wait(busy, step);
		if (step < 32)
			step *= 2;
	}
	rc = usbd_urb_status(urb, &status, &n);
	if (rc != EOK)
		return rc;
	if (got)
		*got = n;
	return (status & USBD_URB_STATUS_MASK) == USBD_STATUS_CMP ? EOK : (int)status;
}

static int bulk(struct usbd_pipe *pipe, struct usbd_urb *urb, volatile int *busy, uint32_t dir, void *buf,
		uint32_t len, uint32_t *got, int timeout_ms)
{
	int rc = urb_claim(busy);

	return rc == EOK ? bulk_claimed(pipe, urb, busy, dir, buf, len, got, timeout_ms) : rc;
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
	uint32_t got = 0, status = 0;
	int rc, tries;

	(void)dev;
	if (!urb || !buf) {
		rc = ENOMEM;
		goto out;
	}
	if (len)
		memcpy(buf, data, len);
	rc = usbd_setup_vendor(urb, dir, req, rtype, 0, index, buf, len);
	if (rc == EOK)
		rc = usbd_io(urb, pipe, NULL, NULL, 0);
	for (tries = 0; rc == EOK && tries < 50; tries++) {
		rc = usbd_urb_status(urb, &status, &got);
		if (rc != EBUSY)
			break;
		rc = EOK;
		delay(20);
	}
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

static void aoa_switch(usbd_device_instance_t *inst)
{
	struct usbd_device *dev = NULL;
	struct usbd_pipe *pipe = NULL;
	usbd_descriptors_t *ep;
	uint8_t ver[2] = { 0, 0 };
	int i, rc;

	rc = usbd_attach(u.conn, inst, 0, &dev);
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
	rc = control(dev, pipe, URB_DIR_IN | URB_SHORT_XFER_OK, 51, 0xc0, 0, ver, 2);
	if (rc == EOK && (ver[0] | ver[1] << 8)) {
		logmsg("devno %u %04x:%04x speaks AOA %d, switching", inst->devno, inst->ident.vendor,
		       inst->ident.device, ver[0] | ver[1] << 8);
		for (i = 0; i < 6; i++)
			control(dev, pipe, URB_DIR_OUT, 52, 0x40, i, (void *)aoa_strings[i], strlen(aoa_strings[i]) + 1);
		rc = control(dev, pipe, URB_DIR_OUT, 53, 0x40, 0, NULL, 0);
		logmsg("devno %u: AOA start: %d", inst->devno, rc);
	} else {
		logmsg("devno %u %04x:%04x: no AOA (%d)", inst->devno, inst->ident.vendor, inst->ident.device, rc);
	}
	usbd_close_pipe(pipe);
	usbd_detach(dev);
}

static int open_accessory(const usbd_device_instance_t *inst)
{
	struct usbd_desc_node *dev_node, *cfg_node, *if_node, *ep_node;
	usbd_device_instance_t ai = *inst;
	usbd_descriptors_t *d;
	int i, j, rc;

	rc = usbd_attach(u.conn, &ai, 0, &u.dev);
	if (rc != EOK) {
		logmsg("accessory attach failed: %d %s", rc, strerror(rc));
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
			struct usbd_pipe **pp;

			d = usbd_parse_descriptors(u.dev, if_node, USB_DESC_ENDPOINT, j, &ep_node);
			if (!d)
				break;
			if ((d->endpoint.bmAttributes & 3) != 2)
				continue;
			pp = (d->endpoint.bEndpointAddress & 0x80) ? &u.in : &u.out;
			if (!(d->endpoint.bEndpointAddress & 0x80))
				u.mps = d->endpoint.wMaxPacketSize;
			rc = usbd_open_pipe(u.dev, d, pp);
			logmsg("accessory endpoint %02x mps %u open: %d", d->endpoint.bEndpointAddress,
			       d->endpoint.wMaxPacketSize, rc);
		}
		break;
	}
	if (!u.in || !u.out) {
		logmsg("accessory: no bulk pipes");
		return -1;
	}
	u.urb_in = usbd_alloc_urb(NULL);
	u.urb_out = usbd_alloc_urb(NULL);
	u.buf_in = usbd_alloc(CHUNK);
	u.buf_out = usbd_alloc(CHUNK);
	u.in_busy = calloc(1, sizeof(*u.in_busy));
	u.out_busy = calloc(1, sizeof(*u.out_busy));
	u.zlp_broken = 0;
	if (!u.urb_in || !u.urb_out || !u.buf_in || !u.buf_out || !u.in_busy || !u.out_busy)
		return -1;
	pthread_mutex_lock(&u.lock);
	u.closing = 0;
	pthread_mutex_unlock(&u.lock);
	return 0;
}

int usb_open(void)
{
	usbd_device_instance_t inst;
	int i, acc = -1, probe = -1;

	pthread_mutex_lock(&dev_lock);
	for (i = 0; i < 128; i++) {
		if (!devs[i].present || devs[i].tried_gen == devs[i].gen)
			continue;
		if (is_accessory(&devs[i].inst)) {
			acc = i;
			break;
		}
		if (probe < 0 && devs[i].inst.ident.vendor != 0x05ac && devs[i].inst.ident.vendor != 0x0b95)
			probe = i;
	}
	i = acc >= 0 ? acc : probe;
	if (i >= 0) {
		devs[i].tried_gen = devs[i].gen;
		inst = devs[i].inst;
		u.active_devno = inst.devno;
		u.gone = 0;
	}
	pthread_mutex_unlock(&dev_lock);
	if (i < 0)
		return -1;
	if (acc < 0) {
		aoa_switch(&inst);
		u.active_devno = -1;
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
	size_t done = 0;
	int rc;

	while (done < len) {
		uint32_t n = len - done > CHUNK ? CHUNK : len - done;

		rc = urb_claim(u.out_busy);
		if (rc == EOK) {
			memcpy(u.buf_out, data + done, n);
			rc = bulk_claimed(u.out, u.urb_out, u.out_busy, URB_DIR_OUT, u.buf_out, n, NULL, 5000);
		}
		if (rc != EOK) {
			logmsg("bulk out failed: %d", rc);
			return -1;
		}
		done += n;
	}
	if (len && u.mps && len % u.mps == 0 && !u.zlp_broken) {
		rc = bulk(u.out, u.urb_out, u.out_busy, URB_DIR_OUT, u.buf_out, 0, NULL, 1000);
		if (rc != EOK) {
			logmsg("zero-length packet failed: %d", rc);
			if (rc != ETIMEDOUT)
				return -1;
			u.zlp_broken = 1;
		}
	}
	return (int)len;
}

int usb_recv(uint8_t *buf, size_t len)
{
	uint32_t got = 0;
	int rc;

	if (len > CHUNK)
		len = CHUNK;
	rc = bulk(u.in, u.urb_in, u.in_busy, URB_DIR_IN | URB_SHORT_XFER_OK, u.buf_in, len, &got, 0);
	if (rc != EOK) {
		logmsg(u.gone ? "accessory removed" : "bulk in failed: %d", rc);
		return -1;
	}
	memcpy(buf, u.buf_in, got);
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

static void pipe_close(struct usbd_pipe *pipe, struct usbd_urb *urb, uint8_t *buf, volatile int *busy)
{
	if (pipe && close_retry(close_pipe, pipe) == EBUSY) {
		logmsg("usb: a pipe stays busy, its transfer memory is kept");
		return;
	}
	if (busy && *busy) {
		logmsg("usb: a transfer never ended, its memory is kept");
		return;
	}
	if (urb)
		usbd_free_urb(urb);
	if (buf)
		usbd_free(buf);
	free((void *)busy);
}

void usb_close(void)
{
	pthread_mutex_lock(&u.lock);
	u.closing = 1;
	pthread_mutex_unlock(&u.lock);
	if (u.in && u.in_busy)
		urb_abort(u.in, u.in_busy);
	if (u.out && u.out_busy)
		urb_abort(u.out, u.out_busy);
	pipe_close(u.in, u.urb_in, u.buf_in, u.in_busy);
	pipe_close(u.out, u.urb_out, u.buf_out, u.out_busy);
	if (u.dev && close_retry(detach, u.dev) == EBUSY)
		logmsg("usb: the device stays busy, its attachment is kept");
	u.in = u.out = NULL;
	u.urb_in = u.urb_out = NULL;
	u.buf_in = u.buf_out = NULL;
	u.in_busy = u.out_busy = NULL;
	u.dev = NULL;
	u.mps = 0;
	pthread_mutex_lock(&dev_lock);
	u.active_devno = -1;
	pthread_mutex_unlock(&dev_lock);
}

void usb_stop(void)
{
	usbd_disconnect(u.conn);
}
