#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <pthread.h>
#include <unistd.h>
#include <process.h>
#include <sys/neutrino.h>
#include <sys/usbdi.h>
#include "pfs.h"

#define PTP_TRACE		0
#define TRACE(args)		if (PTP_TRACE) fs_log args

struct ptp_epinfo {
	unsigned short			addr[4];
	unsigned short			size[4];
};

struct ptp {
	int						verbose;
	char					name[32];
	unsigned short			vendor;
	unsigned short			product;
	struct ptp_epinfo		epinfo;
	usbd_device_instance_t	inst;
	struct usbd_device		*device;
	struct usbd_pipe		*ctrl;
	struct usbd_pipe		*in;
	struct usbd_pipe		*out;
	struct usbd_pipe		*intr;
	struct usbd_urb			*urb;
	int						bcdusb;
	int						x78;
	int						bufsize;
	void					*buffer;
	void					*handle;
	struct ptp_driver		*drv;
	int						rtimeout;
	int						wtimeout;
};

struct ptp_vp {
	unsigned short			vendor;
	unsigned short			product;
	unsigned short			any;
};

struct ptp_driver {
	int						verbose;
	int						ninsert;
	int						nremove;
	unsigned				bufopt;
	struct usbd_connection	*conn;
	int						code;
	int						coid;
	int						force;
	struct ptp				*attached[8];
	struct ptp				*ptp[8];
	pthread_mutex_t			mutex;
	int						head;
	int						tail;
	int						type[8];
	usbd_device_instance_t	inst[8];
	struct ptp_vp			*vp[4];
	short					nvp[4];
};

static struct ptp_driver *ptp_drv;
static unsigned short ptp_ms_signature[] = { 'M', 'S', 'F', 'T', '1', '0', '0', 0 };
static unsigned char ptp_ms_header[] = { 0x28, 0, 0, 0, 0, 1, 4, 0, 1 };
static unsigned char ptp_ms_mtp[18] = { 0, 1, 'M', 'T', 'P' };

int ptp_vend_prod_match(struct ptp_driver *drv, int id, unsigned short vendor, unsigned short product);

extern _uint32 usbd_pipe_endpoint32(struct usbd_pipe *pipe) __asm__("usbd_pipe_endpoint");
extern int usbdi_sync_io(struct usbd_device *device, int op, unsigned flags, unsigned request, unsigned rtype, unsigned value,
	unsigned index, int x, paddr_t addr, int *len);

static int send_usb_command(struct ptp *ptp, unsigned flags, unsigned short request, unsigned short rtype, unsigned short value,
	unsigned short index, void *data, int len)
{
	int status = ENOMEM;
	void *buf = NULL;
	_uint32 ustatus = -1;
	_uint32 ulen;
	struct usbd_urb *urb;

	TRACE(("PTP", 5, "enter send_usb_command(request=%#x, rtype=%#x, %#x, %#x, dlen=%d)", request, rtype, value, index, len));
	if (len == 0 || (buf = usbd_alloc(len)) != NULL) {
		if ((urb = usbd_alloc_urb(NULL)) != NULL) {
			if (buf != NULL && (flags & 2))
				memcpy(buf, data, len);
			usbd_setup_vendor(urb, flags, request, rtype, value, index, buf, len);
			status = usbd_io(urb, ptp->ctrl, NULL, ptp, 0);
			if (status == EBADF) {
				status = usbdi_sync_io(ptp->device, 1, flags | 0x20004, request, rtype, value, index, 0,
					buf != NULL ? usbd_mphys(buf) : 0, &len);
				if (status != 0)
					fs_log("PTP", 2, "send_usb_command: sync_io ERROR, request=%#x, status=%d", request, status);
			} else if (status == 0 && (status = usbd_urb_status(urb, &ustatus, &ulen)) != 0) {
				if (ustatus & 0x4000000)
					status = 0x104;
				else if ((ustatus & 0xffffff) == 4)
					status = 61;
				else if ((ustatus & 0xffffff) == 15)
					status = 19;
			}
			if (buf != NULL && (flags & 1))
				memcpy(data, buf, len);
			TRACE(("PTP", 5, "send_usb_command: return status=%d, status2=%#x", status, ustatus));
			usbd_free_urb(urb);
		}
		if (buf != NULL)
			usbd_free(buf);
	}
	return status;
}

static void ptp_event_put(struct ptp_driver *drv, int type, usbd_device_instance_t *inst)
{
	pthread_mutex_lock(&drv->mutex);
	drv->type[drv->head] = type;
	drv->inst[drv->head] = *inst;
	if (++drv->head == 8)
		drv->head = 0;
	pthread_mutex_unlock(&drv->mutex);
}

