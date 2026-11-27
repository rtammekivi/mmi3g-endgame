#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <alloca.h>
#include <sys/stat.h>
#include "hbext.h"

__SRCVERSION("fsys.c $Rev$");

struct hbext_dirent {
	unsigned				id;
	unsigned				mode;
	const char				*name;
};

struct subopt_ctx {
	struct {
		const char			*name;
		unsigned			any;
	}						log;
	int						arg;
};

struct iofs_fsys {
	const char				*name;
	void					*_reserved0[4];
	int						mntsize;
	int						attrsize;
	int						inodesize;
	void					*_reserved1[2];
	int						version;
	int						(*mount)(struct hbext_mnt *mnt, void *arg, char *options);
};

struct iofs_buf {
	char					_pad0[0x1c];
	unsigned				blkno;
	unsigned				nblk;
	char					_pad1[0x2a - 0x24];
	short					flags;
	void					*data;
};

extern struct hbext_state *hbext_state;

struct hier_dir {
	unsigned				w0;
	unsigned				w4;
	unsigned				w8;
	unsigned				w12;
};

int hier_alloc(struct hbext_mnt *mnt, int sum, unsigned id);
struct hier_dir *hier_getdir(struct hbext_mnt *mnt, int idx, int create);
void mcache_fsinode_set(struct hbext_mnt *mnt, int idx, struct iofs_entry *ino);
int hbext_readdir_menu();
int fsys_fmtname(char *buf, int size, struct hbext_dirent *ent);
int copyuri(char *dst, int size, const char *src, const char *keep);
int path_sum(const char *path);
int hbext_control_stat();
void notify();
int suboptif(struct subopt_ctx *ctx, char **value);
int suboptfs(struct hbext_mnt *mnt, struct subopt_ctx *ctx, char **value);
void hbext_control_notify(struct hbext_mnt *mnt);
int fsys_stat(struct hbext_mnt *mnt, struct iofs_entry *ino, unsigned flags, const char *name);
int fsys_readlink(struct hbext_mnt *mnt, struct iofs_dir *dir, void *a, void *b);
int hbextdrive_readlink_current();
int hier_nfiles(struct hbext_mnt *mnt, struct iofs_dir *dir, int flags);
int hbext_control_open();
int fsys_op_e4(void *ocb, struct iofs_dir *node, unsigned pos, unsigned *out);
void fsys_op_a4(void *ocb, struct iofs_dir *node);
void fsys_op_b0(struct hbext_mnt *mnt, struct iofs_dir *node, int a, int b);
int fsys_op_bc(struct hbext_mnt *mnt, struct iofs_dir *dir);
int fsys_devctl(struct hbext_mnt *mnt, void *ctp, struct iofs_dir *dir, void *msg, int dcmd, void *data, int n, int *ret);

int fsys_readdir(struct hbext_mnt *mnt, struct iofs_dir *dir, struct hier_node *prev, int last)
{
	unsigned				path[512];
	struct hbext_dirent		ent[64];
	struct hbext_dev		*dev;
	struct iofs_entry		*ino;
	struct iofs_dir			*d;
	struct hbext_dirent		*e;
	int						n, sum, idx, err;

	dev = mnt->media->dev;
	ino = alloca(mnt->inodesize);
	if (dir->attr == mnt->menuid + 1)
		return hbext_readdir_menu(mnt, dir, prev);
	path[0] = 0;
	for (d = dir; path[0] < 512 && d->parent != NULL; d = d->parent) {
		path[++path[0]] = d->ino;
		if (path[0] >= 512)
			return ENOENT;
	}
	e = ent;
	n = sizeof(ent) / sizeof(ent[0]);
	if (prev != NULL)
		e->id = prev->w4;
	else
		e->id = -1;
	e->mode = last;
	if ((n = dev->readdir(dev, path, e, n, prev ? 1 : 3)) < 0) {
		if ((err = errno) == EAGAIN)
			prev->_unk00 = (prev->_unk00 & 0xff000000) | 0xffffff;
		return err;
	}
	if (n > sizeof(ent) / sizeof(ent[0])) {
		fs_log(dev->driver->module->name, 2, "Too many files returned %d", n);
		return 302;
	}
	if (n == 0)
		return 0;
	while (n-- != 0) {
		if ((sum = fsys_fmtname(ino->name, mnt->namemax, e)) == -1) {
			fs_log(dev->driver->module->name, 2, "Filename to long '%s', ignoring", ino->name);
			goto next;
		}
		idx = hier_alloc(mnt, sum, e->id);
		if (prev != NULL)
			prev->_unk00 = (prev->_unk00 & 0xff000000) | (idx & 0xffffff);
		else
			dir->node->w8 = (dir->node->w8 & 0xff000000) | idx;
		prev = (struct hier_node *)&mnt->table[idx << mnt->shift];
		ino->mtime = 0;
		ino->atime = 0;
		ino->ctime = 0;
		ino->serial = ino->index;
		if (S_ISDIR(e->mode)) {
			struct hier_dir *h = hier_getdir(mnt, idx, 1);

			dir->node->nlink++;
			h->w4 = (h->w4 & 0x1fffffff) | ((dir->attr & 0xffe00000) << 8);
			h->w8 = (h->w8 & 0xffffff) | ((dir->attr & 0x1fe000) << 11);
			h->w12 = (h->w12 & 0x7ffff) | ((dir->attr & 0x1fff) << 19);
			h->w8 = (h->w8 & 0xff000000) | 0xffffff;
		} else if (!S_ISREG(e->mode))
			dev->dstatus |= 1;
		ino->namelen = strlen(ino->name);
		ino->flags = 0x2002000;
		mcache_fsinode_set(mnt, idx, ino);
next:
		e++;
	}
	prev->_unk00 = (prev->_unk00 & 0xff000000) | 0xffffff;
	return 0;
}

