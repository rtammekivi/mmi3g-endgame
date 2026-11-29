#include <alloca.h>
#include <errno.h>
#include <string.h>
#include <sys/stat.h>
#include "mediafs.h"

struct fs_buf {
	char					_pad0[0x1c];
	unsigned				blkno;
	unsigned				nblk;
	char					_pad1[0x2a - 0x24];
	short					flags;
	void					*data;
};

int hier_alloc(struct fs_mount *mnt, int sum, unsigned id);
void hier_free(struct fs_mount *mnt, int idx);
void mcache_fsinode_set(struct fs_mount *mnt, int idx, struct fs_entry *ino);
int iofsmediabt_fs_cpyfname(char *buf, int size, struct fs_dirent *ent);
int iofsmediabt_media_hier_build(struct fs_mount *mnt, struct fs_dir *dir, struct hier_node *prev);
int iofsmediabt_media_attr_open(struct fs_mount *mnt, struct fs_attr *a);
int iofsmediabt_fs_override_io(struct fs_attr *a, unsigned flags, struct fs_buf **bufs, int unused, int n);

int mediafs_playback_hier_build(struct fs_mount *mnt, struct fs_dir *dir, struct hier_node *prev, int last)
{
	unsigned path[32];
	struct fs_dirent ent[16];
	struct fs_media *media = mnt->mdev->media;
	struct fs_entry *ino;
	struct fs_dirent *e;
	int n, sum, idx, err;

	ino = alloca(mnt->inodesize);
	e = ent;
	if (prev != 0)
		e->id = prev->w4;
	else
		e->id = -1;
	e->mode = last;
	if ((n = media->readnowplaying(media, path, e, sizeof(ent) / sizeof(ent[0]), prev ? 1 : 3)) < 0) {
		if ((err = errno) == EAGAIN)
			prev->w0 = (prev->w0 & 0xff000000) | 0xffffff;
		return err;
	}
	if (n > sizeof(ent) / sizeof(ent[0])) {
		fs_log(media->driver->module->name, 2, "Too many files returned %d", n);
		return 302;
	}
	if (n == 0)
		return 0;
	for (; n-- != 0; e++) {
		if ((sum = iofsmediabt_fs_cpyfname(ino->name, mnt->namemax, e)) == -1) {
			fs_log(media->driver->module->name, 2, "Filename to long '%s', ignoring", ino->name);
			continue;
		}
		if ((idx = hier_alloc(mnt, sum, e->id)) == 0)
			return ENFILE;
		if (S_ISDIR(e->mode)) {
			struct hier_node *h = hier_getdir(mnt, idx, 1);

			if (h == 0) {
				hier_free(mnt, idx);
				return ENFILE;
			}
			dir->node->nlink++;
			h->w4 = (h->w4 & 0x1fffffff) | ((dir->attr & 0xe00000) << 8);
			h->w8 = (h->w8 & 0xffffff) | ((dir->attr << 3 >> 16 & 0xff) << 24);
			h->nlink = (h->nlink & 0x7ffff) | (dir->attr << 19);
			h->w8 = (h->w8 & 0xff000000) | 0xffffff;
		} else if (!S_ISREG(e->mode))
			media->dstatus |= 1;
		if (prev != 0)
			prev->w0 = (prev->w0 & 0xff000000) | (idx & 0xffffff);
		else
			dir->node->w8 = (dir->node->w8 & 0xff000000) | idx;
		prev = (struct hier_node *)&mnt->table[idx << mnt->shift];
		ino->namelen = strlen(ino->name);
		ino->flags = 0x2002000;
		mcache_fsinode_set(mnt, idx, ino);
	}
	prev->w0 = (prev->w0 & 0xff000000) | 0xffffff;
	return 0;
}

int count_reported_playback_tracks(struct fs_mount *mnt, struct fs_dir *dir)
{
	int n = 0;
	unsigned idx = dir->node->w8 & 0xffffff;
	unsigned *p;

	while (idx != 0 && idx != 0xffffff) {
		p = &mnt->table[idx << mnt->shift];
		if (*p >> 24 != 0) {
			if (*p >> 24 != 0xff)
				n++;
		}
		idx = *p & 0xffffff;
	}
	return n;
}