int ptp_event_get(void *handle, int *type, usbd_device_instance_t *inst)
{
	int n = 0;
	struct ptp_driver *drv = handle;

	pthread_mutex_lock(&drv->mutex);
	if (drv != NULL && drv->tail != drv->head) {
		*inst = drv->inst[drv->tail];
		*type = drv->type[drv->tail];
		if (++drv->tail == 8)
			drv->tail = 0;
		n++;
	}
	pthread_mutex_unlock(&drv->mutex);
	return n;
}

void ptp_set_verbose(struct ptp *ptp, int verbose)
{
	int i;

	ptp->verbose = verbose;
	for (i = 0; i < 8; i++) {
		if (ptp_drv->ptp[i] != NULL)
			ptp_drv->ptp[i]->verbose = verbose;
	}
}

void ptp_set_timeouts(struct ptp *ptp, int wr, int rd)
{
	if (ptp != NULL) {
		if (wr != 0) {
			if (wr == -1)
				wr = 0;
			ptp->wtimeout = wr;
		}
		if (rd != 0) {
			if (rd == -1)
				rd = 60000;
			ptp->rtimeout = rd;
		}
	}
}

int ptp_get_version(struct ptp *ptp)
{
	return ptp != NULL ? ptp->inst.path << 16 | ptp->inst.devno : ENODEV;
}

int ptp_get_iface(struct ptp *ptp)
{
	return ptp != NULL ? ptp->inst.iface : ENODEV;
}

int ptp_get_status(int fd, void *st)
{
	int status = ENODEV;
	struct ptp *ptp;
	unsigned len;

	if (ptp_drv != NULL && fd > 0 && fd <= 8 && (ptp = ptp_drv->ptp[fd - 1]) != NULL && ptp->device != NULL) {
		status = send_usb_command(ptp, URB_DIR_IN, 0x67, 0xa1, 0, 0, st, 4);
		if (status == 0) {
			len = *(unsigned short *)st;
			if ((len & 3) == 0 && len > 4 && len <= 20)
				status = send_usb_command(ptp, URB_DIR_IN, 0x67, 0xa1, 0, 0, st, len);
		}
	}
	return status;
}

int ptp_reset_device(int fd)
{
	int status = ENODEV;
	struct ptp *ptp;

	if (ptp_drv != NULL && fd > 0 && fd <= 8 && (ptp = ptp_drv->ptp[fd - 1]) != NULL)
		status = send_usb_command(ptp, URB_DIR_NONE, 0x66, 0x21, 0, 0, NULL, 0);
	TRACE(("PTP", 5, "exit ptp_reset_device: return status=%d", status));
	return status;
}

int ptp_usb_reset(int fd)
{
	int status = ENODEV;
	struct ptp *ptp;

	if (ptp_drv != NULL && fd > 0 && fd <= 8 && (ptp = ptp_drv->ptp[fd - 1]) != NULL && ptp->device != NULL)
		status = usbd_reset_device(ptp->device);
	return status;
}

int ptp_cancel(int fd, unsigned tranid)
{
	unsigned char req[6];
	struct ptp *ptp;
	int status;

	if (ptp_drv != NULL && fd > 0 && fd <= 8 && (ptp = ptp_drv->ptp[fd - 1]) != NULL) {
		TRACE(("PTP", 5, "enter ptp_cancel: ptp=%p, transId=%#x", ptp, tranid));
		req[0] = 1;
		req[1] = 0x40;
		req[2] = tranid;
		req[3] = tranid >> 8;
		req[4] = tranid >> 16;
		req[5] = tranid >> 24;
		status = send_usb_command(ptp, URB_DIR_OUT, 0x64, 0x21, 0, 0, req, 6);
		TRACE(("PTP", 5, "exit ptp_cancel: status=%d", status));
		return status;
	}
	return ENODEV;
}

