#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include <errno.h>
#include "pfs.h"

#define MTP_USB_FILE	"/home/builder/cruisecontrol-bin/projects/mediaware_12.7/svn/services/io-fs/drvr/media/pfs/transport_usb.c"
#define MTP_REASON(line, hr)	pfs_mtp_log("(%s:%d:%s) reason:%d\n", MTP_USB_FILE, (line), __FUNCTION__, (hr))
#define MTP_TRACE		0
#define TRACE(args)		if (MTP_TRACE) fs_log args
#define MTP_CHK(hr)	if ((hr) != 0) goto out; do { } while (0)

struct usb_ep {
	unsigned short			size;
	unsigned char			addr;
};

struct usb_eps {
	struct usb_ep			in;
	struct usb_ep			out;
	struct usb_ep			intr;
};

struct ptp_epinfo {
	unsigned short			x0;
	unsigned char			out_addr;
	unsigned char			x3;
	unsigned char			in_addr;
	unsigned char			x5;
	unsigned char			intr_addr;
	unsigned char			x7;
	unsigned short			x8;
	unsigned short			out_size;
	unsigned short			in_size;
	unsigned short			intr_size;
};

struct usb_container {
	unsigned				len;
	unsigned short			type;
	unsigned short			code;
	unsigned				tranid;
	unsigned				params[5];
};

struct usb_header {
	unsigned				len;
	unsigned short			type;
	unsigned short			code;
	unsigned				tranid;
};

struct usb_devstatus {
	unsigned short			len;
	unsigned short			code;
	unsigned char			data[32];
};

struct usb_priv {
	int						fd;
	iohelper_t				io;
	struct usb_eps			eps;
	struct usb_header		hdr;
	int						pending;
	unsigned short			code;
	unsigned				tranid;
	int						split;
	unsigned short			x60;
	int						x64;
	int						x68;
	int						arg;
};

int ptp_open(const char *path, int mode);
int ptp_close(int fd);

static int usb_create(struct mtp_transport *t);
static void usb_destroy(struct mtp_transport *t);
static int usb_open(struct mtp_transport *t, void *name, int arg, int b);
static int usb_close(struct mtp_transport *t);
static int usb_f18(struct mtp_transport *t);
static int usb_cancel(struct mtp_transport *t);
static int usb_send_op(struct mtp_transport *t, struct mtp_op *op);
static int usb_get_resp(struct mtp_transport *t, struct mtp_resp *resp);
static int usb_f20(struct mtp_transport *t, unsigned short *code);
static int usb_f24(struct mtp_transport *t, unsigned short *code);
static int usb_set_timeouts();
static int usb_data_begin(struct mtp_transport *t, unsigned *len);
static int usb_data_read(struct mtp_transport *t, void *buf, unsigned size, unsigned *nread);
static int usb_data_send_begin(struct mtp_transport *t, unsigned len);
static int usb_data_write(struct mtp_transport *t, void *buf, unsigned size);
static int usb_data_abort(struct mtp_transport *t);
static int usb_data_end(struct mtp_transport *t);
static int usb_f48(struct mtp_transport *t);
static int usb_f4c(struct mtp_transport *t, struct usb_devstatus *st);
static int usb_f50(struct mtp_transport *t, unsigned *rmax, unsigned *wmax);
static int usb_is_open(struct mtp_transport *t);
static int usb_get_eps(struct mtp_transport *t, struct usb_eps *eps);
static int ReadUsbHeader(struct mtp_transport *t, int type, struct usb_header *h);
static int usb_status(struct mtp_transport *t, int hr, unsigned short *status);
static int usb_check_status(struct mtp_transport *t, struct usb_devstatus *st);
int ptp_usb_reset(int fd);
int ptp_get_status(int fd, void *st);
int ptp_get_epinfo(int fd, struct ptp_epinfo *info);
static int usb_reset(struct mtp_transport *t);

static unsigned usb_max_transfer = 0;

int mtp_transport_init(struct mtp_transport *t, int type)
{
	int hr = 0;

	t->type = type;
	if (type == 0)
		hr = usb_create(t);
	return hr;
}

void mtp_transport_deinit(struct mtp_transport *t)
{
	if (t->type == 0)
		usb_destroy(t);
}