static char *fsys_opts[] = {
	"use",
	NULL
};

static int fsys_options(struct hbext_mnt *mnt, char *options, int arg)
{
	struct subopt_ctx ctx = { { mnt->name }, arg };
	char *value;
	int err;

	mnt->suboptflags = 0x4000;
	while (options != NULL && *options != '\0') {
		if (ctx.log.any) {
			if ((err = suboptif(&ctx, &options)) != 0)
				return err;
			continue;
		}
		switch (getsubopt(&options, fsys_opts, &value)) {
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

static void fsys_unmount(struct hbext_mnt *mnt)
{
	struct hbext_dev *dev = mnt->media->dev;

	hbext_control_notify(mnt);
	dev->notify = NULL;
	if (dev->unmount != NULL)
		dev->unmount(dev);
}

int fsys_mount(struct hbext_mnt *mnt, void *arg, char *options)
{
	struct hbext_dev *dev = mnt->media->dev;
	char *opts;
	int err;

	if (options != NULL && *options != '\0')
		opts = strcpy(_alloca(strlen(options) + 1), options);
	else
		opts = "";
	if ((err = fsys_options(mnt, opts, 0)) != 0)
		return err;
	dev->notify = mnt;
	mnt->iosize = 0x200;
	mnt->blkshift = 9;
	mnt->namemax = 0x400;
	mnt->frsize = 0x400;
	mnt->stat = fsys_stat;
	mnt->op_e4 = fsys_op_e4;
	mnt->readdir = fsys_readdir;
	mnt->readlink = fsys_readlink;
	mnt->op_a4 = fsys_op_a4;
	mnt->op_b0 = fsys_op_b0;
	mnt->op_bc = fsys_op_bc;
	mnt->devctl = fsys_devctl;
	mnt->unmount = fsys_unmount;
	mnt->mflags |= 4;
	if (dev->info != NULL && (err = dev->info(dev, mnt->xml)) != 0)
		return err;
	return 0;
}

struct iofs_fsys fsys_fsys = {
	"fsys",
	{ 0, 0, 0, 0 },
	0x7f0,
	0x100,
	0x448,
	{ 0, 0 },
	1,
	fsys_mount
};

int fsys_op_e4(void *ocb, struct iofs_dir *node, unsigned pos, unsigned *out)
{
	out[0] = 0;
	out[2] = 0;
	out[1] = (node->size + 511) >> 9;
	if (pos >= out[1])
		out[1] = 0;
	return 0;
}

int fsys_strategy(struct iofs_dir *node, unsigned flags, struct iofs_buf **bufs, int unused, unsigned n)
{
	unsigned				path[512];
	struct hbext_dev		*dev;
	struct iofs_dir			*d;
	struct iofs_buf			*b;
	unsigned				i;
	int						len;
	int64_t					off;

	dev = node->mnt->media->dev;
	path[0] = 0;
	for (d = node; path[0] < 512 && d->parent != NULL; d = d->parent) {
		path[++path[0]] = d->ino;
		if (path[0] >= 512)
			return ENOENT;
	}
	for (i = 0; i < n; i++) {
		b = bufs[i];
		if ((flags & 1) && (b->flags & 0x8000)) {
			len = b->nblk << 9;
			off = (int64_t)b->blkno << 9;
			if (node->size - off < len)
				len = node->size - off;
			if (0)
				fs_log("", 5, "");
			if (dev->read(dev, path, b->data, len, off) != len)
				return EIO;
		}
	}
	return 0;
}

void fsys_op_a4(void *ocb, struct iofs_dir *node)
{
	if (hbext_control_open(ocb, node) != 0)
		node->strategy = fsys_strategy;
}

void fsys_op_b0(struct hbext_mnt *mnt, struct iofs_dir *node, int a, int b)
{
	unsigned				path[512];
	struct hbext_dev		*dev = mnt->media->dev;
	struct iofs_dir			*d;

	if (dev->close != NULL) {
		path[0] = 0;
		for (d = node; d->parent != NULL; d = d->parent) {
			path[++path[0]] = d->ino;
			if (path[0] > 511)
				return;
		}
		dev->close(dev, path, a, b);
	}
}

int fsys_fmtname(char *buf, int size, struct hbext_dirent *ent)
{
	char					*p = buf;
	const char				*name = ent->name;

	if (*name == '.' && size > 3) {
		*p++ = '%';
		*p++ = '2';
		*p++ = 'E';
		size -= 3;
		name++;
	}
	if (copyuri(p, size, name, "/") >= size)
		return -1;
	return path_sum(buf);
}

int fsys_stat(struct hbext_mnt *mnt, struct iofs_entry *ino, unsigned flags, const char *name)
{
	unsigned				path[512];
	struct hbext_dirent		ent;
	struct hbext_dev		*dev = mnt->media->dev;
	struct iofs_dir			*d;

	if (ino->ino - 2 <= 1)
		return hbext_control_stat(mnt, ino, flags, name);
	ino->flags &= ~0x1000000;
	if (name != NULL)
		flags |= 0x2000;
	ino->mode = 0x8124;
	if ((flags & 0x200) && ino->ino != 0 && hier_getdir(mnt, ino->ino, 0) != NULL) {
		ino->mode = 0x416d;
		flags &= ~0x200;
	}
	path[1] = 0;
	if ((d = ino->dir) != NULL) {
		for (; d->parent != NULL && path[1] < 511; d = d->parent) {
			path[++path[1] + 1] = d->ino;
			if (path[1] > 510)
				return ENOENT;
		}
	} else {
		ino->name[0] = '\0';
		ino->size = 0;
		flags &= ~0x2000;
	}
	if (flags & 0x2000) {
		ent.id = ino->index;
		if (dev->readdir(dev, &ino->index, &ent, 1, 0) == 0)
			return ENOENT;
		ino->mode = ent.mode;
		if (fsys_fmtname(ino->name, mnt->namemax, &ent) < 0)
			return ENOENT;
	}
	if (name != NULL && strcmp(ino->name, name) != 0)
		return ENOENT;
	ino->size = 0;
	ino->x28 = 0;
	ino->x2c = 0;
	ino->nlink = 1;
	ino->mtime = 0;
	ino->atime = 0;
	ino->ctime = 0;
	ino->serial = ino->index;
	if (S_ISDIR(ino->mode) && ino->nlink == 1)
		ino->nlink = 2;
	return 0;
}

static int fsys_notify(void *a, int b, int c, int d)
{
	notify(a, b, c, d);
	return 0;
}

int fsys_op_bc(struct hbext_mnt *mnt, struct iofs_dir *dir)
{
	unsigned				path[512];
	struct hbext_dev		*dev = mnt->media->dev;
	struct iofs_dir			*d;

	path[0] = 0;
	for (d = dir; path[0] < 512 && d->parent != NULL; d = d->parent) {
		path[++path[0]] = d->ino;
		if (path[0] >= 512)
			return ENOENT;
	}
	if (dev->notifyfn != NULL)
		return dev->notifyfn(dev, path, fsys_notify, dir->x78 < 0 ? dir : NULL);
	return 0;
}

int fsys_devctl(struct hbext_mnt *mnt, void *ctp, struct iofs_dir *dir, void *msg, int dcmd, void *data, int n, int *ret)
{
	unsigned				path[512];
	struct hbext_dev		*dev = mnt->media->dev;
	struct iofs_dir			*d;
	int						nfiles;

	if (dir->attr == 2)
		path[0] = -1;
	else {
		path[0] = 0;
		for (d = dir; path[0] < 512 && d->parent != NULL; d = d->parent) {
			path[++path[0]] = d->ino;
			if (path[0] >= 512)
				return ENOENT;
		}
	}
	if (dcmd == 0x216) {
		if (dev->nfiles != NULL) {
			if ((nfiles = hier_nfiles(mnt, dir, 0)) == -1)
				return errno;
			if (nfiles < 0) {
				nfiles = dev->nfiles(dev, path);
				if (nfiles >= 0 && dir->x50 != 0)
					nfiles += 2;
			}
			if (nfiles >= 0) {
				*ret = nfiles;
				return 0;
			}
		}
		return 0x80000001;
	}
	return dev->op58(dev, path, msg, dcmd, data, n, ret);
}

int hbext_play_path(struct hbext_mnt *mnt, char *buf, size_t size)
{
	char					path[600];
	int						n;

	path[0] = '\0';
	if (copyuri(path, sizeof(path), hbext_state->path, "%") >= 600)
		return 0;
	n = straddstr("..", 0, &buf, &size);
	n += straddstr(path, 0, &buf, &size);
	return n;
}

int fsys_readlink(struct hbext_mnt *mnt, struct iofs_dir *dir, void *a, void *b)
{
	unsigned				path[512];
	struct hbext_dev		*dev = mnt->media->dev;
	struct iofs_dir			*d;

	if (dir->attr == 3)
		return hbextdrive_readlink_current(mnt, dir, a, b);
	if (dev->readlink == NULL)
		return ENOSYS;
	path[0] = 0;
	for (d = dir; path[0] < 512 && d->parent != NULL; d = d->parent) {
		path[++path[0]] = d->ino;
		if (path[0] >= 512)
			return ENOENT;
	}
	return dev->readlink(dev, path, a, b);
}
