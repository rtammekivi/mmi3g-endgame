#include <errno.h>
#include <fnmatch.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <alloca.h>
#include <pthread.h>
#include "ipodfs.h"

__SRCVERSION("readdir.c $Rev$");

struct iofs_node *attr_open(struct ipod_mount *mnt, struct hier_node *dir, unsigned ino);
void *ipod_menu_item(struct iofs_dir *dir, unsigned idx, unsigned *count);
char *ipod_menu_attr(struct ipod_mount *mnt, void *item, const char *name);
char *ipod_menu_name(struct ipod_mount *mnt, void *item);
struct hier_node *hier_getdir(struct ipod_mount *h, int idx, int create);

static int ipod_version_match(struct ipod_mount *mnt, unsigned ver, const char *str)
{
	int						le;
	unsigned				v;
	char					*end;

	le = 0;
	if (*str == '-') {
		le = 1;
		str++;
	}
	v = strtoul(str, &end, 10) << 8;
	if (*end == '.')
		v |= (unsigned char)strtoul(++end, &end, 10);
	if (ver == v || (le && ver <= v) || (*end == '-' && ver >= v))
		return 1;
	return 0;
}

static int ipod_options(struct ipod_mount *mnt, const char *options)
{
	char					*opts, *value;
	struct ipod_dev			*dev;

	if (options != NULL && *options != '\0')
		opts = strcpy(_alloca(strlen(options) + 1), options);
	else
		opts = "";
	dev = mnt->media->dev;
	while (*opts != '\0') {
		static char *ipod_opts[] = {
			"genver",
			"extver",
			"auth",
			"video",
			NULL
		};

		switch (getsubopt(&opts, ipod_opts, &value)) {
		case 0:
			if (!ipod_version_match(mnt, dev->genver, value != NULL ? value : ""))
				return 0;
			break;
		case 1:
			if (!ipod_version_match(mnt, dev->extver, value != NULL ? value : ""))
				return 0;
			break;
		case 2:
			if ((value == NULL || strcmp(value, "noneed") != 0 || (dev->flags & IPOD_GENERALONLY)) && !(dev->flags & IPOD_AUTHOK))
				return 0;
			break;
		case 3:
			if (!(dev->options & 1))
				return 0;
			break;
		default:
			return 0;
		}
	}
	return 1;
}

static int ipod_entry(struct iofs_dir *dir, void *arg, int idx, const char *name, int len)
{
	struct ipod_dirctx		*ctx = arg;
	struct iofs_entry		buf;
	struct ipod_mount		*h;
	struct hier_node		*node;
	int						n;

	h = dir->mnt;
	n = ipod_fmtname(buf.name, sizeof(buf.name), name, (ctx->flags & 2) ? idx : -1);
	if (n == -1)
		return 0;
	if (n >= sizeof(buf.name))
		return 0;
	if ((idx = hier_alloc(h, path_sum(buf.name), idx + ctx->base)) == 0)
		return ENFILE;
	if (ctx->flags & 1) {
		if ((node = hier_getdir(h, idx, 1)) == NULL) {
			hier_free(h, idx);
			return ENFILE;
		}
		dir->node->nlink++;
		node->w4 = (node->w4 & 0x1fffffff) | ((dir->attr & 0xffe00000) << 8);
		node->w8 = (node->w8 & 0xffffff) | ((dir->attr & 0x1fe000) << 11);
		node->nlink = (node->nlink & 0x7ffff) | ((dir->attr & 0x1fff) << 19);
		node->w8 = (node->w8 & 0xff000000) | 0xffffff;
	}
	if (ctx->parent != NULL)
		*ctx->parent = (*ctx->parent & 0xff000000) | (idx & 0xffffff);
	else
		dir->node->w8 = (dir->node->w8 & 0xff000000) | idx;
	ctx->parent = &h->table[idx << h->shift];
	if (ctx->flags & 4)
		mcache_set(h, idx, 16, name, len + 1);
	return 0;
}

static int ipod_entry_add(void *arg, int status, unsigned char *data, int len)
{
	struct ipod_dirent		*ent = arg;

	if (status != -1 || len == 0)
		return EINVAL;
	return ipod_entry(ent->dir, &ent->ctx, ent->idx, (char *)data, len - 1);
}