static int usb_create(struct mtp_transport *t)
{
	int hr;

	t->priv = malloc(sizeof(struct usb_priv));
	if (t->priv == NULL) {
		hr = 26;
		goto out;
	}
	hr = iohelper_create(&((struct usb_priv *)t->priv)->io);
	if (hr != 0)
		goto out;
	do { } while (0);
	((struct usb_priv *)t->priv)->fd = -1;
	((struct usb_priv *)t->priv)->pending = 0;
	((struct usb_priv *)t->priv)->code = 0x1000;
	((struct usb_priv *)t->priv)->tranid = 0;
	((struct usb_priv *)t->priv)->split = 0;
	((struct usb_priv *)t->priv)->x60 = 0;
	((struct usb_priv *)t->priv)->x64 = 0;
	((struct usb_priv *)t->priv)->x68 = 0;
	((struct usb_priv *)t->priv)->arg = 0;
	memset(&((struct usb_priv *)t->priv)->eps, 0, sizeof(struct usb_eps));
	t->open = usb_open;
	t->close = usb_close;
	t->send_op = usb_send_op;
	t->get_resp = usb_get_resp;
	t->f18 = usb_f18;
	t->cancel = usb_cancel;
	t->f20 = usb_f20;
	t->f24 = usb_f24;
	t->set_timeouts = usb_set_timeouts;
	t->data_begin = usb_data_begin;
	t->data_read = usb_data_read;
	t->data_send_begin = usb_data_send_begin;
	t->data_write = usb_data_write;
	t->data_abort = usb_data_abort;
	t->data_end = usb_data_end;
	t->f48 = usb_f48;
	t->f4c = usb_f4c;
	t->f50 = usb_f50;
out:
	return hr;
}

static void usb_destroy(struct mtp_transport *t)
{
	iohelper_destroy(&((struct usb_priv *)t->priv)->io);
	free(t->priv);
}

static int usb_open(struct mtp_transport *t, void *name, int arg, int b)
{
	char path[32];
	unsigned n;
	int hr;
	int fd;

	if (name == NULL)
		return 24;
	n = wcslen(name);
	if (n > 30)
		return 5;
	wcstombs(path, name, n);
	path[n] = 0;
	if (usb_is_open(t)) {
		hr = 1;
		goto out;
	}
	fd = ptp_open(path, 2);
	if (fd < 0)
		return 5;
	((struct usb_priv *)t->priv)->fd = fd;
	hr = usb_reset(t);
	if (hr != 0)
		goto out;
	hr = usb_get_eps(t, &((struct usb_priv *)t->priv)->eps);
	if (hr != 0)
		goto out;
	if (((struct usb_priv *)t->priv)->eps.in.size == 0 || ((struct usb_priv *)t->priv)->eps.out.size == 0 ||
		((struct usb_priv *)t->priv)->eps.intr.size == 0) {
		hr = 2;
		goto out;
	}
	hr = ((struct usb_priv *)t->priv)->io.init(&((struct usb_priv *)t->priv)->io, ((struct usb_priv *)t->priv)->eps.in.size,
		((struct usb_priv *)t->priv)->eps.out.size, ((struct usb_priv *)t->priv)->fd, (int)t);
	if (hr != 0)
		goto out;
	((struct usb_priv *)t->priv)->arg = arg;
out:
	if (hr != 0)
		usb_close(t);
	return hr;
}

static int usb_close(struct mtp_transport *t)
{
	if (((struct usb_priv *)t->priv)->fd > 0)
		ptp_close(((struct usb_priv *)t->priv)->fd);
	return 0;
}

static int usb_f18(struct mtp_transport *t)
{
	return 0;
}

static int usb_cancel(struct mtp_transport *t)
{
	return 0;
}

static int usb_send_op(struct mtp_transport *t, struct mtp_op *op)
{
	struct usb_container c;
	int hr = 0;
	unsigned short code = 0x1000;
	unsigned nparams = 0;
	unsigned tranid = 0;
	unsigned short status = 0x2000;
	unsigned len;
	unsigned i;
	register int busy asm("r10");

	if (op == NULL)
		return 24;
	asm ("" : "=r" (busy));
	hr = op->get_code(op, &code);
	MTP_CHK(hr);
	hr = op->get_nparams(op, &nparams);
	MTP_CHK(hr);
	hr = op->get_tranid(op, &tranid);
	MTP_CHK(hr);
	len = (unsigned short)(nparams * 4 + 12);
	c.len = len;
	c.type = 1;
	c.code = code;
	c.tranid = tranid;
	for (i = 0; i < nparams; i++) {
		hr = op->get_param(op, i, &c.params[i]);
		MTP_CHK(hr);
	}
	asm volatile ("" : : "r" (busy));
	hr = ((struct usb_priv *)t->priv)->io.write(&((struct usb_priv *)t->priv)->io, &c, len);
	usb_status(t, hr, &status);
	MTP_CHK(hr);
	hr = ((struct usb_priv *)t->priv)->io.flush(&((struct usb_priv *)t->priv)->io);
	if (hr == 5)
		goto out;
	usb_status(t, hr, &status);
	MTP_CHK(hr);
	((struct usb_priv *)t->priv)->code = code;
	((struct usb_priv *)t->priv)->tranid = tranid;
	((struct usb_priv *)t->priv)->pending = 0;
out:
	return hr;
}

