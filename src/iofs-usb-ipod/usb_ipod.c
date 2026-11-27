#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <alloca.h>
#include <pthread.h>
#include <inttypes.h>
#include <sys/neutrino.h>
#include <sys/usbdi.h>
#include "ipod.h"

__SRCVERSION("usb_ipod.c $Rev$");

#define MODULE				"IPOD(USB)"
#define MAX_REPORTS			64
#define NEVENTS				8

#define DEBUG				0
#define DPRINTF(x)			if (DEBUG) printf x

#define USB_FLAG_INTR		0x01
#define USB_FLAG_DATA		0x02
#define USB_FLAG_WAIT		0x04

enum {
	EVENT_INSERT,
	EVENT_REMOVE,
	EVENT_EVENT,
	EVENT_NOTIFY,
};

struct usb_pipe {
	struct usbd_pipe		*pipe;
	struct usbd_urb			*urb;
	unsigned char			*buf;
	int						size;
};

struct hid_report {
	unsigned char			id;
	unsigned char			type;
	unsigned short			size;
};

struct hid_global {
	unsigned				page;
	unsigned				size;
	unsigned				id;
	unsigned				count;
};

struct usb_trans;

struct usb_ipod {
	struct ipod_dev			*dev;
	struct usb_trans		*trans;
	struct usbd_device		*udev;
	usbd_device_instance_t	inst;
	struct usb_pipe			ctrl;
	struct usb_pipe			intr;
	unsigned char			*rdptr;
	unsigned				rdlen;
	int						_reserved;
	struct hid_report		reports[MAX_REPORTS];
	unsigned short			ninput;
	unsigned short			nreports;
	unsigned				flags;
};

struct usb_event {
	unsigned short			type;
	unsigned short			arg;
	struct usb_ipod			*usb;
};

struct usb_trans {
	struct ipod_transport	trans;
	int						code;
	char					*name;
	struct usbd_connection	*conn;
	struct usbd_connection	*probe_conn;
	pthread_mutex_t			mutex;
	struct usb_event		events[NEVENTS];
	int						head;
	int						tail;
};

struct ipod_info {
	char					_pad0[0x80];
	char					xml[1];
};

static void usb_notify(struct usb_ipod *usb);
static void usb_queue(struct usb_ipod *usb, short type, unsigned short arg);
static struct usb_trans *usb_transport(void);

static int usb_open(struct ipod_dev *dev)
{
	return 0;
}

static int usb_write(struct ipod_dev *dev, const void *buf, unsigned len)
{
	struct usb_ipod			*usb = dev->priv;
	struct hid_report		*r;
	unsigned				status, length;
	unsigned				i;
	int						n, idx, err;

	if (usb->udev == NULL) {
		errno = EBADF;
		return -1;
	}
	for (i = 0; i < len; i += n) {
		n = len - i + 1;
		for (idx = usb->ninput, r = &usb->reports[idx]; idx < usb->nreports - 1 && r->size < n; idx++, r++)
			;
		usb->ctrl.buf[0] = r->id;
		usb->ctrl.buf[1] = i != 0;
		if (n > r->size) {
			n = r->size;
			usb->ctrl.buf[1] |= 2;
		}
		n--;
		memcpy(&usb->ctrl.buf[2], (const char *)buf + i, n);
		memset(&usb->ctrl.buf[n + 2], 0, r->size - n - 1);
		usbd_setup_vendor(usb->ctrl.urb, URB_DIR_OUT, 9, 0x21, 0x200 | r->id, (_uint16)usb->inst.iface,
			usb->ctrl.buf, r->size + 1);
		if ((err = usbd_io(usb->ctrl.urb, usb->ctrl.pipe, NULL, usb, 0)) != EOK)
			break;
		while ((err = usbd_urb_status(usb->ctrl.urb, &status, &length)) == EBUSY)
			delay(100);
		if (err != EOK)
			break;
		if ((status & USBD_URB_STATUS_MASK) != USBD_STATUS_CMP) {
			err = EIO;
			break;
		}
	}
	if (i < len && i == 0) {
		DPRINTF(("error(%d)=%d\n", err, i));
		errno = err;
		return -1;
	}
	return i;
}

