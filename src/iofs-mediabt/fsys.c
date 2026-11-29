#include <alloca.h>
#include <errno.h>
#include <string.h>
#include "mediafs.h"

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
	int						(*mount)(struct fs_mount *mnt, void *arg, char *options);
};

int iofsmediabt_fs_hier_build();
int iofsmediabt_fs_mapping_mapfile();
int iofsmediabt_fs_symlink_get();
void iofsmediabt_fs_attr_open();
void iofsmediabt_fs_attr_close();
int iofsmediabt_fs_notify(struct fs_mount *mnt, struct fs_attr *a);
int iofsmediabt_fs_devctl(struct fs_mount *mnt, void *ctp, struct fs_attr *dir, void *msg, int dcmd, void *data,
	int n, int *ret);
void iofsmediabt_control_notify(struct fs_mount *mnt);
int hier_nfiles(struct fs_mount *mnt, struct fs_attr *dir, int flags);
int media_event_init(void **q, void *buf, int len);
int suboptif(struct subopt_ctx *ctx, char **value);
int suboptfs(struct fs_mount *mnt, struct subopt_ctx *ctx, char **value);

static int fs_notify_cb(struct fs_attr *a)
{
	notify(a);
	return 0;
}

int iofsmediabt_fs_notify(struct fs_mount *mnt, struct fs_attr *a)
{
	unsigned path[32];
	struct fs_media *media = mnt->mdev->media;
	struct fs_attr *d;

	path[0] = 0;
	for (d = a; d->parent != 0; d = d->parent) {
		path[++path[0]] = d->id;
		if (path[0] > 31)
			return ENOENT;
	}
	if (media->notify != 0)
		return media->notify(media, path, fs_notify_cb, a->waiting < 0 ? a : 0);
	return 0;
}

int iofsmediabt_fs_devctl(struct fs_mount *mnt, void *ctp, struct fs_attr *dir, void *msg, int dcmd, void *data,
	int n, int *ret)
{
	unsigned path[32];
	struct fs_media *media = mnt->mdev->media;
	struct fs_attr *d;
	int nfiles;

	path[0] = 0;
	for (d = dir; d->parent != 0; d = d->parent) {
		path[++path[0]] = d->id;
		if (path[0] > 31)
			return ENOENT;
	}
	if (dcmd == 0x216) {
		if (media->nfiles != 0) {
			if ((nfiles = hier_nfiles(mnt, dir, 0)) == -1)
				return errno;
			if (nfiles < 0) {
				nfiles = media->nfiles(media, path);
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
	return media->devctl(media, path, msg, dcmd, data, n, ret);
}

static void fs_unmount(struct fs_mount *mnt)
{
	struct fs_media *media = mnt->mdev->media;

	iofsmediabt_control_notify(mnt);
	media->mount = 0;
	if (media->unmount != 0)
		media->unmount(media);
}

static int fs_options(struct fs_mount *mnt, char *options, int arg)
{
	static char *const opts[] = {
		"use",
		0
	};
	struct subopt_ctx ctx = { { mnt->name }, arg };
	char *value;
	int err;

	while (options != 0 && *options != '\0') {
		if (ctx.log.any) {
			if ((err = suboptif(&ctx, &options)) != 0)
				return err;
			continue;
		}
		switch (getsubopt(&options, opts, &value)) {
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

static int fs_mount(struct fs_mount *mnt, void *arg, char *options)
{
	struct fs_media *media = mnt->mdev->media;
	char *opts;
	int err;

	if (options != 0 && *options != '\0')
		opts = strcpy(_alloca(strlen(options) + 1), options);
	else
		opts = "";
	if ((err = fs_options(mnt, opts, 0)) != 0)
		return err;
	media->mount = mnt;
	mnt->iosize = 0x200;
	mnt->blkshift = 9;
	mnt->namemax = 0x400;
	mnt->frsize = 0x200;
	mnt->node_get = iofsmediabt_fs_node_get;
	mnt->mapfile = iofsmediabt_fs_mapping_mapfile;
	mnt->hier_build = iofsmediabt_fs_hier_build;
	mnt->symlink_get = iofsmediabt_fs_symlink_get;
	mnt->attr_open = iofsmediabt_fs_attr_open;
	mnt->attr_close = iofsmediabt_fs_attr_close;
	mnt->notify = iofsmediabt_fs_notify;
	mnt->devctl = iofsmediabt_fs_devctl;
	mnt->unmount = fs_unmount;
	if ((err = media_event_init(&mnt->events, mnt->evbuf, sizeof(mnt->evbuf))) != 0)
		return err;
	mnt->mflags |= 4;
	if (media->info != 0 && (err = media->info(media, mnt->xml)) != 0)
		return err;
	return 0;
}

struct iofs_fsys iofsmediabt_fs_fsys = {
	"fsys",
	{ 0, 0, 0, 0 },
	0x1820,
	0x100,
	0x448,
	{ 0, 0 },
	1,
	fs_mount
};
