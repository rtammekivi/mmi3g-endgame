#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <alloca.h>
#include <sys/stat.h>
#include <sys/slog.h>
#include "pfs.h"

__SRCVERSION("pfs.c $Rev$");

typedef struct mtp_buffer buffer_t;

static void *buffer_data(buffer_t *b);
static unsigned buffer_size(buffer_t *b);
static int buffer_alloc(buffer_t *b, unsigned size);
static int buffer_grow(buffer_t *b, unsigned size);
static int buffer_shrink(buffer_t *b, unsigned limit, unsigned size);

unsigned pfs_iohelper_debug = 0;
int pfs_debug = 0;
unsigned pfs_log_flags = 0;
FILE *pfs_logfp = 0;

void buffer_init(buffer_t *b)
{
	b->ptr = NULL;
	b->len = 0;
	b->data = buffer_data;
	b->size = buffer_size;
	b->alloc = buffer_alloc;
	b->grow = buffer_grow;
	b->shrink = buffer_shrink;
}

void buffer_free(buffer_t *b)
{
	if (b->ptr != NULL) {
		free(b->ptr);
		b->ptr = NULL;
	}
}

static void *buffer_data(buffer_t *b)
{
	return b->ptr;
}

static unsigned buffer_size(buffer_t *b)
{
	return b->len;
}

static int buffer_alloc(buffer_t *b, unsigned size)
{
	int err = 0;

	if (size > b->len) {
		if (b->ptr != NULL) {
			free(b->ptr);
			b->ptr = NULL;
		}
		if ((b->ptr = malloc(size)) == NULL)
			err = 26;
		else
			b->len = size;
	}
	return err;
}

static int buffer_grow(buffer_t *b, unsigned size)
{
	int err = 0;
	void *p;

	if (size > b->len) {
		if ((p = realloc(b->ptr, size)) == NULL)
			err = 26;
		else {
			b->ptr = p;
			b->len = size;
		}
	}
	return err;
}

static int buffer_shrink(buffer_t *b, unsigned limit, unsigned size)
{
	int err = 0;

	if (b->len > limit) {
		free(b->ptr);
		b->ptr = NULL;
		if ((b->ptr = malloc(size)) == NULL)
			err = 26;
		else
			b->len = size;
	}
	return err;
}

void pfs_log_open(const char *path)
{
	if (path != NULL) {
		pfs_logfp = fopen(path, (pfs_log_flags & 0x400) ? "a" : "w");
		if (pfs_logfp == NULL)
			fprintf(stderr, "Unable to open log file '%s'.  Default will be used\n", path);
	}
	if (pfs_logfp == NULL)
		pfs_logfp = stderr;
}

void pfs_wait_debugger(void)
{
	volatile int wait = 1;

	printf("attach debugger now\n");
	fprintf(pfs_logfp, "attach debugger now\n");
	while (wait)
		;
}

int pfs_mtp_log(const char *fmt, ...)
{
	va_list ap;
	char buf[200];
	int n;

	while (*fmt == '\n')
		fmt++;
	if (*fmt == '\0')
		return 0;
	va_start(ap, fmt);
	n = snprintf(buf, sizeof(buf), "%s(MTP): ", __progname);
	vsnprintf(buf + n, sizeof(buf) - n, fmt, ap);
	slogf(0x32000003, 5, "%s", buf);
	return n;
}

int pfs_dev_init(struct pfs_dev *dev)
{
	if (dev->x18 == NULL || dev->module == NULL) {
		fs_log(dev->name, 2, "Missing mount option on driver.");
		return 22;
	}
	dev->module = dev->driver->module->name;
	device_init(dev);
	return 0;
}

int pfs_dev_nomedia(struct pfs_dev *dev)
{
	device_nomedia(dev);
	return 0;
}

static int pfs_media_devctl(void *a, struct pfs_media *media, int c, int d, int e, int f, int g)
{
	int x = -1;
	struct pfs_dev *dev = media->dev;

	if (dev->dflags & 4)
		return 0x80000001;
	return dev->devctl(dev, &x, c, d, e, f, g);
}

static int pfs_media_verify(struct pfs_dev *dev)
{
	return dev->verify(dev);
}

static void pfs_media_info(struct pfs_dev *dev, struct pfs_mount *mnt)
{
	pfs_set_name((struct pfs_mtp *)dev, (char *)mnt->media + 0x110);
	xmlbuf_add(mnt->xml, "catagory", "media");
}