static int ipod_songs(struct ipod_mount *mnt, struct iofs_dir *dir, unsigned *parent, int limit)
{
	struct ipod_dev			*dev = mnt->media->dev;
	struct ipod_dirent		ent = { dir };
	struct ipod_pkt			pkt;
	int						n, i, err;
	unsigned				e, *p;

	ent.ctx.flags = 6;
	ent.ctx.parent = parent;

	if (!(dev->flags & 0x100))
		return 0;
	if ((n = ipod_play_ntracks(mnt)) <= 0)
		return 0;
	if (dev->flags & 0x200) {
		ent.ctx.flags = 2;
		for (i = 0; i < n; i++) {
			if ((err = ipod_entry(dir, &ent.ctx, i, "song", 4)) != 0)
				return err;
		}
	} else {
		i = 0;
		for (e = dir->node->w8 & 0xffffff; e != 0 && e != 0xffffff; e = *p & 0xffffff) {
			p = &mnt->table[e << mnt->shift];
			if ((*p >> 24) != 0 && (*p >> 24) != 0xff)
				i++;
		}
		for (ent.idx = i; ent.idx < n; ent.idx++) {
			if (--limit == 0) {
				*ent.ctx.parent = (*ent.ctx.parent & 0xff000000) | 0xffffff;
				return EAGAIN;
			}
			UNALIGNED_PUT32(pkt.data, IPOD_BE32(ent.idx));
			if ((err = ipod_command(dev, 0x40020, &pkt, sizeof(pkt), 0x40021, ipod_entry_add, &ent)) != 0)
				return err;
		}
	}
	return 0;
}

int ipodfs_readdir(struct ipod_mount *mnt, struct iofs_dir *dir, unsigned *parent, unsigned pos)
{
	struct ipod_dirctx		ctx = { 0, 0 };
	unsigned				limit, count, n, nstatic;
	void					*e;
	char					*cond;
	int						err;

	ctx.parent = parent;

	if (dir->attr == mnt->menuid + 1)
		return ipod_readdir_menu(mnt, dir, parent, pos);
	if ((limit = mnt->x834) == 0)
		limit = 64;
	if (dir->attr == 4)
		return ipod_songs(mnt, dir, parent, limit);
	count = ipod_menu_count(dir);
	nstatic = dir->nstatic;
	if (pos < nstatic) {
		ctx.flags = 1;
		for (nstatic = dir->nstatic; pos < dir->nstatic; pos++) {
			if ((e = ipod_menu_item(dir, pos, 0)) == NULL)
				return EBADFSYS;
			if ((cond = ipod_menu_attr(mnt, e, "cond")) == NULL || ipod_options(mnt, cond) != 0) {
				if ((err = ipod_entry(dir, &ctx, pos, ipod_menu_name(mnt, e), 0)) != 0)
					return err;
			}
		}
		if (ctx.parent != NULL) {
			if (count != 0)
				*ctx.parent = (*ctx.parent & 0xff000000) | 0xffffff;
			return 0;
		}
	}
	pos = pos - dir->nstatic + dir->first;
	ctx.base = dir->nstatic;
	ctx.flags = 4;
	if (dir->dynamic != NULL)
		ctx.flags = 5;
	if (!(dir->dflags & 1))
		ctx.flags |= 2;
	while (pos < count) {
		if (!(mnt->media->dev->flags & 0x400) && (ctx.flags & 2)) {
			ctx.flags &= ~4;
			if ((err = ipod_entry(dir, &ctx, pos++, "item", 4)) != 0)
				return err;
		} else {
			n = count - pos;
			if (n > limit)
				n = limit;
			if (ipod_menu_list(dir, pos, n, ipod_entry, &ctx) != 0)
				return EBADFSYS;
			pos += n;
			if (pos < count && mnt->x834 != 0) {
				*ctx.parent = (*ctx.parent & 0xff000000) | 0xffffff;
				return EAGAIN;
			}
		}
	}
	return 0;
}

void ipod_mount_notify(struct ipod_mount *mnt)
{
	struct hier_node		*d;
	int						notified;
	unsigned				e, *p, v;
	struct iofs_node		*a;

	notified = 0;
	if ((d = hier_getdir(mnt, 4, 0)) == NULL)
		return;
	mnt->node->owner = pthread_self();
	mnt->node->lockcnt++;
	p = NULL;
	for (e = d->w8 & 0xffffff; e != 0 && e != 0xffffff; e = *p & 0xffffff) {
		p = &mnt->table[e << mnt->shift];
		if ((a = attr_open(mnt, d, e)) != NULL) {
			if (!notified) {
				notified = 1;
				notify(a->parent);
			}
			mcache_set(mnt, e, 0, NULL, 0);
			v = *p;
			*p = (v & 0xffffff) | 0xff000000;
			a->x50 = 0;
			a->waiting |= 0x400000;
			attr_close(mnt, a, 0, 0);
		}
	}
	if (p != NULL)
		*p = (*p & 0xff000000) | 0xffffff;
	else
		d->w8 = (d->w8 & 0xff000000) | 0xffffff;
	mnt->node->lockcnt--;
}