int iofsmediabt_fs_hier_build(struct fs_mount *mnt, struct fs_dir *dir, struct hier_node *prev, int last)
{
	unsigned path[32];
	struct fs_dirent ent[16];
	struct fs_media *media = mnt->mdev->media;
	struct fs_entry *ino;
	struct fs_attr *d;
	struct fs_dirent *e;
	unsigned i;
	int n, sum, idx, err;

	ino = alloca(mnt->inodesize);
	if (dir->attr == mnt->menuid + 1) {
		if ((err = iofsmediabt_media_hier_build(mnt, dir, prev)) != 0)
			return err;
		i = prev != 0 ? prev->w0 & 0xffffff : dir->node->w8 & 0xffffff;
		while (i != 0) {
			prev = (struct hier_node *)&mnt->table[i << mnt->shift];
			i = prev->w0 & 0xffffff;
		}
		if (prev != 0)
			prev->w0 = (prev->w0 & 0xff000000) | 5;
		else
			dir->node->w8 = (dir->node->w8 & 0xff000000) | 5;
		prev = (struct hier_node *)&mnt->table[5 << mnt->shift];
		prev->w0 = path_sum("audio") << 24;
		return err;
	}
	if (dir->attr == 4)
		return mediafs_playback_hier_build(mnt, dir, prev, count_reported_playback_tracks(mnt, dir));
	path[0] = 0;
	for (d = (struct fs_attr *)dir; d->parent != 0; d = d->parent) {
		path[++path[0]] = d->id;
		if (path[0] > 31)
			return ENOENT;
	}
	e = ent;
	if (prev != 0)
		e->id = prev->w4;
	else
		e->id = -1;
	e->mode = last;
	if ((n = media->readdir(media, path, e, sizeof(ent) / sizeof(ent[0]), prev ? 1 : 3)) < 0) {
		if ((err = errno) == EAGAIN)
			prev->w0 = (prev->w0 & 0xff000000) | 0xffffff;
		return err;
	}
	if (n > sizeof(ent) / sizeof(ent[0])) {
		fs_log(media->driver->module->name, 2, "Too many files returned %d", n);
		return 302;
	}
	if (n == 0)
		return 0;
	for (; n-- != 0; e++) {
		if ((sum = iofsmediabt_fs_cpyfname(ino->name, mnt->namemax, e)) == -1) {
			fs_log(media->driver->module->name, 2, "Filename to long '%s', ignoring", ino->name);
			continue;
		}
		if ((idx = hier_alloc(mnt, sum, e->id)) == 0)
			return ENFILE;
		if (S_ISDIR(e->mode)) {
			struct hier_node *h = hier_getdir(mnt, idx, 1);

			if (h == 0) {
				hier_free(mnt, idx);
				return ENFILE;
			}
			dir->node->nlink++;
			h->w4 = (h->w4 & 0x1fffffff) | ((dir->attr & 0xe00000) << 8);
			h->w8 = (h->w8 & 0xffffff) | ((dir->attr << 3 >> 16 & 0xff) << 24);
			h->nlink = (h->nlink & 0x7ffff) | (dir->attr << 19);
			h->w8 = (h->w8 & 0xff000000) | 0xffffff;
		} else if (!S_ISREG(e->mode))
			media->dstatus |= 1;
		if (prev != 0)
			prev->w0 = (prev->w0 & 0xff000000) | (idx & 0xffffff);
		else
			dir->node->w8 = (dir->node->w8 & 0xff000000) | idx;
		prev = (struct hier_node *)&mnt->table[idx << mnt->shift];
		ino->namelen = strlen(ino->name);
		ino->flags = 0x2002000;
		mcache_fsinode_set(mnt, idx, ino);
	}
	prev->w0 = (prev->w0 & 0xff000000) | 0xffffff;
	return 0;
}

int iofsmediabt_fs_mapping_mapfile(void *ocb, struct fs_attr *a, unsigned pos, unsigned *out)
{
	out[0] = 0;
	out[2] = 0;
	out[1] = (a->size + 511) >> 9;
	if (pos >= out[1])
		out[1] = 0;
	return 0;
}

int iofsmediabt_fs_override_io(struct fs_attr *a, unsigned flags, struct fs_buf **bufs, int unused, int n)
{
	unsigned path[32];
	struct fs_media *media = a->mnt->mdev->media;
	struct fs_attr *d;
	struct fs_buf *b;
	unsigned i;
	int len;
	long long off;

	path[0] = 0;
	for (d = a; d->parent != 0; d = d->parent) {
		path[++path[0]] = d->id;
		if (path[0] > 31)
			return ENOENT;
	}
	for (i = 0; i < n; i++) {
		b = bufs[i];
		if ((flags & 1) && (b->flags & 0x8000)) {
			len = b->nblk << 9;
			off = (long long)b->blkno << 9;
			if (a->size - off < len)
				len = a->size - off;
			if (media->read(media, path, b->data, len, off) != len)
				return EIO;
		}
	}
	return 0;
}

void iofsmediabt_fs_attr_open(struct fs_mount *mnt, struct fs_attr *a)
{
	if (iofsmediabt_media_attr_open(mnt, a) != 0)
		a->strategy = iofsmediabt_fs_override_io;
}

void iofsmediabt_fs_attr_close(struct fs_mount *mnt, struct fs_attr *a)
{
	unsigned path[32];
	struct fs_media *media = mnt->mdev->media;
	struct fs_attr *d;

	if (media->close != 0) {
		path[0] = 0;
		for (d = a; d->parent != 0; d = d->parent) {
			path[++path[0]] = d->id;
			if (path[0] > 31)
				return;
		}
		media->close(media, path);
	}
}