int ptp_free(struct ptp *ptp)
{
	int status = 0;
	int n = 0;
	int i;
	int j;

	if (ptp == NULL)
		return ENODEV;
	TRACE(("PTP", 5, "enter ptp_free: ptp=%p, pid=%d", ptp, getpid()));
	for (i = 0; i < 8; i++) {
		if (ptp->drv->attached[i] == ptp) {
			ptp->drv->attached[i] = NULL;
			n++;
		}
	}
	if (n == 0) {
		fs_log("PTP", 5, "ptp_free: ENODEV!");
		return ENODEV;
	}
	if (ptp->out != NULL)
		usbd_abort_pipe(ptp->out);
	if (ptp->in != NULL)
		usbd_abort_pipe(ptp->in);
	if (ptp->urb != NULL) {
		pthread_sleepon_lock();
		pthread_sleepon_broadcast(ptp->urb);
		pthread_sleepon_unlock();
	}
	if (ptp->buffer != NULL)
		usbd_free(ptp->buffer);
	if (ptp->urb != NULL)
		usbd_free_urb(ptp->urb);
	if (ptp->device != NULL) {
		for (i = 0; i < 5 && (status = usbd_detach(ptp->device)) == EBUSY; i++) {
			TRACE(("PTP", 5, "ptp_free: EBUSY!! RETRY %d", i));
			usleep(100000);
		}
	}
	TRACE(("PTP", 5, "ptp_free: usbd_detach status=%d", status));
	for (j = 0; j < 8; j++) {
		if (ptp->drv->ptp[j] == ptp)
			ptp->drv->ptp[j] = NULL;
	}
	return status;
}

static void ptp_wakeup(void *urb)
{
	pthread_sleepon_lock();
	pthread_sleepon_broadcast(urb);
	pthread_sleepon_unlock();
}

static int ptp_bulk_wait(struct ptp *ptp, struct usbd_urb *urb, struct usbd_pipe *pipe, _uint32 *alen)
{
	unsigned short ep_status;
	_uint32 ustatus;
	int status;
	int status2;
	unsigned short ep;

	pthread_sleepon_lock();
	TRACE(("PTP", 5, "enter ptp_bulk_wait: urb=%p, pid=%u, tid=%d", urb, getpid(), pthread_self()));
	while ((status = usbd_urb_status(urb, &ustatus, alen)) == EBUSY)
		pthread_sleepon_wait(urb);
	pthread_sleepon_unlock();
	TRACE(("PTP", 5, "ptp_bulk_wait: status=%d, urb=%p, ustatus=%x, alen=%d, pid=%u, tid=%d", status, urb, ustatus, *alen, getpid(),
		pthread_self()));
	if (status != 0) {
		ep = usbd_pipe_endpoint32(pipe);
		status2 = usbd_status(ptp->device, 2, ep, &ep_status, 2);
		usbd_reset_pipe(pipe);
		if ((ustatus & 0xffffff) == 4)
			status = 61;
		else if (ustatus & USBD_STATUS_TIMEOUT)
			status = 0x104;
		fs_log("PTP", 2, "ptp_bulk_wait(in=%d): ustatus=%#x, ep=%#x, status2=%d, ep_status=%#x, ERROR status=%d", pipe == ptp->in,
			ustatus, ep, status2, ep_status, status);
		return status;
	}
	return 0;
}

int ptp_open(const char *name, int mode)
{
	struct ptp *ptp;
	int i;

	if (mode == -1)
		ptp = (struct ptp *)name;
	else
		ptp = (struct ptp *)strtoul(name, NULL, 16);
	TRACE(("PTP", 5, "ptp_open: name=%s, mode=%d pointer=%#x, pid=%d, tid=%d", mode == -1 ? "<pointer>" : name, mode, ptp, getpid(),
		pthread_self()));
	if (ptp == NULL || ((unsigned)ptp & 3) != 0) {
		errno = EINVAL;
		return -1;
	}
	for (i = 0; i < 8; i++) {
		if (ptp_drv->ptp[i] == NULL) {
			ptp_drv->ptp[i] = ptp;
			break;
		}
	}
	if (i == 8) {
		errno = ENFILE;
		return -1;
	}
	TRACE(("PTP", 5, "ptp_open: return fd=%d, ptp=%p, buffer=%p", i + 1, ptp, ptp->buffer));
	return i + 1;
}

int ptp_close(int fd)
{
	TRACE(("PTP", 5, "ptp_close: fd=%d, pid=%d, tid=%d", fd, getpid(), pthread_self()));
	if (ptp_drv == NULL)
		return 2;
	if (fd > 0 && fd <= 8)
		ptp_drv->ptp[fd - 1] = NULL;
	return 0;
}

void *ptp_get_ident(int fd, unsigned short *vendor, unsigned short *product)
{
	fd--;
	if (ptp_drv == NULL || fd < 0 || fd > 7)
		return NULL;
	if (ptp_drv->ptp[fd] == NULL)
		return NULL;
	if (vendor != NULL)
		*vendor = ptp_drv->ptp[fd]->vendor;
	if (product != NULL)
		*product = ptp_drv->ptp[fd]->product;
	return ptp_drv->ptp[fd]->name;
}

