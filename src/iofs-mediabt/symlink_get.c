#include <errno.h>
#include "mediafs.h"

int iofsmediabt_fs_symlink_get(struct fs_mount *mnt, struct fs_attr *a, char *buf)
{
	struct fs_media *media = mnt->mdev->media;
	unsigned path[32];

	if (a->ino == 3)
		return iofsmediabt_current_symlink_get(mnt, a, buf);
	if (media->symlink_get == 0)
		return ENOSYS;
	path[0] = 0;
	for (; a->parent != 0; a = a->parent) {
		path[++path[0]] = a->id;
		if (path[0] > 31)
			return ENOENT;
	}
	return media->symlink_get(media, path);
}