struct pfs_dev *pfs_dev_alloc(struct iofs_driver *drv)
{
	struct pfs_dev *dev;

	if ((dev = device_alloc(drv)) != NULL) {
		drv->cmd = pfs_media_devctl;
		drv->timer = pfs_media_verify;
		drv->info = pfs_media_info;
		dev->dflags |= 4;
		dev->blksize = 0x1000;
		dev->name = dev->driver->module->name;
		dev->module = dev->driver->module->name;
		dev->type = "media";
	}
	return dev;
}

int pfs_dev_destroy(struct pfs_dev *dev)
{
	device_destroy(dev);
	return 0;
}

int pfs_readdir(struct pfs_mount *mnt, struct iofs_dir *dir, struct hier_node *prev, int last)
{
	struct pfs_entry ent[64];
	struct pfs_dirctx ctx;
	struct pfs_dev *dev;
	struct fsinode *ino;
	struct pfs_entry *e;
	int n, idx, sum, unique, first, err, isdir;
	struct hier_node *node;
	struct hier_dir *d;

	dev = mnt->media->dev;
	ino = alloca(mnt->inodesize);
	ctx.has_parent = dir->parent != NULL;
	ctx.index = dir->index;
	e = ent;
	n = sizeof(ent) / sizeof(ent[0]);
	if (prev != NULL)
		e->handle = prev->w4;
	else
		e->handle = -1;
	e->mode = last;
	if ((n = dev->readdir(dev, &ctx, e, n, prev ? 1 : 3)) < 0) {
		if ((err = errno) == EAGAIN && prev != NULL)
			prev->w0 = (prev->w0 & 0xff000000) | 0xffffff;
		return err;
	}
	if (n > sizeof(ent) / sizeof(ent[0])) {
		fs_log(dev->driver->module->name, 2, "Too many files returned %d", n);
		return 302;
	}
	if (n == 0)
		return 0;
	unique = !(dir->flags & 1);
	while (n-- != 0) {
		isdir = S_ISDIR(e->mode) && !(e->mode & 1);
		idx = 0;
		first = 0;
		if (unique || (isdir && dev->unique))
			first = 1;
		if (first) {
			if ((idx = hier_alloc(mnt, 0, e->handle)) == 0)
				return 23;
		}
		if ((sum = pfs_fmtname(ino->name, mnt->namemax, e, idx, dev->unique)) == -1) {
			fs_log(dev->driver->module->name, 2, "Filename too long '%s', ignoring", ino->name);
			if (idx != 0)
				hier_free(mnt, idx);
			goto next;
		}
		if (idx == 0) {
			if ((idx = hier_alloc(mnt, sum, e->handle)) == 0)
				return 23;
		}
		node = (struct hier_node *)&mnt->nodes[idx << mnt->shift];
		if (first)
			node->w0 = (node->w0 & 0xffffff) | (sum << 24);
		if (S_ISDIR(e->mode)) {
			if (!(e->mode & 1))
				node->size = -2;
			else
				node->size = -1;
		} else if (e->size > 0xfffffffcULL)
			node->size = -3;
		else
			node->size = e->size;
		node->mtime = e->mtime;
		if (S_ISDIR(e->mode)) {
			if ((d = hier_getdir(mnt, idx, 1)) == NULL) {
				hier_free(mnt, idx);
				return 23;
			}
			dir->node->nlink++;
			d->w4 = (d->w4 & 0x1fffffff) | ((dir->attr & 0xffe00000) << 8);
			d->w8 = (d->w8 & 0xffffff) | ((dir->attr & 0x1fe000) << 11);
			d->w12 = (d->w12 & 0x7ffff) | ((dir->attr & 0x1fff) << 19);
			d->w8 = (d->w8 & 0xff000000) | 0xffffff;
		} else if (!S_ISREG(e->mode))
			dev->status |= 1;
		if (prev != NULL)
			prev->w0 = (prev->w0 & 0xff000000) | (idx & 0xffffff);
		else
			dir->node->w8 = (dir->node->w8 & 0xff000000) | idx;
		prev = (struct hier_node *)&mnt->nodes[idx << mnt->shift];
		ino->namelen = strlen(ino->name);
		ino->flags = 0x2002000;
		mcache_fsinode_set(mnt, idx, ino);
next:
		e++;
	}
	prev->w0 = (prev->w0 & 0xff000000) | 0xffffff;
	return 0;
}