int ptp_get_epinfo(int fd, void *info)
{
	fd--;
	if (ptp_drv == NULL || fd < 0 || fd > 7)
		return -1;
	if (ptp_drv->ptp[fd] == NULL)
		return -1;
	TRACE(("PTP", 5, "pipeinfo=%p / %08x %08x %08x %08x", info, ((unsigned *)&ptp_drv->ptp[fd]->epinfo)[0],
		((unsigned *)&ptp_drv->ptp[fd]->epinfo)[1], ((unsigned *)&ptp_drv->ptp[fd]->epinfo)[2],
		((unsigned *)&ptp_drv->ptp[fd]->epinfo)[3]));
	memcpy(info, &ptp_drv->ptp[fd]->epinfo, 16);
	return 0;
}

int ptp_read(int fd, void *buf, int nbytes)
{
	char line[80];
	_uint32 alen;
	int nread;
	int count;
	struct ptp *ptp = NULL;
	void *ibuf;
	int status;
	int n;
	int i;
	char *p;
	int retries = 0;

	if (ptp_drv != NULL && fd > 0 && fd <= 8)
		ptp = ptp_drv->ptp[fd - 1];
	if (ptp == NULL) {
		errno = ENODEV;
		return -1;
	}
	nread = 0;
	ibuf = ptp->buffer;
	TRACE(("PTP", 5, "enter ptp_read: fd=%d, ptp=%p, ibuf=%p, nbytes=%d", fd, ptp, ibuf, nbytes));
	if (nbytes == 0)
		return 0;
	for (;;) {
		count = nbytes;
		if (count > ptp->bufsize)
			count = ptp->bufsize;
		usbd_setup_bulk(ptp->urb, URB_DIR_IN | URB_SHORT_XFER_OK, ibuf, count);
		status = usbd_io(ptp->urb, ptp->in, (void (*)(struct usbd_urb *, struct usbd_pipe *, void *))ptp_wakeup, ptp, ptp->rtimeout);
		if (status == 0)
			status = ptp_bulk_wait(ptp, ptp->urb, ptp->in, &alen);
		if (status != 0)
			break;
		if (ptp->verbose > 2) {
			fs_log("PTP", 5, "ptp_read: nread=%u, pos=%u, alen=%d, count=%d, ibuf /", count, nread, alen, retries);
			n = (alen + 3) / 4;
			if (n > 8)
				n = 8;
			strcpy(line, "    << ");
			p = line + 7;
			for (i = 0; i < n; i++) {
				sprintf(p, "%08x ", ((unsigned *)ibuf)[i]);
				p += strlen(p);
			}
			fs_log("PTP", 5, "%s", line);
		}
		memcpy((char *)buf + nread, ibuf, alen);
		nbytes -= alen;
		nread += alen;
		if (nbytes <= 0 || alen != count)
			break;
	}
	if (status == 0) {
		TRACE(("PTP", 5, "exit ptp_read: return %d", nread));
		status = nread;
	} else {
		TRACE(("PTP", 5, "exit ptp_read: ERROR, nbytes=%d, nread=%d, alen=%d, status(errno)=%d", nbytes, nread, alen, status));
		errno = status;
		status = -1;
	}
	return status;
}

int ptp_write(int fd, void *buf, int nbytes)
{
	char line[80];
	struct ptp *ptp = NULL;
	int off;
	int len;
	int status;
	int n;
	int i;
	char *p;

	if (ptp_drv != NULL && fd > 0 && fd <= 8)
		ptp = ptp_drv->ptp[fd - 1];
	if (ptp == NULL) {
		errno = ENODEV;
		return -1;
	}
	TRACE(("PTP", 5, "enter ptp_write: (fd=%d/ptp=%p, buffer=%p, wbuffer=%p, nbytes=%d) ptp=%p", fd, ptp, buf, ptp->buffer, nbytes, ptp));
	if (nbytes == 0)
		return 0;
	off = 0;
	while (nbytes != 0) {
		len = nbytes > ptp->bufsize ? ptp->bufsize : nbytes;
		memcpy(ptp->buffer, (char *)buf + off, len);
		usbd_setup_bulk(ptp->urb, URB_DIR_OUT, ptp->buffer, len);
		status = usbd_io(ptp->urb, ptp->out, (void (*)(struct usbd_urb *, struct usbd_pipe *, void *))ptp_wakeup, ptp, ptp->wtimeout);
		if (status == 0)
			status = ptp_bulk_wait(ptp, ptp->urb, ptp->out, NULL);
		if (ptp->verbose > 2) {
			unsigned *wbuf = ptp->buffer;

			fs_log("PTP", 5, "ptp_write: nbytes=%u, off=%u, status=%d, len=%d, obuf /", nbytes, off, status, len);
			n = (len + 3) / 4;
			if (n > 8)
				n = 8;
			strcpy(line, "    >> ");
			p = line + 7;
			for (i = 0; i < n; i++) {
				sprintf(p, "%08x ", wbuf[i]);
				p += strlen(p);
			}
			fs_log("PTP", 5, "%s", line);
		}
		if (status != 0) {
			if (ptp->verbose != 0)
				fs_log("PTP", 5, "exit ptp_write: ERROR, nbytes=%d, len=%d, status=%d", nbytes, len, status);
			errno = status;
			return -1;
		}
		nbytes -= len;
		off += len;
	}
	return off;
}

