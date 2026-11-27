#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/iofunc.h>
#include <sys/iomsg.h>
#include "pfs.h"

int pfs_num_files(struct pfs_dev *dev, int *val);
int pfs_io_msg(struct pfs_dev *dev, unsigned index, int rcvid, void *msg);
int io_devctl_common(void *ctp, struct iofs_dir *dir, int flags, void *msg, int dcmd, void *data, int n, int *ret);
void notify();

static __inline__ int str_before(const char *s, const char *p)
{
	return p - s - 1;
}

int pfs_fmtname(char *buf, int size, struct pfs_entry *ent, unsigned idx, int unique)
{
	char tmp[16];
	char *p = buf;
	const char *name = ent->name;
	int tlen = 0;
	char *dot = NULL;
	int n;

	if (*name == '.' && size > 3 && (idx == 0 || unique == 0)) {
		*p++ = '%';
		*p++ = '2';
		*p++ = 'E';
		size -= 3;
		name++;
	}
	n = copyuri(p, size, name, "/~");
	if (n >= size)
		return -1;
	if (idx != 0) {
		if (unique != 0 && (dot = strrchr(p, '.')) != NULL) {
			tlen = sprintf(tmp, "~%u~", idx);
			if (tlen + n >= size)
				return -1;
			memmove(dot + tlen, dot, n - str_before(p, dot));
		}
		if (dot == NULL) {
			size -= n;
			if (snprintf(p + n, size, "~%u", idx) >= size)
				return -1;
		} else
			memcpy(dot, tmp, tlen);
	}
	return path_sum(buf);
}

int pfs_getattr(struct pfs_mount *mnt, struct fsinode *ino, unsigned flags, const char *name)
{
	struct pfs_entry ent;
	struct pfs_dirctx ctx;
	struct pfs_dev *dev = mnt->media->dev;
	struct iofs_dir *dir;
	struct hier_node *node;
	int n;

	if (name != NULL)
		flags |= 0x2000;
	ino->mode = 0x8124;
	if ((flags & 0x200) && ino->ino != 0 && hier_getdir(mnt, ino->ino, 0) != NULL) {
		ino->mode = 0x416d;
		flags &= ~0x200;
	}
	if ((dir = ino->dir) == NULL) {
		ino->name[0] = '\0';
		flags &= ~0x2000;
	}
	if (flags & 0x2000) {
		ent.handle = ino->handle;
		ctx.has_parent = dir->parent != NULL;
		ctx.index = dir->index;
		if ((n = dev->readdir(dev, &ctx, &ent, 1, 0)) <= 0)
			return n == -1 ? errno : ENOENT;
		ino->mode = ent.mode;
		if (pfs_fmtname(ino->name, mnt->namemax, &ent, (dev->unique || !(dir->flags & 1)) ? ino->ino : 0, dev->unique) < 0)
			return ENOENT;
		flags &= ~0x2200;
	}
	ino->flags &= ~0x1000000;
	if (name != NULL && strcmp(ino->name, name) != 0) {
		ino->flags |= 0x2000;
		mcache_fsinode_set(mnt, ino->ino, ino);
		return ENOENT;
	}
	if (flags & 0xb00) {
		ino->size = 0;
		ino->x28 = 0;
		ino->x2c = 0;
		ino->nlink = 1;
		ino->mtime = ino->atime = ino->ctime = mnt->ctime;
		if (flags & 0x300) {
			if (ino->ino == 1) {
				ino->size = 0;
				ino->mode = 0x416d;
				ino->handle = -1;
			} else {
				node = (struct hier_node *)&mnt->nodes[ino->ino << mnt->shift];
				ino->atime = node->mtime;
				ino->size = (unsigned)node->size;
				if (ino->size == 0xffffffffULL) {
					ino->mode = 0x416d;
					ino->size = 0;
				} else if (ino->size == 0xfffffffeULL) {
					ino->mode = 0x416c;
					ino->size = 0;
				} else if (ino->size == 0xfffffffdULL) {
					ctx.has_parent = 1;
					ctx.index = ino->handle;
					if ((n = dev->stat(dev, &ctx, ino, 0)) != 0)
						return n;
				}
			}
		}
		ino->flags |= 0xb00;
		ino->serial = ino->handle;
		if ((ino->mode & 0xf000) == 0x4000 && ino->nlink == 1)
			ino->nlink = 2;
	}
	return 0;
}

static int pfs_notify(void *a, int b, int c, int d)
{
	notify(a, b, c, d);
	return 0;
}

int pfs_op_bc(struct pfs_mount *mnt, struct iofs_dir *dir)
{
	struct pfs_dirctx ctx;
	struct pfs_dev *dev = mnt->media->dev;

	ctx.has_parent = dir->parent != NULL;
	ctx.index = dir->index;
	if (dev->notify != NULL)
		return dev->notify(dev, &ctx, pfs_notify, dir->x78 < 0 ? dir : NULL);
	return 0;
}

int pfs_devctl(struct pfs_mount *mnt, void *ctp, struct iofs_dir *dir, void *msg, int dcmd, int *data, int n, int *ret)
{
	struct pfs_dirctx ctx;
	int val;
	struct pfs_dev *dev = mnt->media->dev;
	int *p;
	int err;

	ctx.has_parent = dir->parent != NULL;
	ctx.index = dir->index;
	if (dcmd == 0x40a8020d) {
		p = data;
		do { } while (0);
		if ((err = pfs_num_files(dev, &val)) == 0 &&
		    (err = io_devctl_common(ctp, dir, 0, msg, dcmd, data, n, ret)) == 0)
			p[8] = val;
		return err;
	}
	return dev->devctl(dev, &ctx, msg, dcmd, data, n, ret);
}

int pfs_op_b8(struct pfs_mount *mnt, resmgr_context_t *ctp, struct iofs_dir *dir, int ioflag, struct _io_msg *msg)
{
	struct _client_info info;
	struct pfs_dev *dev = mnt->media->dev;
	int err;

	if (msg->mgrid == 19 && msg->subtype == 1000) {
		if ((err = iofunc_client_info(ctp, ioflag, &info)) != 0)
			return err;
		if (info.cred.euid != 0)
			return EPERM;
		return pfs_io_msg(dev, dir->index, ctp->rcvid, msg);
	}
	return 0x80000001;
}
