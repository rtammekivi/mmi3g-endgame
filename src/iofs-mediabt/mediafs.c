#include <errno.h>
#include <string.h>
#include "mediafs.h"

void iofsmediabt_control_notify(struct fs_mount *mnt)
{
	struct fs_attr *a;

	if ((a = attr_open(mnt, hier_getdir(mnt, mnt->menuid + 1, 1), 2)) != 0) {
		if (a->waiting < 0)
			notify(a);
		attr_close(mnt, a, 0, 0);
	}
}

int iofsmediabt_media_node_get(struct fs_mount *mnt, struct fs_entry *ent, void *arg, const char *name)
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
		ent->size = iofsmediabt_playback_current(mnt, 0, 0);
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
	if (name != 0 && strcmp(ent->name, name) != 0)
		return ENOENT;
	return 0;
}

int iofsmediabt_media_hier_build(struct fs_mount *mnt, struct fs_dir *dir, unsigned *parent)
{
	struct fs_entry ent;
	unsigned ino;
	struct hier_node *node;

	for (ino = 2; ino <= 4; ino++) {
		ent.ino = ino;
		if (iofsmediabt_fs_node_get(mnt, &ent, 0x2000, 0) == 0) {
			if (parent != 0)
				*parent = (*parent & 0xff000000) | (ino & 0xffffff);
			else
				dir->node->w8 = (dir->node->w8 & 0xff000000) | ino;
			parent = &mnt->table[ino << mnt->shift];
			*parent = path_sum(ent.name) << 24;
			if ((ent.mode & 0xf000) == 0x4000) {
				node = hier_getdir(mnt, ino, 1);
				dir->node->nlink++;
				node->w4 = (node->w4 & 0x1fffffff) | ((dir->attr & 0xe00000) << 8);
				node->w8 = (node->w8 & 0xffffff) | ((dir->attr << 3 >> 16 & 0xff) << 24);
				node->nlink = (node->nlink & 0x7ffff) | (dir->attr << 19);
				node->w8 = (node->w8 & 0xff000000) | 0xffffff;
			}
		}
	}
	return 0;
}

int iofsmediabt_media_attr_open(struct fs_mount *mnt, struct fs_attr *a)
{
	unsigned ino;

	ino = a->ino;
	if (ino - 2 <= 2) {
		a->waiting |= 0x50000;
		if (ino == 2)
			a->waiting |= 0x200000;
		else
			a->waiting |= 0x100000;
		return 0;
	}
	if (a->parent != 0 && a->parent->ino == 4) {
		a->waiting |= 0x150000;
		return 0;
	}
	return ENOSYS;
}

int iofsmediabt_current_symlink_get(struct fs_mount *mnt, struct fs_attr *a, char *buf)
{
	if (a->ino != 3)
		return ENOTSUP;
	a->size = iofsmediabt_playback_current(mnt, buf, mnt->frsize);
	return 0;
}

static const struct iofs_size d_000188f8[1];
static struct iofs_driver d_00018b2c;
extern struct iofs_fsys iofsmediabt_fs_fsys;

const struct iofs_module iofs_module = {
	"iofsmediabt",
	0x100,
	d_000188f8,
	{ 0 },
	&d_00018b2c,
	&iofsmediabt_fs_fsys
};