void ipod_control_notify(struct ipod_mount *mnt)
{
	struct iofs_node		*a;

	if ((a = attr_open(mnt, hier_getdir(mnt, mnt->menuid + 1, 1), 2)) != NULL) {
		if (a->waiting < 0)
			notify(a);
		attr_close(mnt, a, 0, 0);
	}
}

int ipod_control_stat(struct ipod_mount *mnt, struct iofs_entry *ent, void *arg, const char *name)
{
	ent->mtime = ent->atime = ent->ctime = mnt->ctime;
	ent->nlink = 1;
	ent->size = 0;
	switch (ent->ino) {
	case 2:
		ent->mode = 0x51b6;
		ent->blksize = 0x4000;
		memcpy(ent->name, "control", 8);
		break;
	case 3:
		ent->mode = 0xa1ff;
		ent->size = ipod_play_path(mnt, NULL, 0);
		memcpy(ent->name, "current", 8);
		break;
	case 4:
		ent->mode = 0x416d;
		ent->nlink = 2;
		memcpy(ent->name, "playback", 9);
		break;
	default:
		return ENOENT;
	}
	ent->flags = (ent->flags & 0xfcffffff) | 0x2b00;
	if (name != NULL && strcmp(ent->name, name) != 0)
		return ENOENT;
	return 0;
}

int ipod_readdir_menu(struct ipod_mount *mnt, struct iofs_dir *dir, unsigned *parent, unsigned pos)
{
	struct iofs_entry		ent;
	unsigned				ino;
	struct hier_node		*node;

	for (ino = 2; ino <= 4; ino++) {
		ent.ino = ino;
		if (ipod_stat_entry(mnt, &ent, 0x2000, NULL) != 0)
			continue;
		if (parent != NULL)
			*parent = (*parent & 0xff000000) | (ino & 0xffffff);
		else
			dir->node->w8 = (dir->node->w8 & 0xff000000) | ino;
		parent = &mnt->table[ino << mnt->shift];
		*parent = (path_sum(ent.name) << 24) & 0xff000000;
		if ((ent.mode & 0xf000) == 0x4000) {
			node = hier_getdir(mnt, ino, 1);
			dir->node->nlink++;
			node->w4 = (node->w4 & 0x1fffffff) | ((dir->attr & 0xffe00000) << 8);
			node->w8 = (node->w8 & 0xffffff) | ((dir->attr & 0x1fe000) << 11);
			node->nlink = (node->nlink & 0x7ffff) | ((dir->attr & 0x1fff) << 19);
			node->w8 = (node->w8 & 0xff000000) | 0xffffff;
		}
	}
	return 0;
}

int ipod_control_open(struct ipod_mount *mnt, struct iofs_node *a, struct iofs_entry *ent)
{
	unsigned				ino;

	ino = a->ino;
	if (ino - 2 <= 2) {
		a->waiting |= 0x50000;
		if (ino == 2)
			a->waiting |= 0x200000;
		else
			a->waiting |= 0x100000;
		return 0;
	}
	if (a->parent != NULL && a->parent->ino == 4) {
		a->waiting |= 0x150000;
		return 0;
	}
	return ENOSYS;
}

int ipodfs_readlink(struct ipod_mount *mnt, struct iofs_node *a, char *buf)
{
	if (a->ino != 3)
		return ENOTSUP;
	a->size = ipod_play_path(mnt, buf, mnt->frsize);
	return 0;
}

unsigned ipod_dev_timer(struct ipod_dev *dev)
{
	int						err;

	if (dev->flags & IPOD_AUTHPEND) {
		if (acp_signature(dev) != 16)
			dev->flags &= ~IPOD_AUTHPEND;
	}
	if (dev->dflags & 2) {
		device_verify(dev);
		return dev->mnt != NULL ? dev->mnt->retries : 2000;
	}
	dev->mnt = NULL;
	dev->lingoes = 0;
	if ((err = ipod_connect(dev)) == 0) {
		device_init(dev);
		return 2000;
	}
	dev->lingoes = 0;
	if (err == ETIMEDOUT && (dev->flags & 4)) {
		device_nomedia(dev);
		return 300;
	}
	switch (dev->trans->status(dev)) {
	default:
		return 300;
	case EBADF:
		device_destroy(dev);
	case ENOSYS:
		break;
	}
	return 0;
}