static int usb_get_resp(struct mtp_transport *t, struct mtp_resp *resp)
{
	int hr = 0;
	unsigned *buf = NULL;
	struct usb_header h = { 0 };
	unsigned nread = 0;
	unsigned short status = 0x2000;
	unsigned n;
	unsigned cnt;

	if (resp == NULL)
		return 24;
	TRACE(("MTP", 5, "ReadResponse"));
	hr = ReadUsbHeader(t, 3, &h);
	MTP_CHK(hr);
	hr = resp->set_code(resp, h.code, 1);
	MTP_CHK(hr);
	hr = resp->set_tranid(resp, h.tranid);
	MTP_CHK(hr);
	n = h.len - 12;
	TRACE(("MTP", 5, "ReadResponse: UsbHeader.Len=%d, dwParamBytes=%d", h.len, n));
	if (n != 0) {
		unsigned *p;

		if (n > 0x3fc) {
			fs_log("MTP", 5, "ReadResponse ERROR, too much data, dwParamBytes=%lu", n);
			((struct usb_priv *)t->priv)->io.flush(&((struct usb_priv *)t->priv)->io);
			hr = 6;
			goto out;
		}
		if (n > 20)
			fs_log("MTP", 5, "Device sent too much data (%d bytes) as response parameters, ignoring extra", n);
		buf = malloc(n);
		if (buf == NULL) {
			hr = 26;
			goto out;
		}
		nread = 0;
		hr = ((struct usb_priv *)t->priv)->io.read(&((struct usb_priv *)t->priv)->io, buf, n, &nread);
		usb_status(t, hr, &status);
		MTP_CHK(hr);
		cnt = nread / 4;
		if (cnt > 5)
			cnt = 5;
		p = buf;
		for (n = 0; n < cnt; n++) {
			hr = resp->add_param(resp, p[n]);
			MTP_CHK(hr);
		}
	}
	hr = ((struct usb_priv *)t->priv)->io.flush(&((struct usb_priv *)t->priv)->io);
	usb_status(t, hr, &status);
out:
	TRACE(("MTP", 5, "ReadResponse Finalize"));
	if (buf != NULL)
		free(buf);
	return hr;
}

static int usb_f20(struct mtp_transport *t, unsigned short *code)
{
	struct usb_devstatus st;
	unsigned short rc = 0x2000;
	int hr;

	if (code == NULL)
		return 24;
	*code = 0x2000;
	((struct usb_priv *)t->priv)->pending = 0;
	hr = t->f4c(t, &st);
	if (hr == 0) {
		*code = st.code;
		hr = usb_check_status(t, &st);
		if (hr == 0)
			goto out;
	} else if (hr == 5)
		goto out;
	rc = 0x2000;
	hr = usb_f24(t, &rc);
	if (*code == 0x2000)
		*code = rc;
out:
	return hr;
}

static int usb_f24(struct mtp_transport *t, unsigned short *code)
{
	int hr = 0;
	int r;

	r = ptp_usb_reset(((struct usb_priv *)t->priv)->fd);
	if (r != 0)
		hr = r == 19 ? 5 : 27;
	return hr;
}

static int usb_set_timeouts()
{
	return 0;
}

static int usb_data_begin(struct mtp_transport *t, unsigned *len)
{
	int hr = 0;
	struct usb_header h = { 0 };
	unsigned short status = 0x2000;

	if (len == NULL)
		return 24;
	*len = 0;
	TRACE(("MTP", 5, "ReadDataHeader"));
	hr = ReadUsbHeader(t, 2, &h);
	MTP_CHK(hr);
	if (((struct usb_priv *)t->priv)->split == 0) {
		if (((struct usb_priv *)t->priv)->io.get_cached(&((struct usb_priv *)t->priv)->io) == 0 &&
			(unsigned short)(sizeof(h) % ((struct usb_priv *)t->priv)->eps.in.size) != 0)
			((struct usb_priv *)t->priv)->split = 2;
		else
			((struct usb_priv *)t->priv)->split = 1;
	}
	if (((struct usb_priv *)t->priv)->split == 2 && h.len != sizeof(h)) {
		hr = ((struct usb_priv *)t->priv)->io.flush(&((struct usb_priv *)t->priv)->io);
		usb_status(t, hr, &status);
		MTP_CHK(hr);
	}
	if (h.len == 0xffffffff)
		*len = h.len;
	else
		*len = h.len - sizeof(h);
out:
	TRACE(("MTP", 5, "ReadDataHeader Finalize"));
	return hr;
}