static char *pfs_opts[] = {
	"use",
	NULL
};

static int pfs_options(struct pfs_mount *mnt, char *options, int arg)
{
	struct subopt_ctx ctx = { { mnt->name }, arg };
	char *value;
	int err;

	mnt->suboptflags = 0x20000;
	while (options != NULL && *options != '\0') {
		if (ctx.log.any) {
			if ((err = suboptif(&ctx, &options)) != 0)
				return err;
			continue;
		}
		switch (getsubopt(&options, pfs_opts, &value)) {
		case 0:
			fs_log(ctx.log.name, 5, "options: use");
			return 44;
		default:
			if (suboptfs(mnt, &ctx, &value) != 0 && (err = suboptif(&ctx, &value)) != 0)
				return err;
			break;
		}
	}
	return 0;
}

static void pfs_unmount(struct pfs_mount *mnt)
{
	struct pfs_dev *dev = mnt->media->dev;

	if (dev->unmount != NULL)
		dev->unmount(dev);
}

int pfs_getattr();
int pfs_op_e4();
int pfs_readlink();
void pfs_op_a4();
void pfs_op_b0();
int pfs_op_bc();
int pfs_devctl();
int pfs_op_b8();

int pfs_mount(struct pfs_mount *mnt, void *arg, char *options)
{
	struct pfs_dev *dev = mnt->media->dev;
	char *opts;
	int err;

	if (options != NULL && *options != '\0')
		opts = strcpy(_alloca(strlen(options) + 1), options);
	else
		opts = "";
	if ((err = pfs_options(mnt, opts, 0)) != 0)
		return err;
	mnt->iosize = 0x200;
	mnt->blkshift = 9;
	mnt->namemax = 0x400;
	mnt->stat = pfs_getattr;
	mnt->op_e4 = pfs_op_e4;
	mnt->readdir = pfs_readdir;
	mnt->readlink = pfs_readlink;
	mnt->op_a4 = pfs_op_a4;
	mnt->op_b0 = pfs_op_b0;
	mnt->op_bc = pfs_op_bc;
	mnt->devctl = pfs_devctl;
	mnt->unmount = pfs_unmount;
	mnt->op_b8 = pfs_op_b8;
	if (dev->info != NULL && (err = dev->info(dev, mnt->xml)) != 0)
		return err;
	return 0;
}

struct iofs_fsys pfs_fsys = {
	"fsys",
	{ 0, 0, 0, 0 },
	0x7f0,
	0x100,
	0x448,
	{ 0, 0 },
	2,
	pfs_mount
};

static int iohelper_init(iohelper_t *h, unsigned rsize, unsigned wsize, int fd, int arg);
static int iohelper_deinit(iohelper_t *h);
static int iohelper_read(iohelper_t *h, void *buf, unsigned size, unsigned *nread);
static int iohelper_write(iohelper_t *h, const void *buf, unsigned size);
static int iohelper_flush(iohelper_t *h);
static int iohelper_cancel();
static unsigned iohelper_get_cached(iohelper_t *h);
static void iohelper_reset(iohelper_t *h);
static void iohelper_set_op(iohelper_t *h, unsigned short op, int p1, int p2);
static int iohelper_reset_device();
static int iohelper_get_mode(iohelper_t *h);
static int iohelper_nop();
static int iohelper_read_packets(iohelper_t *h, void *buf, unsigned size, unsigned *got);
static int iohelper_write_packets(iohelper_t *h, const void *buf, unsigned size, unsigned *sent);

#define MTP_LOG(lvl, args...)	if ((lvl) <= 2 && pfs_iohelper_debug >= (lvl)) fs_log("MTP", (lvl), args)

