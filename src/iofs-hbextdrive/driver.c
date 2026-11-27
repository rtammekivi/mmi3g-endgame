#include <errno.h>
#include "hbext.h"

__SRCVERSION("driver.c $Rev$");

int hbext_media_init(struct hbext_dev *dev)
{
	if (dev->mount == NULL || dev->module == NULL) {
		fs_log(dev->name, 2, "Missing mount option on driver.");
		return EINVAL;
	}
	dev->module = dev->driver->module->name;
	device_init(dev);
	return 0;
}

int hbext_media_nomedia(struct hbext_dev *dev)
{
	device_nomedia(dev);
	return 0;
}

static int hbext_media_caps(void *arg, struct hbext_mount *mnt, int a3, int a4, int a5, int a6, int a7)
{
	int						status = -1;
	struct hbext_dev		*dev = mnt->dev;

	if (dev->dflags & 4)
		return 0x80000001;
	return dev->op58(dev, &status, a3, a4, a5, a6, a7);
}

static int hbext_media_timer(struct hbext_dev *dev)
{
	return dev->op64(dev);
}

static void hbext_media_info(struct hbext_dev *dev, struct hbext_info *info)
{
	xmlbuf_add(info->xml, "catagory", dev->type ? dev->type : "");
}

struct hbext_dev *hbext_media_alloc(struct iofs_driver *driver)
{
	struct hbext_dev		*dev;

	if ((dev = device_alloc(driver)) != NULL) {
		driver->caps = hbext_media_caps;
		driver->timer = hbext_media_timer;
		driver->info = hbext_media_info;
		dev->dflags |= 4;
		dev->blksize = 0x1000;
		dev->name = dev->driver->module->name;
		dev->module = dev->driver->module->name;
		dev->type = "media";
	}
	return dev;
}

int hbext_media_destroy(struct hbext_dev *dev)
{
	device_destroy(dev);
	return 0;
}