static void usb_intr(struct usbd_urb *urb, struct usbd_pipe *pipe, void *handle)
{
	struct usb_ipod			*usb = handle;
	int						notify = 0;

	pthread_sleepon_lock();
	usb->flags = (usb->flags & ~USB_FLAG_INTR) | USB_FLAG_DATA;
	if (usb->flags & USB_FLAG_WAIT)
		pthread_sleepon_signal(usb);
	else
		notify = 1;
	pthread_sleepon_unlock();
	if (notify)
		usb_notify(usb);
}

static int usb_read(struct ipod_dev *dev, void *buf, unsigned len, int timeout, int min)
{
	struct usb_ipod			*usb = dev->priv;
	unsigned char			tmp[4];
	struct hid_report		*r;
	unsigned				status, length;
	unsigned				n;
	int						i, total, err, flags;
	char					*p = buf;

	err = 0;
	total = 0;
	flags = 0;
	do {
		if (usb->udev == NULL) {
			err = EBADF;
			break;
		}
		if (usb->rdlen != 0) {
			n = usb->rdlen > len - total ? len - total : usb->rdlen;
			memcpy(p, usb->rdptr, n);
			p += n;
			usb->rdptr += n;
			total += n;
			if ((usb->rdlen -= n) != 0)
				break;
		}
		pthread_sleepon_lock();
		if (usb->flags & USB_FLAG_DATA) {
			usb->flags &= ~USB_FLAG_DATA;
			pthread_sleepon_unlock();
			while ((err = usbd_urb_status(usb->intr.urb, &status, &length)) == EBUSY)
				delay(10);
			if (err == EOK && length > 2) {
				for (i = 0; i < usb->ninput; i++) {
					if (usb->intr.buf[0] == usb->reports[i].id) {
						usb->rdptr = &usb->intr.buf[2];
						usb->rdlen = usb->reports[i].size - 1;
						if (i != 0) {
							r = usb->reports;
							memcpy(tmp, r, sizeof(tmp));
							memcpy(r, &usb->reports[i], sizeof(tmp));
							memcpy(&usb->reports[i], tmp, sizeof(tmp));
						}
						break;
					}
				}
				if (usb->rdlen != 0)
					continue;
			}
			pthread_sleepon_lock();
		}
		if (total == 0 && timeout != 0)
			usb->flags |= USB_FLAG_WAIT;
		if (!(usb->flags & USB_FLAG_INTR)) {
			usb->flags |= USB_FLAG_INTR;
			pthread_sleepon_unlock();
			usbd_setup_interrupt(usb->intr.urb, URB_DIR_IN | URB_SHORT_XFER_OK, usb->intr.buf, usb->intr.size);
			while ((err = usbd_io(usb->intr.urb, usb->intr.pipe, usb_intr, usb, USBD_TIME_INFINITY)) == EBUSY)
				delay(10);
			pthread_sleepon_lock();
		}
		if (usb->flags & USB_FLAG_WAIT) {
			if (err == EOK) {
				err = pthread_sleepon_timedwait(usb, timeout * 1000000LL);
				timeout = 0;
			}
			usb->flags &= ~USB_FLAG_WAIT;
		}
		flags = usb->flags;
		pthread_sleepon_unlock();
	} while ((flags & (USB_FLAG_INTR | USB_FLAG_DATA)) != USB_FLAG_INTR);
	if (err == EOK || total != 0)
		return total;
	errno = err;
	return -1;
}

static int usb_status(struct ipod_dev *dev)
{
	struct usb_ipod			*usb = dev->priv;

	if (usb->udev == NULL)
		return EBADF;
	if (dev->flags & 4)
		return ENOSYS;
	return EOK;
}