void ptp_set_force(struct ptp_driver *drv, int force)
{
	drv->force = force;
}

static int ptp_parse_descriptors(struct ptp *ptp, int *palt)
{
	unsigned char buf[40];
	struct usbd_desc_node *dnode;
	struct usbd_desc_node *enode;
	struct usbd_desc_node *inode;
	int found = 0;
	int alternate;
	int alt = *palt;
	usbd_configuration_descriptor_t *cdesc;
	usbd_device_descriptor_t *ddesc;
	usbd_interface_descriptor_t *idesc;
	usbd_endpoint_descriptor_t *edesc;
	char *str;
	int eix;
	int idx;
	int status;
	unsigned char code;

	TRACE(("PTP", 5, "enter ptp_parse_descriptors: config=%d, iface=%d, saved_alternate=%d", ptp->inst.config, ptp->inst.iface, alt));
	cdesc = usbd_configuration_descriptor(ptp->device, ptp->inst.config, NULL);
	ddesc = usbd_device_descriptor(ptp->device, &dnode);
	if (cdesc == NULL || ddesc == NULL)
		return ENODEV;
	ptp->bcdusb = ddesc->bcdUSB;
	ptp->vendor = ddesc->idVendor;
	ptp->product = ddesc->idProduct;
	if (alt >= 0) {
		TRACE(("PTP", 5, "ptp_parse: nInt=%d, bcdUSB=%x, Class=%d, SubC=%d, Prot=%d, vend=%#x, prod=%#x, man=%d, prd=%d",
			cdesc->bNumInterfaces, ddesc->bcdUSB, ddesc->bDeviceClass, ddesc->bDeviceSubClass, ddesc->bDeviceProtocol,
			ddesc->idVendor, ddesc->idProduct, ddesc->iManufacturer, ddesc->iProduct));
		if ((idx = ddesc->iManufacturer) != 0) {
			str = usbd_string(ptp->device, idx, 0);
			if (ptp->verbose != 0)
				fs_log("PTP", 5, "ptp_parse: MANUFACTURER=%s", str != NULL ? str : "<NULL>");
		}
		if ((idx = ddesc->iProduct) != 0) {
			str = usbd_string(ptp->device, idx, 0);
			if (ptp->verbose != 0)
				fs_log("PTP", 5, "ptp_parse: PRODUCT=%s", str != NULL ? str : "<NULL>");
			if (str != NULL) {
				strncpy(ptp->name, str, sizeof(ptp->name));
				ptp->name[sizeof(ptp->name) - 1] = 0;
			}
		}
	}
	alternate = alt;
	if (alt < 0)
		alternate = 0;
	while ((idesc = usbd_interface_descriptor(ptp->device, ptp->inst.config, ptp->inst.iface, alternate, &inode)) != NULL) {
		found = 0;
		TRACE(("PTP", 5, "ptp_parse_descriptors: INTERFACE: alt=%d, iface=%d, idesc=%p, Class=%d, SubC=%d, Prot=%d, nEP=%d", alternate,
			ptp->inst.iface, idesc, idesc->bInterfaceClass, idesc->bInterfaceSubClass, idesc->bInterfaceProtocol, idesc->bNumEndpoints));
		for (eix = 0; (edesc = (usbd_endpoint_descriptor_t *)usbd_parse_descriptors(ptp->device, inode, USB_DESC_ENDPOINT, eix,
			&enode)) != NULL; eix++) {
			TRACE(("PTP", 5, "ptp eix=%d, desc=%p, bmAttributes=%x, found=%#x", eix, edesc, edesc->bmAttributes, found));
			switch (edesc->bmAttributes) {
			case 0:
				if (usbd_open_pipe(ptp->device, (usbd_descriptors_t *)edesc, &ptp->ctrl) != 0)
					break;
				found |= 1;
				ptp->epinfo.addr[0] = edesc->bEndpointAddress;
				ptp->epinfo.size[0] = edesc->wMaxPacketSize;
				break;
			case 1:
				break;
			case 2:
				switch (edesc->bEndpointAddress & 0x80) {
				case 0:
					if (alt >= 0 && usbd_open_pipe(ptp->device, (usbd_descriptors_t *)edesc, &ptp->out) != 0)
						break;
					found |= 4;
					ptp->epinfo.addr[1] = edesc->bEndpointAddress;
					ptp->epinfo.size[1] = edesc->wMaxPacketSize;
					break;
				case 0x80:
					if (alt >= 0 && usbd_open_pipe(ptp->device, (usbd_descriptors_t *)edesc, &ptp->in) != 0)
						break;
					found |= 2;
					ptp->epinfo.addr[2] = edesc->bEndpointAddress;
					ptp->epinfo.size[2] = edesc->wMaxPacketSize;
					break;
				}
				break;
			case 3:
				if (alt >= 0 && usbd_open_pipe(ptp->device, (usbd_descriptors_t *)edesc, &ptp->intr) != 0)
					break;
				found |= 8;
				ptp->epinfo.addr[3] = edesc->bEndpointAddress;
				ptp->epinfo.size[3] = edesc->wMaxPacketSize;
				break;
			}
		}
		if (found == 15 && alt < 0) {
			if (alternate == 0 && ptp->drv->force != -1) {
				if (send_usb_command(ptp, URB_DIR_IN, 6, 0x80, 0x3ee, alternate, buf, 18) != 0) {
					usbd_reset_device(ptp->device);
					return ENODEV;
				}
				if (memcmp(buf + 2, ptp_ms_signature, 14) == 0 && buf[17] == 0) {
					code = buf[16];
					TRACE(("PTP", 5, "ptp_parse: MS_VendorCode=%u, config=%d", code, ptp->inst.config));
					if (send_usb_command(ptp, URB_DIR_IN, code, 0xc0, buf[17], 4, buf, 40) == 0 &&
						memcmp(buf, ptp_ms_header, 9) == 0 && memcmp(buf + 16, ptp_ms_mtp, 18) == 0)
						break;
					TRACE(("PTP", 5, "ptp_parse: reset_status=%d", 0));
				}
				if (ddesc->bDeviceClass == 6 && ddesc->bDeviceSubClass == 1 && ddesc->bDeviceProtocol == 1)
					break;
			}
			if (idesc->bInterfaceClass == 6 && idesc->bInterfaceSubClass == 1 && idesc->bInterfaceProtocol == 1)
				break;
			if (ptp->drv->force == -1 ||
				(ptp->drv->force != 0 && ptp_vend_prod_match(ptp->drv, 0, ptp->vendor, ptp->product) != 0)) {
				fs_log("PTP", 5, "force MTP: vendor=%#x, product=%#x", ptp->vendor, ptp->product);
				break;
			}
			found = 0;
		}
		if (alt >= 0)
			break;
		alternate++;
	}
	if (found == 15) {
		*palt = alternate;
		status = 0;
		if (alt > 0)
			status = usbd_select_interface(ptp->device, ptp->inst.iface, alt);
		TRACE(("PTP", 5, "ptp_parse: select_interface (iface=%d, alt=%d) status=%d", ptp->inst.iface, alt, status));
	} else
		status = ENODEV;
	TRACE(("PTP", 5, "ptp_parse_descriptors: found=%x, scan=%x, status=%d", found, alternate, status));
	return status;
}