int iohelper_create(iohelper_t *h)
{
	int err = 0;

	if ((h->d = malloc(sizeof(*h->d))) == NULL)
		err = 26;
	else {
		h->d->buf = NULL;
		h->d->cached = 0;
		h->d->rsize = 0;
		h->d->wsize = 0;
		h->d->fd = -1;
		h->d->arg = 0;
		h->d->mode = 0;
		h->d->tranid = 0;
		h->d->eof = 0;
		h->d->tmp = NULL;
		h->d->tmpsize = 0;
		h->init = iohelper_init;
		h->deinit = iohelper_deinit;
		h->read = iohelper_read;
		h->write = iohelper_write;
		h->flush = iohelper_flush;
		h->cancel = iohelper_cancel;
		h->get_cached = iohelper_get_cached;
		h->reset = iohelper_reset;
		h->set_op = iohelper_set_op;
		h->reset_device = iohelper_reset_device;
		h->get_mode = iohelper_get_mode;
		h->nop = iohelper_nop;
	}
	return err;
}

void iohelper_destroy(iohelper_t *h)
{
	iohelper_deinit(h);
	free(h->d);
}

static int iohelper_init(iohelper_t *h, unsigned rsize, unsigned wsize, int fd, int arg)
{
	int err = 0;

	if (rsize == 0 || wsize == 0 || fd < 0)
		return 24;
	MTP_LOG(5, "IoHelper_Init: cbReadPacketSize=%d, cbWrite=%d, cbCache=%d", rsize, wsize, wsize);
	h->d->fd = fd;
	h->d->rsize = rsize;
	h->d->wsize = wsize;
	h->d->arg = arg;
	h->d->buf = malloc(wsize < rsize ? rsize : wsize);
	if (h->d->buf == NULL)
		err = 26;
	if (err != 0) {
		void *p = h->d;

		if ((p = *(void **)p) != NULL)
			free(p);
	}
	return err;
}

static int iohelper_deinit(iohelper_t *h)
{
	if (h->d->fd != 0)
		h->d->fd = -1;
	if (h->d->buf != NULL) {
		free(h->d->buf);
		h->d->buf = NULL;
	}
	if (h->d->tmp != NULL) {
		free(h->d->tmp);
		h->d->tmp = NULL;
	}
	h->reset(h);
	return 0;
}

static int iohelper_read(iohelper_t *h, void *buf, unsigned size, unsigned *nread)
{
	int hr = 0;
	unsigned done = 0;
	unsigned n, len, npackets;
	unsigned got;

	if (buf == NULL || nread == NULL)
		return 24;
	*nread = 0;
	if (h->d->mode != 1) {
		h->d->mode = 1;
		if (h->d->cached != 0)
			h->d->cached = 0;
	}
	n = size > h->d->cached ? h->d->cached : size;
	if (n != 0) {
		memcpy(buf, h->d->buf, n);
		done = n;
		MTP_LOG(5, "IoHelper_Read: read %d bytes from cache!! BufferLen=%u, pBuffer=%p / %02x %02x %02x", n, size, buf, ((unsigned char *)buf)[0], ((unsigned char *)buf)[1], ((unsigned char *)buf)[2]);
		memmove(h->d->buf, h->d->buf + done, h->d->cached - done);
		h->d->cached -= done;
	}
	if (done < size && !h->d->eof) {
		npackets = (size - done) / h->d->rsize;
		len = npackets * h->d->rsize;
		got = 0;
		if (len != 0) {
			hr = iohelper_read_packets(h, (char *)buf + done, len, &got);
			if (hr == 5)
				goto out;
			if (hr != 0)
				goto out;
			done += got;
			MTP_LOG(5, "CIoHelper_Read: cbCompleted=%d, cbBufferLen=%d, ShortPacket=%d", got, len, got < len);
			if (got < len)
				h->d->eof = 1;
		}
		if (done < size && !h->d->eof) {
			MTP_LOG(5, "IoHelper_Read: cbBufferLen=%d, nPackets=%d, cbToRead=%d, PacketSize=%d", size, 1, size - done, h->d->rsize);
			hr = iohelper_read_packets(h, h->d->buf, h->d->rsize, &got);
			if (hr == 5)
				goto out;
			if (hr != 0)
				goto out;
			h->d->cached = got;
			if (got < h->d->rsize)
				h->d->eof = 1;
			n = size - done > h->d->cached ? h->d->cached : size - done;
			if (n != 0) {
				memcpy((char *)buf + done, h->d->buf, n);
				done += n;
				memmove(h->d->buf, h->d->buf + n, h->d->cached - n);
				h->d->cached -= n;
			}
		}
	}
	*nread = done;
out:
	if (hr != 0)
		MTP_LOG(2, "ERROR: MTP READ FAILED!!! hr=%d (%#x)", hr, hr);
	return hr;
}