static int usb_hid_parse(struct usb_ipod *usb, int iface, int len, unsigned maxsize)
{
	struct hid_global		global;
	int						err;
	unsigned char			*p, *end;
	unsigned				usage;
	struct usbd_device		*udev = usb->udev;
	unsigned				tag, type, size, value;
	int						i;

	p = alloca(len);
	memset(p, 0, len);
	if ((err = usbd_descriptor(udev, 0, USB_DESC_REPORT, USB_RECIPIENT_INTERFACE, 0, iface, p, len)) != EOK)
		return err;
	usb->nreports = usb->ninput = 0;
	memset(&global, 0, sizeof(global));
	usage = 0;
	for (end = p + len; p < end; p += size) {
		tag = *p >> 4;
		type = (*p >> 2) & 3;
		if (tag == 15) {
			p++;
			size = *p++;
			tag = *p;
		} else if ((size = *p & 3) == 3) {
			size = 4;
		}
		p++;
		if (p + size > end) {
			fs_log(MODULE, 3, "Invalid HID report descriptor sizes");
			break;
		}
		switch (size) {
		case 0:
			value = 0;
			break;
		case 1:
			value = p[0];
			break;
		case 2:
		case 3:
			value = p[0] | p[1] << 8;
			break;
		default:
			value = p[0] | p[1] << 8 | p[2] << 16 | p[3] << 24;
			break;
		}
		switch (type) {
		case 0:
			switch (tag) {
			case 8:
			case 9:
				if ((value & 0x17f) != 0x102 || global.id > 0xff || global.size != 8 || usage != 0xff000001
					|| global.count <= 2 || global.count > 0xffff) {
					fs_log(MODULE, 3, "Unsuported HID %d report id=%u, valid=%#x size=%d usage=%#x", tag, global.id, value,
						global.size, usage);
					err = ENOMSG;
					break;
				}
				if (tag == 8) {
					i = usb->ninput++;
					if (usb->ninput >= MAX_REPORTS) {
						fs_log(MODULE, 3, "Too many HID report types %d", usb->ninput);
						err = ENOMSG;
						break;
					}
					if (maxsize != 0 && global.count > maxsize) {
						fs_log(MODULE, 3, "Input report id %d, size (%u) larger than HCD can handle (%u)", global.id,
							global.count, maxsize);
						break;
					}
				} else {
					for (i = usb->nreports; i > usb->ninput && usb->reports[i].size >= global.count; i--)
						;
					if (maxsize != 0 && global.count > maxsize)
						break;
				}
				if (usb->nreports < MAX_REPORTS)
					usb->nreports++;
				if (i + 1 < usb->nreports)
					memmove(&usb->reports[i + 1], &usb->reports[i], (usb->nreports - (i + 1)) * sizeof(usb->reports[0]));
				usb->reports[i].id = global.id;
				usb->reports[i].type = tag;
				usb->reports[i].size = global.count;
				break;
			case 10:
			case 12:
				break;
			default:
				goto unsupported;
			}
			DPRINTF(("?Main:%#x:data=%#x\n", tag, value));
			break;
		case 1:
			switch (tag) {
			case 0:
				global.page = value << 16;
				break;
			case 1:
			case 2:
				break;
			case 7:
				global.size = value;
				break;
			case 8:
				global.id = value;
				break;
			case 9:
				global.count = value;
				break;
			default:
				goto unsupported;
			}
			DPRINTF(("?Global:%#x:data=%#x(%d)\n", tag, value, value));
			break;
		case 2:
			switch (tag) {
			case 0:
				if (value <= 2)
					value += global.page;
				usage = value;
				break;
			default:
				goto unsupported;
			}
			DPRINTF(("?Local:%#x:data=%#x\n", tag, value));
			break;
		default:
			DPRINTF(("?Reserved:%#x:data=#%x\n", tag, value));
		unsupported:
			fs_log(MODULE, 3, "Unsuported HID report %d:%#x:%u", type, tag, value);
			err = ENOMSG;
			break;
		}
	}
	if (err == EOK && (usb->nreports == 0 || usb->ninput >= usb->nreports))
		return ENOMSG;
	return err;
}

