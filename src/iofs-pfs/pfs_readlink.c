#include <errno.h>
#include "pfs.h"

#define PFS_DEBUG	0

int pfs_readlink(struct pfs_mount *mnt, struct iofs_dir *node, int a, int b)
{
	struct pfs_dirctx ctx;
	struct pfs_dev *dev = mnt->media->dev;

	if (PFS_DEBUG)
		pfs_wait_debugger();
	if (dev->readlink == NULL)
		return ENOSYS;
	ctx.has_parent = node->parent != NULL;
	ctx.index = node->index;
	return dev->readlink(dev, &ctx, a, b);
}