static int usb_data_read(struct mtp_transport *t, void *buf, unsigned size, unsigned *nread)
{
	int hr = 0;
	unsigned short status = 0x2000;
	unsigned rmax = 0;
	unsigned wmax = 0;
	unsigned got = 0;
	unsigned n;

	if (buf == NULL || nread == NULL)
		return 24;
	*nread = 0;
	hr = t->f50(t, &rmax, &wmax);
	MTP_CHK(hr);
	while (*nread < size) {
		n = size - *nread;
		if (n > rmax)
			n = rmax;
		hr = ((struct usb_priv *)t->priv)->io.read(&((struct usb_priv *)t->priv)->io, (char *)buf + *nread, n, &got);
		usb_status(t, hr, &status);
		MTP_CHK(hr);
		*nread += got;
		if (got < n) {
			TRACE(("MTP", 5, "TransUsb_ReadDataChunk: hr=%d, cbBytesRead=%d < cbBytesToRead=%d", hr, got, n));
			break;
		}
	}
out:
	return hr;
}

static int usb_data_send_begin(struct mtp_transport *t, unsigned len)
{
	struct usb_header h;
	unsigned short status = 0x2000;
	int hr;

	memset(&h, 0, sizeof(h));
	h.len = len + sizeof(h);
	h.type = 2;
	h.code = ((struct usb_priv *)t->priv)->code;
	h.tranid = ((struct usb_priv *)t->priv)->tranid;
	hr = ((struct usb_priv *)t->priv)->io.write(&((struct usb_priv *)t->priv)->io, &h, sizeof(h));
	usb_status(t, hr, &status);
	MTP_CHK(hr);
	if (((struct usb_priv *)t->priv)->split == 2 && len != 0) {
		hr = ((struct usb_priv *)t->priv)->io.flush(&((struct usb_priv *)t->priv)->io);
		usb_status(t, hr, &status);
		if (hr != 0)
			return hr;
	}
out:
	return hr;
}

static int usb_data_write(struct mtp_transport *t, void *buf, unsigned size)
{
	int hr = 0;
	unsigned short status = 0x2000;
	unsigned rmax = 0;
	unsigned wmax = 0;
	unsigned pos = 0;
	unsigned n;

	if (buf == NULL)
		return 24;
	hr = t->f50(t, &rmax, &wmax);
	MTP_CHK(hr);
	goto test;
	for (;;) {
		n = size - pos;
		if (n > wmax)
			n = wmax;
		hr = ((struct usb_priv *)t->priv)->io.write(&((struct usb_priv *)t->priv)->io, (char *)buf + pos, n);
		usb_status(t, hr, &status);
		MTP_CHK(hr);
		pos += n;
	test:
		if (pos >= size)
			break;
	}
out:
	return hr;
}

static int usb_data_abort(struct mtp_transport *t)
{
	return ((struct usb_priv *)t->priv)->io.cancel(&((struct usb_priv *)t->priv)->io);
}

static int usb_data_end(struct mtp_transport *t)
{
	unsigned short status = 0x2000;
	int hr;

	hr = ((struct usb_priv *)t->priv)->io.flush(&((struct usb_priv *)t->priv)->io);
	usb_status(t, hr, &status);
	TRACE(("MTP", 5, "CompleteTransfer Finalize"));
	return hr;
}

static int usb_f50(struct mtp_transport *t, unsigned *rmax, unsigned *wmax)
{
	if (rmax == NULL || wmax == NULL)
		return 24;
	if (usb_max_transfer == 0)
		usb_max_transfer = 0x10000;
	*rmax = usb_max_transfer;
	*wmax = usb_max_transfer;
	return 0;
}

static int usb_f48(struct mtp_transport *t)
{
	return ((struct usb_priv *)t->priv)->io.cancel(&((struct usb_priv *)t->priv)->io);
}

static int usb_is_open(struct mtp_transport *t)
{
	if (((struct usb_priv *)t->priv)->fd > 0)
		return 1;
	return 0;
}