static int usb_probe(struct usbd_device *udev, usbd_device_instance_t *inst, usbd_descriptors_t *ctrl,
	usbd_descriptors_t *intr, uint32_t *rlen)
{
	struct usbd_desc_node	*dnode, *hnode, *inode, *cnode;
	usbd_device_descriptor_t *ddesc;
	usbd_configuration_descriptor_t *cdesc;
	usbd_interface_descriptor_t *idesc;
	usbd_hid_descriptor_t	*hdesc;
	usbd_endpoint_descriptor_t *edesc;
	int						cidx, iidx, eidx;

	*rlen = 0;
	intr->endpoint.bLength = 0;
	ctrl->endpoint.bLength = 0;
	if ((ddesc = (usbd_device_descriptor_t *)usbd_parse_descriptors(udev, NULL, USB_DESC_DEVICE, 0, &dnode)) != NULL) {
		if (ddesc->bNumConfigurations != 1)
			inst->config = 0;
		if (ddesc->idVendor != 0x5ac || (ddesc->idProduct & 0xff00) != 0x1200)
			return EINVAL;
		for (cidx = 0; (cdesc = (usbd_configuration_descriptor_t *)usbd_parse_descriptors(udev, dnode,
			USB_DESC_CONFIGURATION, cidx, &cnode)) != NULL; cidx++) {
			for (iidx = 0; (idesc = (usbd_interface_descriptor_t *)usbd_parse_descriptors(udev, cnode,
				USB_DESC_INTERFACE, iidx, &inode)) != NULL; iidx++) {
				if (idesc->bInterfaceClass == USB_CLASS_HID && idesc->bInterfaceSubClass == 0
					&& idesc->bInterfaceProtocol == 0 && idesc->bNumEndpoints == 1
					&& (hdesc = (usbd_hid_descriptor_t *)usbd_parse_descriptors(udev, inode, USB_DESC_HID, 0,
					&hnode)) != NULL) {
					if (hdesc->bNumDescriptors == 0 || hdesc->bReportDescriptorType != USB_DESC_REPORT) {
						if (hdesc->bNumDescriptors > 1)
							fs_log(MODULE, 3, "Internal error, unexpected number of HID descriptors");
					} else {
						*rlen = hdesc->wDescriptorLength;
						inst->config = cdesc->bConfigurationValue;
						inst->iface = idesc->bInterfaceNumber;
						inst->alternate = idesc->bAlternateSetting;
						for (eidx = 0; (edesc = (usbd_endpoint_descriptor_t *)usbd_parse_descriptors(udev, inode,
							USB_DESC_ENDPOINT, eidx, NULL)) != NULL; eidx++) {
							switch (edesc->bmAttributes) {
							case 0:
								memcpy(ctrl, edesc, 8);
								break;
							case 3:
								memcpy(intr, edesc, 8);
								break;
							}
						}
					}
				}
			}
		}
	}
	if (ctrl->endpoint.bLength == 0 || intr->endpoint.bLength == 0)
		return EINVAL;
	return EOK;
}

static void usb_pipe_close(struct usb_pipe *p)
{
	if (p->pipe != NULL) {
		while (usbd_close_pipe(p->pipe) == EBUSY) {
			usbd_abort_pipe(p->pipe);
			delay(10);
		}
		p->pipe = NULL;
	}
	if (p->buf != NULL) {
		usbd_free(p->buf);
		p->buf = NULL;
	}
	if (p->urb != NULL) {
		usbd_free_urb(p->urb);
		p->urb = NULL;
	}
}

static int usb_pipe_open(struct usbd_device *udev, struct usb_pipe *p, usbd_descriptors_t *ep)
{
	int						err;

	if ((err = usbd_open_pipe(udev, ep, &p->pipe)) == EOK) {
		err = ENOMEM;
		if ((p->buf = usbd_alloc(p->size)) != NULL && (p->urb = usbd_alloc_urb(NULL)) != NULL)
			return EOK;
	}
	DPRINTF(("error(%d)\n", err));
	usb_pipe_close(p);
	return err;
}

static int usb_setup(struct usb_ipod *usb, usbd_descriptors_t *ctrl, usbd_descriptors_t *intr, unsigned rlen)
{
	usbd_hcd_info_t			info;
	char					buf[960];
	struct hid_report		*r;
	int						i, n, err;

	if ((err = usbd_select_config(usb->udev, usb->inst.config)) != EOK)
		return err;
	if ((err = usbd_select_interface(usb->udev, usb->inst.iface, usb->inst.alternate)) != EOK)
		return err;
	if (usbd_hcd_ext_info(usb->trans->conn, usb->inst.path, &info) != EOK)
		info.max_td_io = 0;
	if ((err = usb_hid_parse(usb, usb->inst.iface, rlen, info.max_td_io)) != EOK)
		return err;
	if (usb->trans->trans.driver->verbose > 5) {
		n = 0;
		for (i = 0, r = usb->reports; i < usb->nreports; i++, r++)
			n += sprintf(&buf[n], " %c%u:%02x:%u", i < usb->ninput ? 'I' : 'O', r->id, r->type, r->size);
		fs_log(MODULE, 5, "HID Reports%s", buf);
	}
	usb->intr.size = ctrl->endpoint.wMaxPacketSize;
	for (i = 0; i < usb->ninput; i++)
		if (usb->reports[i].size + 1 > usb->ctrl.size)
			usb->ctrl.size = usb->reports[i].size + 1;
	if ((err = usb_pipe_open(usb->udev, &usb->ctrl, ctrl)) != EOK)
		return err;
	usb->intr.size = usb->reports[usb->nreports - 1].size + 1;
	if ((err = usb_pipe_open(usb->udev, &usb->intr, intr)) != EOK) {
		usb_pipe_close(&usb->ctrl);
		return err;
	}
	return EOK;
}

