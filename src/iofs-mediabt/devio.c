#include <errno.h>
#include "mediafs.h"

int iofsmediabt_devio_mount(struct mediafs_dev *dev)
{
	if (dev->mount == 0 || dev->module == 0) {
		fs_log(dev->name, 2, "Missing mount option on driver.");
		return EINVAL;
	}
	dev->module = dev->driver->module->name;
	device_init(dev);
	return 0;
}

int iofsmediabt_devio_umount(struct mediafs_dev *dev)
{
	device_nomedia(dev);
	return 0;
}

static int devio_caps(struct iofs_driver *drv, struct mediafs_mount *mount, int a, int b, int c, int d, int e)
{
	int n = -1;
	struct mediafs_dev *dev = mount->dev;

	if (dev->dflags & 4)
		return 0x80000001;
	return dev->caps(dev, &n, a, b, c, d, e);
}

static int devio_timer(struct mediafs_dev *dev)
{
	return dev->timer(dev);
}

static int devio_info(struct iofs_driver *drv, struct mediafs_mount *mount)
{
	return xmlbuf_add(mount->xml, "catagory", "media");
}

struct mediafs_dev *iofsmediabt_devio_alloc(struct iofs_driver *drv, const char *options)
{
	struct mediafs_dev *dev;

	dev = device_alloc(drv, options);
	if (dev) {
		drv->caps = devio_caps;
		drv->timer = devio_timer;
		drv->info = devio_info;
		dev->dflags |= 4;
		dev->blksize = 0x1000;
		dev->name = dev->driver->module->name;
		dev->module = dev->driver->module->name;
		dev->type = "media";
	}
	return dev;
}

int iofsmediabt_devio_destroy(struct mediafs_dev *dev)
{
	device_destroy(dev);
	return 0;
}