static int ReadUsbHeader(struct mtp_transport *t, int type, struct usb_header *h)
{
	int hr = 0;
	unsigned short status = 0x2000;
	unsigned nread = 0;
	int retries;
	unsigned code;

	if (h == NULL)
		return 24;
	if (((struct usb_priv *)t->priv)->pending) {
		((struct usb_priv *)t->priv)->pending = 0;
		TRACE(("MTP", 5, "ReadUsbHeader: use UnprocessedHeader: %08x %08x %08x %08x",
			((unsigned *)&((struct usb_priv *)t->priv)->hdr)[0], ((unsigned *)&((struct usb_priv *)t->priv)->hdr)[1],
			((unsigned *)&((struct usb_priv *)t->priv)->hdr)[2], ((unsigned *)&((struct usb_priv *)t->priv)->hdr)[3]));
		if (((struct usb_priv *)t->priv)->hdr.type == type) {
			memcpy(h, &((struct usb_priv *)t->priv)->hdr, sizeof(*h));
			goto out;
		}
		hr = 4;
		MTP_REASON(0x3c0, hr);
		goto out;
	}
	retries = 0;
	nread = 0;
	while ((hr = ((struct usb_priv *)t->priv)->io.read(&((struct usb_priv *)t->priv)->io, &((struct usb_priv *)t->priv)->hdr,
		sizeof(*h), &nread)) == 0 &&
		(nread != sizeof(*h) || ((struct usb_priv *)t->priv)->hdr.tranid != ((struct usb_priv *)t->priv)->tranid)) {
		((struct usb_priv *)t->priv)->io.flush(&((struct usb_priv *)t->priv)->io);
		if (nread != 0)
			retries = 0;
		else if (++retries > 2)
			break;
	}
	usb_status(t, hr, &status);
	TRACE(("MTP", 5, "ReadUsbHeader: Read hr=%d, Trans=%d(%d), cbRead=%d", hr, ((struct usb_priv *)t->priv)->hdr.tranid,
		((struct usb_priv *)t->priv)->tranid, nread));
	MTP_CHK(hr);
	if (nread != sizeof(*h)) {
		hr = 12;
		goto out;
	}
	if (((struct usb_priv *)t->priv)->hdr.type == type) {
		memcpy(h, &((struct usb_priv *)t->priv)->hdr, sizeof(*h));
		goto out;
	}
	TRACE(("MTP", 5, "ReadUsbHeader: got Type=%d, wanted Type=%d", ((struct usb_priv *)t->priv)->hdr.type, type));
	if (type == 3 && ((struct usb_priv *)t->priv)->hdr.type == 2) {
		((struct usb_priv *)t->priv)->io.flush(&((struct usb_priv *)t->priv)->io);
		ReadUsbHeader(t, type, h);
	}
	((struct usb_priv *)t->priv)->pending = 1;
	hr = 4;
	code = ((struct usb_priv *)t->priv)->code;
	if (code != 0x9810 && code != 0x1007 && code != 0x9803 && code != 0x101b)
		MTP_REASON(0x41b, hr);
out:
	TRACE(("MTP", 5, "ReadUsbHeader: return hr=%d, pHeader / %08x %08x %08x %08x", hr, ((unsigned *)h)[0], ((unsigned *)h)[1],
		((unsigned *)h)[2], ((unsigned *)h)[3]));
	return hr;
}

static int usb_f4c(struct mtp_transport *t, struct usb_devstatus *st)
{
	int hr = 0;
	int r;

	r = ptp_get_status(((struct usb_priv *)t->priv)->fd, st);
	if (r != 0)
		hr = r == 19 ? 5 : 27;
	return hr;
}

static int usb_check_status(struct mtp_transport *t, struct usb_devstatus *st)
{
	return 0;
}

static int usb_status(struct mtp_transport *t, int hr, unsigned short *status)
{
	int r = 0;
	unsigned short code = 0x2000;

	if (hr == 5)
		return hr;
	if (hr != 0)
		r = t->f20(t, &code);
	if (status != NULL)
		*status = code;
	return r;
}

static int usb_get_eps(struct mtp_transport *t, struct usb_eps *eps)
{
	struct ptp_epinfo info;
	int hr;

	if (eps == NULL)
		return 24;
	memset(&info, 0, sizeof(info));
	hr = ptp_get_epinfo(((struct usb_priv *)t->priv)->fd, &info);
	if (hr == 0) {
		eps->in.addr = info.in_addr;
		eps->in.size = info.in_size;
		eps->out.addr = info.out_addr;
		eps->out.size = info.out_size;
		eps->intr.addr = info.intr_addr;
		eps->intr.size = info.intr_size;
	}
	return hr;
}

static int usb_reset(struct mtp_transport *t)
{
	return 0;
}