static struct usb_ipod *usb_attach(struct usb_trans *trans, int path, int devno)
{
	usbd_device_instance_t	inst;
	usbd_descriptors_t		ctrl, intr;
	struct usbd_device		*udev;
	uint32_t				rlen;
	struct usb_ipod			*usb;
	int						err;

	memset(&inst, -1, sizeof(inst));
	inst.path = path;
	inst.devno = devno;
	if ((err = usbd_attach(trans->probe_conn, &inst, 0, &udev)) != EOK) {
		errno = err;
		return NULL;
	}
	err = usb_probe(udev, &inst, &ctrl, &intr, &rlen);
	usbd_detach(udev);
	if (err != EOK) {
		errno = err;
		return NULL;
	}
	if ((err = usbd_attach(trans->conn, &inst, sizeof(struct usb_ipod), &udev)) != EOK) {
		errno = err;
		return NULL;
	}
	usb = usbd_device_extra(udev);
	usb->trans = trans;
	usb->udev = udev;
	usb->inst = inst;
	if ((err = usb_setup(usb, &ctrl, &intr, rlen)) != EOK) {
		usbd_detach(usb->udev);
		usb->udev = NULL;
		errno = err;
		return NULL;
	}
	return usb;
}

static int usb_detach(struct usb_ipod *usb)
{
	int						err;

	usb_pipe_close(&usb->ctrl);
	usb_pipe_close(&usb->intr);
	if ((err = usbd_detach(usb->udev)) == EBUSY)
		usb_queue(usb, EVENT_REMOVE, 0);
	usb->udev = NULL;
	return err;
}

static int usb_insert(struct usb_trans *trans, struct usb_ipod *usb)
{
	struct ipod_dev			*dev;

	if ((usb->dev = dev = ipod_device_add(&trans->trans)) == NULL)
		return ENODEV;
	if (dev->trans->driver->verbose > 6)
		printf("USB_DEV_INSERT: found device %d:%d\n", usb->inst.path, usb->inst.devno);
	dev->name = trans->name;
	dev->transport = "usb";
	dev->id = usb->inst.path << 16 | usb->inst.devno;
	dev->format = "iui";
	dev->iface = usb->inst.iface;
	dev->proto_major = 0x102;
	dev->proto_minor = 0x107;
	dev->flags = (dev->flags & ~3) | 0x10;
	dev->priv = usb;
	timer_setdev(dev, ipod_dev_timer(dev));
	return EOK;
}

static void usb_remove(struct usb_trans *trans, struct usb_ipod *usb)
{
	if (usb->dev->trans->driver->verbose > 6)
		printf("USB_DEV_REMOVE: removed device %d:%d\n", usb->inst.path, usb->inst.devno);
	usb_detach(usb);
}

static void usb_event(struct usb_trans *trans, struct usb_ipod *usb, unsigned short type)
{
}

static void usb_event_notify(struct usb_trans *trans, struct usb_ipod *usb)
{
	if (usb->dev->notify != NULL)
		ipod_notify(usb->dev->notify);
}

static int usb_pulse(message_context_t *ctp, int code, unsigned flags, void *handle)
{
	struct usb_trans		*trans = handle;
	struct usb_ipod			*usb;
	unsigned short			type;
	int						arg;

	pthread_mutex_lock(&trans->mutex);
	while (trans->tail != trans->head) {
		usb = trans->events[trans->tail].usb;
		type = trans->events[trans->tail].type;
		arg = trans->events[trans->tail].arg;
		if (++trans->tail == NEVENTS)
			trans->tail = 0;
		pthread_mutex_unlock(&trans->mutex);
		switch (type) {
		case EVENT_INSERT:
			if (usb_insert(trans, usb) != EOK)
				usb_detach(usb);
			break;
		case EVENT_REMOVE:
			usb_remove(trans, usb);
			break;
		case EVENT_EVENT:
			usb_event(trans, usb, arg);
			break;
		case EVENT_NOTIFY:
			usb_event_notify(trans, usb);
			break;
		}
		pthread_mutex_lock(&trans->mutex);
	}
	pthread_mutex_unlock(&trans->mutex);
	return 0;
}