void ptp_insertion(struct usbd_connection *conn, usbd_device_instance_t *inst)
{
	struct ptp_driver *drv = ptp_drv;

	if (drv == NULL) {
		TRACE(("PTP", 5, "ptp_insertion: ERROR"));
		return;
	}
	drv->ninsert++;
	drv->conn = conn;
	if (drv->verbose > 1)
		fs_log("PTP", 5, "ptp_insertion(%d): ptp_connection=%p, instance path=%d, devno=%d, config=%d, iface=%d", drv->ninsert,
			conn, inst->path, inst->devno, inst->config, inst->iface);
	ptp_event_put(drv, 1, inst);
	MsgSendPulse(drv->coid, 12, drv->code, 0);
}

static int ptp_attach_check(usbd_device_instance_t *inst, int *palt)
{
	usbd_connect_parm_t parm;
	struct usbd_connection *conn;
	struct usbd_device *device;
	struct ptp *ptp;
	int status;
	int err;
	int i;

	memset(&parm, 0, sizeof(parm));
	parm.vusb = USB_VERSION;
	parm.vusbd = USBD_VERSION;
	conn = NULL;
	err = usbd_connect(&parm, &conn);
	if (err != 0) {
		fs_log("PTP", 2, "ptp_attach_check: ERROR, usbd_connect failed, error=%d", err);
		return err;
	}
	status = usbd_attach(conn, inst, 0, &device);
	if (status == 0) {
		ptp = calloc(1, sizeof(*ptp));
		if (ptp == NULL)
			return ENOMEM;
		ptp->device = device;
		ptp->inst = *inst;
		ptp->drv = ptp_drv;
		ptp->verbose = ptp_drv->verbose;
		status = ptp_parse_descriptors(ptp, palt);
		free(ptp);
		for (i = 0; i < 5 && (err = usbd_detach(device)) == EBUSY; i++) {
			TRACE(("PTP", 5, "ptp_attach_check: EBUSY!! RETRY %d, pid=%d", i, getpid()));
			usleep(100000);
		}
	}
	if (conn != NULL)
		usbd_disconnect(conn);
	return status;
}