static int iohelper_write(iohelper_t *h, const void *buf, unsigned size)
{
	int hr = 0;
	unsigned sent = 0;
	unsigned n = 0;
	unsigned whole, npackets, space;
	unsigned rem;

	if (buf == NULL || size == 0)
		return 24;
	if (h->d->mode != 2) {
		h->d->mode = 2;
		if (h->d->cached != 0)
			h->d->cached = 0;
		if (size > 11) {
			h->d->tranid = ((unsigned *)buf)[2];
			MTP_LOG(5, "CIoHelperWrite: set tranID=%#x, opCode=%#x", h->d->tranid, ((unsigned short *)buf)[3]);
		}
	}
	if (h->d->cached != 0) {
		space = h->d->wsize - h->d->cached;
		if ((n = size) > space)
			n = space;
		memcpy(h->d->buf + h->d->cached, buf, n);
		h->d->cached += n;
		if (h->d->cached == h->d->wsize) {
			hr = iohelper_write_packets(h, h->d->buf, h->d->cached, &sent);
			if (hr == 5)
				goto out;
			if (hr != 0)
				goto out;
			if (h->d->cached != sent) {
				hr = 30;
				goto out;
			}
			h->d->cached = 0;
		}
	}
	npackets = (size - n) / h->d->wsize;
	whole = npackets * h->d->wsize;
	rem = (size - n) % h->d->wsize;
	if (whole != 0) {
		hr = iohelper_write_packets(h, (const char *)buf + n, whole, &sent);
		if (hr == 5)
			goto out;
		if (hr != 0)
			goto out;
		if (whole != sent) {
			hr = 30;
			goto out;
		}
	}
	if (rem != 0) {
		memcpy(h->d->buf, (const char *)buf + n + whole, rem);
		h->d->cached = rem;
	}
out:
	if (hr != 0)
		MTP_LOG(2, "ERROR: MTP WRITE FAILED!!! hr=%d", hr);
	return hr;
}

static int iohelper_flush(iohelper_t *h)
{
	int hr = 0;
	unsigned got = 0;
	unsigned short *p, *tmp;
	unsigned size;

	if (h->d->mode == 2) {
		h->d->eof = 0;
		if (h->d->cached != 0) {
			if (h->d->op == 5 && (h->d->cached & 127) == 0 && h->d->wsize > 128) {
				memset(h->d->buf + h->d->cached, 0, h->d->wsize - h->d->cached);
				h->d->cached = h->d->wsize;
			}
			hr = iohelper_write_packets(h, h->d->buf, h->d->cached, &got);
			if (hr == 5)
				goto out;
			if (hr != 0)
				goto out;
			if (h->d->cached != got) {
				hr = 30;
				h->d->cached = 0;
				goto out;
			}
		}
		if (h->d->cached % h->d->wsize == 0) {
			hr = iohelper_write_packets(h, NULL, 0, &got);
			if (hr == 5) {
				h->d->cached = 0;
				goto out;
			}
			if (hr != 0)
				goto out;
		}
		if (h->d->tmpsize > 200000) {
			free(h->d->tmp);
			h->d->tmp = NULL;
			h->d->tmpsize = 0;
		}
	} else if (h->d->mode == 1) {
		MTP_LOG(5, "Read cache is not empty: throwing away %d bytes", h->d->cached);
		h->d->cached = 0;
		if (!h->d->eof) {
			size = 0x1000;
			p = tmp = malloc(size);
			if (tmp == NULL) {
				p = (unsigned short *)h->d->buf;
				size = h->d->rsize;
			}
			do {
				hr = iohelper_read_packets(h, p, size, &got);
				if (hr == 5) {
					if (tmp != NULL)
						free(tmp);
					goto out;
				}
				if (hr != 0) {
					if (tmp != NULL)
						free(tmp);
					goto out;
				}
			} while (got == size);
			if (got > 11 && (got & 3) == 0 && got <= 40 && p[0] == got && p[1] == 0 && p[2] == 3 &&
				*(unsigned *)&p[4] == h->d->tranid) {
				if (p != (unsigned short *)h->d->buf)
					memcpy(h->d->buf, p, got);
				h->d->cached = got;
				h->d->eof = 1;
				free(tmp);
				return hr;
			}
			free(tmp);
		}
	}
out:
	h->d->eof = 0;
	h->d->mode = 0;
	return hr;
}

