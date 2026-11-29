#include <errno.h>
#include <string.h>
#include <sys/stat.h>
#include "mediafs.h"

int iofsmediabt_media_node_get(struct fs_mount *mnt, struct fs_entry *ent, unsigned flags, const char *name);

int iofsmediabt_fs_cpyfname(char *buf, int size, struct fs_dirent *ent)
{
	char *dst = buf;
	const char *name = ent->name;

	if (*name == '.' && size > 3) {
		char *q = buf;
		*q++ = '%';
		*q++ = '2';
		*q = 'E';
		dst += 3;
		size -= 3;
		name++;
	}
	if (copyuri(dst, size, name, "/") >= size)
		return -1;
	return path_sum(buf);
}

int iofsmediabt_fs_node_get(struct fs_mount *mnt, struct fs_entry *ent, unsigned flags, const char *name)
{
	unsigned path[32];
	struct fs_dirent de;
	struct fs_media *media = mnt->mdev->media;
	struct fs_attr *d;
	int err;

	if (ent->ino - 2 <= 2)
		return iofsmediabt_media_node_get(mnt, ent, flags, name);
	if (ent->ino == 5) {
		memcpy(ent->name, "audio", 6);
		ent->flags |= 0x2000;
		ent->mode = 0x8124;
		ent->nlink = 1;
		return 0;
	}
	ent->flags &= ~0x1000000;
	if (name != 0)
		flags |= 0x2000;
	ent->mode = 0x8124;
	if ((flags & 0x200) && ent->ino != 0 && hier_getdir(mnt, ent->ino, 0) != 0) {
		ent->mode = 0x416d;
		flags &= ~0x200;
	}
	path[1] = 0;
	if ((d = ent->dir) != 0) {
		for (; d->parent != 0 && path[1] < 31; d = d->parent) {
			path[++path[1] + 1] = d->id;
			if (path[1] > 30)
				return ENOENT;
		}
	} else {
		ent->name[0] = '\0';
		flags &= ~0x2000;
	}
	if (flags & 0x2000) {
		de.id = ent->index;
		if (media->readdir(media, &path[1], &de, 1, 0) == 0)
			return ENOENT;
		ent->mode = de.mode;
		if (iofsmediabt_fs_cpyfname(ent->name, mnt->namemax, &de) < 0)
			return ENOENT;
		flags &= ~0x2200;
	}
	if (name != 0 && strcmp(ent->name, name) != 0)
		return ENOENT;
	if (flags & 0xb00) {
		ent->size = 0;
		ent->x28 = 0;
		ent->x2c = 0;
		ent->nlink = 1;
		ent->mtime = ent->atime = ent->ctime = mnt->ctime;
		if (flags & 0x300) {
			path[0] = path[1];
			if (ent->dir != 0) {
				path[0] = path[1] + 1;
				path[1] = ent->index;
			}
			if ((err = media->stat(media, path, ent, 0)) != 0)
				return err;
		}
		ent->serial = ent->ino;
		ent->x1c = 0;
		if (S_ISDIR(ent->mode) && ent->nlink == 1)
			ent->nlink = 2;
	}
	return 0;
}