struct ptp *ptp_insert(void *handle, usbd_device_instance_t *inst)
{
	struct ptp_driver *drv = ptp_drv;
	usbd_hcd_info_t info;
	int alt = -1;
	struct usbd_device *device;
	struct ptp *ptp;
	int status;
	int n;
	int i;

	if (drv->verbose > 1)
		fs_log("PTP", 5, "enter ptp_insert: path=%d, devno=%d, conf=%d, iface=%d, INSERT %d, pid=%d, tid=%d", inst->path,
			inst->devno, inst->config, inst->iface, drv->ninsert, getpid(), pthread_self());
	status = ptp_attach_check(inst, &alt);
	TRACE(("PTP", 5, "ptp_insert: status=%d", status));
	if (status != 0) {
		errno = status;
		return NULL;
	}
	for (n = 0; n < 8 && drv->attached[n] != NULL; n++)
		;
	if (n == 8) {
		errno = ENOENT;
		return NULL;
	}
	for (i = 0; i < 5; i++) {
		status = usbd_attach(drv->conn, inst, sizeof(*ptp), &device);
		if (status != 0) {
			if (status == ENODEV)
				break;
			TRACE(("PTP", 5, "ptp_insert: usbd_attach failed, status=%d, RETRY %d", status, i));
			usleep(100000);
			continue;
		}
		status = usbd_hcd_ext_info(drv->conn, inst->path, &info);
		if (status != 0) {
			usbd_detach(device);
			break;
		}
		ptp = usbd_device_extra(device);
		ptp->device = device;
		ptp->inst = *inst;
		ptp->handle = handle;
		ptp->drv = drv;
		ptp->verbose = drv->verbose;
		ptp->rtimeout = ptp->wtimeout = 60000;
		ptp->bufsize = info.max_td_io & ~0x1ff;
		if (ptp->bufsize == 0)
			ptp->bufsize = 0x1000;
		else if (ptp->bufsize > 0x8000)
			ptp->bufsize = 0x8000;
		else if (ptp->bufsize < 0x800)
			ptp->bufsize = 0x800;
		if (ptp->drv->bufopt != 0 && ptp->drv->bufopt < ptp->bufsize)
			ptp->bufsize = ptp->drv->bufopt;
		if (ptp->verbose || ptp->drv->bufopt)
			fs_log("PTP", 5, "ptp_insert: buffer_size=%d (td_io=%d/opt=%u)", ptp->bufsize, info.max_td_io,
				ptp->drv->bufopt);
		drv->attached[n] = ptp;
		memset(&ptp->epinfo, 0, sizeof(ptp->epinfo));
		if ((status = ptp_parse_descriptors(ptp, &alt)) == 0 && (ptp->buffer = usbd_alloc(ptp->bufsize)) != NULL &&
			(ptp->urb = usbd_alloc_urb(NULL)) != NULL)
			return ptp;
		ptp_free(ptp);
		break;
	}
	errno = status;
	return NULL;
}

void ptp_removal(struct usbd_connection *conn, usbd_device_instance_t *inst)
{
	struct ptp_driver *drv = ptp_drv;

	if (drv == NULL) {
		TRACE(("PTP", 5, "ptp_removal: ERROR"));
		return;
	}
	drv->nremove++;
	drv->conn = conn;
	if (drv->verbose)
		fs_log("PTP", 5, "ptp_removal(%d): ptp_connection=%p, instance path=%d, devno=%d", drv->nremove, conn,
			inst->path, inst->devno);
	ptp_event_put(drv, 2, inst);
	MsgSendPulse(drv->coid, 12, drv->code, 0);
}