static unsigned iohelper_get_cached(iohelper_t *h)
{
	return h->d->cached;
}

static void iohelper_reset(iohelper_t *h)
{
	h->d->mode = 0;
	h->d->tranid = 0;
	h->d->cached = 0;
	h->d->eof = 0;
}

static void iohelper_set_op(iohelper_t *h, unsigned short op, int p1, int p2)
{
	h->d->op = op;
	h->d->p1 = p1;
	h->d->p2 = p2;
}

static int iohelper_cancel(iohelper_t *h)
{
	return iohelper_reset_device(h);
}

static int iohelper_read_packets(iohelper_t *h, void *buf, unsigned size, unsigned *got)
{
	int n;
	int hr;

	if (buf == NULL || got == NULL)
		return 24;
	if ((n = ptp_read(h->d->fd, buf, size)) >= 0) {
		*got = n;
		return 0;
	}
	if (errno == ETIMEDOUT)
		hr = 29;
	else if (errno == ENODATA)
		hr = 12;
	else if (errno == ENODEV)
		hr = 5;
	else
		hr = 30;
	*got = 0;
	return hr;
}

static int iohelper_write_packets(iohelper_t *h, const void *buf, unsigned size, unsigned *sent)
{
	int n;
	int hr;

	if (sent == NULL)
		return 24;
	if (h->d->tmpsize < size) {
		if (h->d->tmp != NULL)
			free(h->d->tmp);
		h->d->tmp = NULL;
		h->d->tmpsize = 0;
		h->d->tmp = malloc(size);
		if (h->d->tmp == NULL)
			return 26;
		h->d->tmpsize = size;
	}
	memcpy(h->d->tmp, buf, size);
	*sent = n = ptp_write(h->d->fd, h->d->tmp, size);
	if (n == size)
		return 0;
	if (n < 0) {
		if (errno == ETIMEDOUT)
			hr = 29;
		else if (errno == ENODATA)
			hr = 28;
		else if (errno == ENODEV)
			hr = 5;
		else
			hr = 30;
		*sent = 0;
		return hr;
	}
	return 30;
}

static int iohelper_get_mode(iohelper_t *h)
{
	return h->d->mode;
}

static int iohelper_reset_device(iohelper_t *h)
{
	int hr = 0;
	int err;

	if ((err = ptp_cancel(h->d->fd, h->d->tranid)) != 0) {
		if (err == ETIMEDOUT)
			hr = 29;
		else if (err == ENODATA)
			hr = 12;
		else if (err == ENODEV)
			hr = 5;
		else
			hr = 30;
	}
	return hr;
}

static int iohelper_nop()
{
	return 0;
}

int pfs_op_e4(void *ocb, struct iofs_dir *node, unsigned pos, unsigned *out)
{
	out[0] = 0;
	out[2] = 0;
	out[1] = (node->size + 511) >> 9;
	if (pos >= out[1])
		out[1] = 0;
	return 0;
}

int pfs_strategy(struct iofs_dir *node, unsigned flags, struct iofs_buf **bufs, int unused, unsigned n)
{
	struct pfs_dirctx ctx;
	struct pfs_dev *dev;
	struct iofs_buf *b;
	unsigned i;
	int len;
	int64_t off;

	dev = node->mnt->media->dev;
	if (!(flags & 1))
		return 0;
	ctx.has_parent = node->parent != NULL;
	ctx.index = node->index;
	for (i = 0; i < n; i++) {
		b = bufs[i];
		if (b->flags & 0x8000) {
			len = b->nblk << 9;
			off = (int64_t)b->blkno << 9;
			if (node->size - off < len)
				len = node->size - off;
			MTP_LOG(5, "MTP");
			if (dev->read(dev, &ctx, b->data, len, off) != len)
				return 5;
		}
	}
	return 0;
}

void pfs_op_a4(void *ocb, struct iofs_dir *node)
{
	node->strategy = pfs_strategy;
}

void pfs_op_b0(struct pfs_mount *mnt, struct iofs_dir *node, int a, int b)
{
	struct pfs_dirctx ctx;
	struct pfs_dev *dev = mnt->media->dev;

	if (dev->close != NULL) {
		ctx.has_parent = node->parent != NULL;
		ctx.index = node->index;
		dev->close(dev, &ctx, a, b);
	}
}