static void usb_queue(struct usb_ipod *usb, short type, unsigned short arg)
{
	struct usb_trans		*trans = usb->trans;
	int						i;

	pthread_mutex_lock(&trans->mutex);
	for (i = trans->tail; i != trans->head; i = i == NEVENTS - 1 ? 0 : i + 1) {
		if (trans->events[i].usb == usb && trans->events[i].type == type && trans->events[i].arg == arg) {
			pthread_mutex_unlock(&trans->mutex);
			return;
		}
	}
	trans->events[trans->head].usb = usb;
	trans->events[trans->head].type = type;
	trans->events[trans->head].arg = arg;
	if (++trans->head == NEVENTS)
		trans->head = 0;
	MsgSendPulse(trans->trans.globals->coid, 12, trans->code, 0);
	pthread_mutex_unlock(&trans->mutex);
}

static void usb_insertion(struct usbd_connection *conn, usbd_device_instance_t *inst)
{
	struct usb_trans		*trans = usb_transport();
	struct usb_ipod			*usb;

	if ((inst->ident.device & 0xff00) == 0x1200) {
		if (trans->conn == NULL)
			trans->conn = conn;
		if ((usb = usb_attach(trans, inst->path, inst->devno)) != NULL)
			usb_queue(usb, EVENT_INSERT, 0);
	}
}

static void usb_removal(struct usbd_connection *conn, usbd_device_instance_t *inst)
{
	struct usbd_device		*udev;
	struct usb_ipod			*usb;

	if ((udev = usbd_device_lookup(conn, inst)) != NULL) {
		if ((usb = usbd_device_extra(udev)) != NULL)
			usb_queue(usb, EVENT_REMOVE, 0);
	} else {
		DPRINTF(("ipod_removal: usbd_device_lookup failed dev=%d\n", inst->devno));
	}
}

static void usb_dev_event(struct usbd_connection *conn, usbd_device_instance_t *inst, _uint16 type)
{
	struct usbd_device		*udev;
	struct usb_ipod			*usb;

	if ((udev = usbd_device_lookup(conn, inst)) != NULL && (usb = usbd_device_extra(udev)) != NULL)
		usb_queue(usb, EVENT_EVENT, type);
}

static void usb_notify(struct usb_ipod *usb)
{
	usb_queue(usb, EVENT_NOTIFY, 0);
}

static int usb_options(struct iofs_driver *drv, char **path, char *options)
{
	static char				*opts[] = { "use", NULL };
	char					*value;
	int						opt;

	while ((opt = getsubopt(&options, opts, &value)) != -1) {
		switch (opt) {
		case 0:
			fs_log("", 5, "options: use:");
			return EL2HLT;
		default:
			return EINVAL;
		}
	}
	return EOK;
}

static int usb_connect(struct iofs_driver *drv, struct usb_trans *trans, char **path)
{
	usbd_funcs_t			funcs = { _USBDI_NFUNCS, usb_insertion, usb_removal, usb_dev_event };
	usbd_device_ident_t		ident = { 0x5ac, USBD_CONNECT_WILDCARD, USBD_CONNECT_WILDCARD, USBD_CONNECT_WILDCARD,
		USBD_CONNECT_WILDCARD };
	usbd_connect_parm_t		parm;
	int						err;

	parm = (usbd_connect_parm_t){ *path, USB_VERSION, USBD_VERSION, 0, 0, NULL, 0, &ident, NULL,
		USBD_CONNECT_WAIT };
	if ((err = pthread_mutex_init(&trans->mutex, NULL)) != EOK)
		return err;
	if ((trans->code = pulse_attach(drv->globals->dpp, MSG_FLAG_ALLOC_PULSE, 0, usb_pulse, trans)) == -1) {
		pthread_mutex_destroy(&trans->mutex);
		return errno;
	}
	if ((err = usbd_connect(&parm, &trans->probe_conn)) != EOK) {
		pulse_detach(drv->globals->dpp, trans->code, 0);
		pthread_mutex_destroy(&trans->mutex);
		return err;
	}
	parm.funcs = &funcs;
	if ((err = usbd_connect(&parm, &trans->conn)) != EOK) {
		usbd_disconnect(trans->probe_conn);
		pulse_detach(drv->globals->dpp, trans->code, 0);
		pthread_mutex_destroy(&trans->mutex);
		return err;
	}
	return EOK;
}