void *ptp_user_handle(void *arg, usbd_device_instance_t *inst)
{
	struct ptp_driver *drv = arg;
	void *handle = NULL;
	struct usbd_device *device;
	struct ptp *ptp;
	int i;

	if (drv->verbose > 1)
		fs_log("PTP", 5, "enter ptp_user_handle: ptp_connection=%p, instance=%p, path=%d, devno=%d, REMOVE %d", drv->conn,
			inst, inst->path, inst->devno, drv->nremove);
	if ((device = usbd_device_lookup(drv->conn, inst)) != NULL) {
		if (drv->verbose > 1)
			fs_log("PTP", 5, "ptp_user_handle: device=%p", device);
		if ((ptp = usbd_device_extra(device)) != NULL) {
			for (i = 0; i < 8; i++) {
				if (drv->attached[i] == ptp) {
					handle = ptp->handle;
					break;
				}
			}
			for (i = 0; i < 8; i++) {
				if (drv->ptp[i] == ptp)
					drv->ptp[i] = NULL;
			}
		}
	}
	return handle;
}

void ptp_event(struct usbd_connection *conn, usbd_device_instance_t *inst, _uint16 type)
{
	fs_log("PTP", 5, "ptp_event: connection=%p, instance=%p, evt_type=%d", conn, inst, type);
}

void ptp_alloc_driver(struct ptp_driver **pdrv)
{
	if (ptp_drv == NULL)
		ptp_drv = calloc(1, sizeof(*ptp_drv));
	*pdrv = ptp_drv;
}

int ptp_start_driver(int coid, int code, unsigned bufopt, int path, int devno, int iface)
{
	usbd_funcs_t funcs = { _USBDI_NFUNCS, ptp_insertion, ptp_removal, ptp_event };
	usbd_device_ident_t ident = { USBD_CONNECT_WILDCARD, USBD_CONNECT_WILDCARD, USBD_CONNECT_WILDCARD, USBD_CONNECT_WILDCARD,
		USBD_CONNECT_WILDCARD };
	usbd_connect_parm_t parm = { NULL, USB_VERSION, USBD_VERSION, 0, 1, NULL, 0, &ident, &funcs };
	struct usbd_connection *conn;
	struct ptp_driver *drv;
	int status;

	if ((drv = ptp_drv) == NULL)
		return ENOENT;
	if ((status = pthread_mutex_init(&drv->mutex, NULL)) != 0)
		return status;
	drv->bufopt = bufopt;
	drv->coid = coid;
	drv->code = code;
	if (path != -1)
		funcs.insertion = NULL;
	if ((status = usbd_connect(&parm, &conn)) != 0)
		fs_log("PTP", 5, "ptp_start_driver: ERROR, usbd_connect error: %s", strerror(status));
	else if (path != -1) {
		usbd_device_instance_t inst;

		memset(&inst, -1, sizeof(inst));
		inst.path = path;
		inst.devno = devno;
		inst.iface = iface;
		ptp_insertion(conn, &inst);
	}
	return status;
}

void ptp_free_driver(void)
{
	free(ptp_drv);
	ptp_drv = NULL;
}

int ptp_vend_prod_add(void *arg, int id, const char *str)
{
	struct ptp_driver *drv = arg;
	unsigned short vendor;
	unsigned short product;
	int any;
	struct ptp_vp *vp;
	int n;

	TRACE(("PTP", 5, "enter ptp_vend_prod_add: id=%d, vend_prod=%s", id, str));
	if (id >= 4)
		return -1;
	if (str[0] == '\0') {
		drv->nvp[id] = -1;
		return 1;
	}
	if (str[4] == '\0') {
		product = 0;
		any = 1;
		if ((n = sscanf(str, "%04hx", &vendor)) != 1)
			return -1;
	} else {
		any = 0;
		if ((n = sscanf(str, "%04hx%04hx", &vendor, &product)) != 2)
			return -1;
	}
	if (drv->nvp[id] < 0)
		return 1;
	if ((vp = realloc(drv->vp[id], ((n = drv->nvp[id]) + 1) * sizeof(*vp))) != NULL) {
		struct ptp_vp *e;

		drv->vp[id] = vp;
		e = &vp[n];
		e->vendor = vendor;
		e->product = product;
		e->any = any;
		drv->nvp[id]++;
	} else
		n = -1;
	TRACE(("PTP", 5, "exit ptp_vend_prod_add: i=%d, vend_id=%#x, prod_id=%#x, any=%d", n, vendor, product, any));
	return n;
}

int ptp_vend_prod_match(struct ptp_driver *drv, int id, unsigned short vendor, unsigned short product)
{
	int n = drv->nvp[id];
	int i;

	if (id >= 4)
		return 0;
	if (n < 0)
		return 1;
	for (i = 0; i < n; i++) {
		if (vendor == drv->vp[id][i].vendor && (drv->vp[id][i].any || product == drv->vp[id][i].product))
			return 1;
	}
	return 0;
}