static int usb_mount(struct usb_trans *trans, const char *name, char *options)
{
	struct iofs_driver		*drv = trans->trans.driver;
	char					*path = NULL;
	int						err;

	if ((err = usb_options(drv, &path, options)) != EOK)
		return err;
	if (trans->conn == NULL && (err = usb_connect(drv, trans, &path)) != EOK)
		return err;
	if (trans->name != NULL)
		free(trans->name);
	trans->name = strdup(name);
	return EOK;
}

static int usb_unmount(struct ipod_transport *t)
{
	return 0;
}

static void usb_info(struct ipod_dev *dev, void *data)
{
	struct ipod_info		*info = data;
	struct usb_ipod			*usb;
	usbd_descriptors_t		*desc, *lang;
	char					*str;
	int						langid;

	if ((usb = dev->priv) == NULL)
		return;
	xmlbuf_add(info->xml, "usb", NULL);
	xmlbuf_addf(info->xml, "path", "%u", usb->inst.path);
	xmlbuf_addf(info->xml, "devno", "%u", usb->inst.devno);
	xmlbuf_addf(info->xml, "vendorid", "%#x", usb->inst.ident.vendor);
	xmlbuf_addf(info->xml, "productid", "%#x", usb->inst.ident.device);
	if ((desc = usbd_parse_descriptors(usb->udev, NULL, USB_DESC_DEVICE, 0, NULL)) != NULL) {
		xmlbuf_addf(info->xml, "usbver", "%u.%x", desc->device.bcdUSB >> 8, desc->device.bcdUSB & 0xff);
		xmlbuf_addf(info->xml, "devver", "%u.%x", desc->device.bcdDevice >> 8, desc->device.bcdDevice & 0xff);
		langid = 0;
		if ((lang = usbd_parse_descriptors(usb->udev, NULL, USB_DESC_STRING, 0, NULL)) != NULL)
			langid = lang->string.bString[0];
		if ((str = usbd_string(usb->udev, desc->device.iManufacturer, langid)) != NULL)
			xmlbuf_add(info->xml, "manufacturer", str);
		if ((str = usbd_string(usb->udev, desc->device.iProduct, langid)) != NULL)
			xmlbuf_add(info->xml, "product", str);
		if ((str = usbd_string(usb->udev, desc->device.iSerialNumber, langid)) != NULL)
			xmlbuf_add(info->xml, "serno", str);
	}
	xmlbuf_add(info->xml, NULL, NULL);
}

static struct usb_trans usb_trans = {
	{
		"ipod_transport",
		NULL, NULL, { NULL, NULL }, NULL,
		(int (*)(struct ipod_transport *, const char *, char *))usb_mount,
		usb_unmount,
		NULL,
		usb_open,
		usb_status,
		usb_write,
		usb_read,
		usb_info,
	},
};

static const struct iofs_type usb_types[] = {
	{ "=Sglobals", 0x584 },
	{ "=Shier_dir", 0x10 },
	{ "=Spathnode", 0x14 },
	{ "=Scachenode", 0x38 },
	{ "=Sfsys", 0x30 },
	{ "=Sfsocb", 0x18 },
	{ "=Sfsinode", 0x46 },
	{ "=Sfsattr", 0xe8 },
	{ "=Sfsmount", 0x7f0 },
	{ "=Sblkfsattr", 0x190 },
	{ "=Sdriver", 0x44 },
	{ "=Sdevice", 0x3c },
	{ "=Sipodmount", 0x1098 },
	{ "=Sipodattr", 0x128 },
	{ "=Sipodinode", 0x450 },
	{ "=Sipoddevice", 0x118 },
	{ "=Sipoddriver", 0x78 },
	{ "=Itransport_ver", 1 },
	{ "=Stransport", sizeof(struct ipod_transport) },
	{ NULL, 0 },
};

static struct usb_trans *usb_transport(void)
{
	return &usb_trans;
}

struct iofs_module iofs_module = {
	"usb_ipod",
	0x100,
	usb_types,
	{ NULL },
	&usb_trans.trans,
};
