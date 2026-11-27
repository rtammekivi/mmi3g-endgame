#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <alloca.h>
#include <unistd.h>
#include <fcntl.h>
#include <devctl.h>
#include <sys/slog.h>
#include "hbext.h"

__SRCVERSION("device.c $Rev$");

extern int verbose;

int hbext_dev_check(struct hbext_dev *dev);
int hbext_slot_count(struct hbext_dev *dev, int *count);
int hbext_dev_state(struct hbext_mnt *mnt, struct hbext_devstate *ds);
void hbext_dev_close(struct hbext_dev *dev);
struct hbext_dev *hbext_media_alloc();
int hbext_media_destroy(struct hbext_dev *dev);
int hbext_media_init(struct hbext_dev *dev);
int hbext_media_nomedia(struct hbext_dev *dev);

int hbextdrive_device_devctl(struct hbext_dev *dev, int which, int dcmd, void *data, int size)
{
	int						ret;
	int						info;

	if ((ret = hbext_dev_check(dev)) == 0) {
		info = 0;
		ret = devctl(which == 0 ? dev->fd : dev->fd2, dcmd, data, size, &info);
		if ((dcmd & 0x40000000) && ret == 0)
			ret = info;
		else if (ret != 0 && verbose > 0)
			slogf(0x32000003, 5, "%s(%d) - devctl() failed with return value of %d", __FUNCTION__, 50, ret);
	}
	return ret;
}

struct hbext_state *hbext_state_create(void *drv, char *options)
{
	struct hbext_state		*st;
	struct hbext_dev		*changer, *dev;
	char					*opts;
	int						i;

	if ((st = malloc(sizeof(*st))) == NULL)
		return NULL;
	memset(st, 0, sizeof(*st));
	if (drv != NULL) {
		if (options != NULL && *options != '\0')
			opts = strcpy(_alloca(strlen(options) + 1), options);
		else
			opts = "";
		changer = hbext_media_alloc(drv, opts);
		st->changer = changer;
		st->curslot = -1;
		st->lastslot = -1;
		if (changer != NULL) {
			changer->type = "changer";
			changer->isslot = 0;
			strncpy(changer->devpath, "/dev/extmediaplayer/player1", 128);
			strncpy(changer->sigpath, "/dev/extmediaplayer/player1signal", 128);
			changer->fd = -1;
			changer->fd2 = -1;
			strncpy(changer->mountpath, "/fs/mostdrive0/changer", 128);
			changer->dflags &= ~4;
			changer->module = "media";
			changer->proto = "mocca";
			changer->unit = changer->driver->ctl->cfg->flags & 0x3ff;
			changer->x20 = changer->x24;
			changer->mount = changer->mountpath;
			for (i = 0; i <= 5; i++) {
				if (options != NULL && *options != '\0')
					opts = strcpy(_alloca(strlen(options) + 1), options);
				else
					opts = "";
				dev = hbext_media_alloc(drv, opts);
				st->slot[i] = dev;
				if (dev != NULL) {
					dev->isslot = 1;
					strncpy(dev->devpath, "/dev/extmediaplayer/player1", 128);
					strncpy(dev->sigpath, "/dev/extmediaplayer/player1signal", 128);
					dev->slot = i;
					snprintf(dev->mountpath, 128, "%s/slot%d", "/fs/mostdrive0/changer", i);
					dev->dflags &= ~4;
					dev->module = "media";
					dev->proto = "mocca";
					dev->unit = dev->driver->ctl->cfg->flags & 0x3ff;
					dev->x20 = dev->x24;
					dev->mount = dev->mountpath;
				}
			}
		}
	}
	return st;
}

void hbext_dev_destroy(struct hbext_dev *dev)
{
	if (dev != NULL) {
		hbext_dev_close(dev);
		hbext_media_destroy(dev);
	}
}

int hbextdrive_device_open(struct hbext_dev *dev)
{
	int						ret = EINVAL;

	hbext_dev_close(dev);
	if (dev != NULL) {
		dev->fd = open(dev->devpath, O_RDWR);
		ret = dev->fd == -1 ? errno : 0;
		if (ret == 0) {
			dev->fd2 = open(dev->sigpath, O_RDONLY);
			ret = dev->fd2 == -1 ? errno : 0;
			if (ret != 0)
				hbext_dev_close(dev);
		}
	}
	return ret;
}

void hbext_dev_close(struct hbext_dev *dev)
{
	if (dev != NULL) {
		if (dev->fd2 != -1) {
			close(dev->fd2);
			dev->fd2 = -1;
		}
		if (dev->fd != -1) {
			close(dev->fd);
			dev->fd = -1;
		}
	}
}

int hbext_dev_mount(struct hbext_dev *dev)
{
	char					buf[128];
	int						ret = EINVAL;

	if (dev != NULL && (ret = hbext_media_init(dev)) == 0) {
		device_string(dev, buf, sizeof(buf));
		snprintf(dev->blkpath, sizeof(dev->blkpath), "/dev/blk/%s", buf);
		dev->mounted = 1;
	}
	return ret;
}

int hbext_dev_unmount(struct hbext_dev *dev)
{
	int						ret = EINVAL;

	if (dev != NULL) {
		ret = hbext_media_nomedia(dev);
		dev->mounted = 0;
	}
	return ret;
}

int hbext_dev_mounted(struct hbext_dev *dev)
{
	return dev != NULL ? dev->mounted : 0;
}

int hbext_dev_check(struct hbext_dev *dev)
{
	int						ret = EINVAL;

	if (dev != NULL) {
		if (dev->fd == -1 || dev->fd2 == -1)
			ret = EIO;
		else
			ret = 0;
	}
	return ret;
}

int hbext_slot_count(struct hbext_dev *dev, int *count)
{
	int						ret = EINVAL;

	if (count != NULL)
		ret = hbextdrive_device_devctl(dev, 0, 0x40040511, count, 4);
	return ret;
}

int hbext_dev_state(struct hbext_mnt *mnt, struct hbext_devstate *ds)
{
	int						ret = EINVAL;

	if (ds != NULL)
		ret = hbextdrive_device_devctl((struct hbext_dev *)mnt, 0, 0x4084050d, ds, sizeof(*ds));
	return ret;
}

int hbext_play(struct hbext_mnt *mnt)
{
	return hbextdrive_device_devctl((struct hbext_dev *)mnt, 0, 0x500, NULL, 0);
}

int hbext_play_at(struct hbext_mnt *mnt, struct hbext_trackpos *pos)
{
	int						ret = EINVAL;

	if (pos != NULL)
		ret = hbextdrive_device_devctl((struct hbext_dev *)mnt, 0, 0x80080508, pos, 8);
	return ret;
}

int hbext_pause(struct hbext_mnt *mnt)
{
	return hbextdrive_device_devctl((struct hbext_dev *)mnt, 0, 0x501, NULL, 0);
}

int hbext_resume(struct hbext_mnt *mnt)
{
	return hbextdrive_device_devctl((struct hbext_dev *)mnt, 0, 0x502, NULL, 0);
}

int hbext_stop(struct hbext_mnt *mnt)
{
	return hbextdrive_device_devctl((struct hbext_dev *)mnt, 0, 0x503, NULL, 0);
}

int hbext_next_track(struct hbext_mnt *mnt)
{
	return hbextdrive_device_devctl((struct hbext_dev *)mnt, 0, 0x504, NULL, 0);
}

int hbext_prev_track(struct hbext_mnt *mnt)
{
	return hbextdrive_device_devctl((struct hbext_dev *)mnt, 0, 0x505, NULL, 0);
}

int hbext_fastfwd(struct hbext_mnt *mnt, int speed)
{
	return hbextdrive_device_devctl((struct hbext_dev *)mnt, 0, 0x506, NULL, 0);
}

int hbext_fastrwd(struct hbext_mnt *mnt, int speed)
{
	return hbextdrive_device_devctl((struct hbext_dev *)mnt, 0, 0x507, NULL, 0);
}

int hbext_slot_ready(struct hbext_dev *dev, int slot)
{
	struct hbext_devstate	ds;
	int						count;
	int						ret = ENOENT;

	count = 0;
	memset(&ds, 0, sizeof(ds));
	if (hbext_slot_count(dev, &count) == 0 && hbext_dev_state((struct hbext_mnt *)dev, &ds) == 0 &&
	    slot >= 0 && count > slot && slot <= 9 && ds.slotstate[slot] == 1)
		ret = 0;
	return ret;
}

int hbext_select_slot(struct hbext_mnt *mnt, unsigned slot)
{
	return hbextdrive_device_devctl((struct hbext_dev *)mnt, 0, 0x8004050a, &slot, 4);
}

int hbext_active_slot(struct hbext_dev *dev, unsigned *slot)
{
	int						ret = EINVAL;

	if (slot != NULL) {
		ret = hbextdrive_device_devctl(dev, 0, 0x40040512, slot, 4);
		if (*slot > 5)
			ret = -1;
	}
	return ret;
}

int hbext_folder_info(struct hbext_dev *dev, struct hbext_folder *f)
{
	int						ret = EINVAL;

	if (dev != NULL && f != NULL) {
		ret = hbextdrive_device_devctl(dev, 0, 0xc2680514, f, sizeof(*f));
		if (ret == 0 && f->id == 0xffff)
			ret = ENOENT;
	}
	return ret;
}

int hbext_folder_name(struct hbext_dev *dev, struct hbext_folder *f)
{
	int						ret = EINVAL;

	if (dev != NULL && f != NULL) {
		ret = hbextdrive_device_devctl(dev, 0, 0xc2680528, f, sizeof(*f));
		if (ret == 0 && f->id == 0xffff)
			ret = ENOENT;
	}
	return ret;
}

int hbext_get_position(struct hbext_dev *dev, void *pos)
{
	int						ret = EINVAL;

	if (pos != NULL)
		ret = hbextdrive_device_devctl(dev, 0, 0xc0080515, pos, 8);
	return ret;
}

const char *hbext_device_path(struct hbext_dev *dev)
{
	const char				*s = "";

	if (dev != NULL)
		s = dev->devpath;
	return s;
}

void hbext_set_mount(struct hbext_dev *dev, const char *path)
{
	if (dev != NULL && path != NULL)
		strncpy(dev->mountpath, path, 127);
}

const char *hbext_mount_path(struct hbext_dev *dev)
{
	const char				*s = "";

	if (dev != NULL)
		s = dev->mountpath;
	return s;
}

const char *hbext_signal_path(struct hbext_dev *dev)
{
	const char				*s = "";

	if (dev != NULL)
		s = dev->sigpath;
	return s;
}

void hbext_set_device(struct hbext_dev *dev, const char *name)
{
	if (dev != NULL && name != NULL) {
		strncpy(dev->devpath, name, 127);
		sprintf(dev->sigpath, "%ssignal", name);
	}
}

int hbext_get_random(struct hbext_mnt *mnt, unsigned char *mode)
{
	int						ret = EINVAL;
	unsigned				v = 0;

	if (mode != NULL && (ret = hbextdrive_device_devctl((struct hbext_dev *)mnt, 0, 0x40040521, &v, 4)) == 0) {
		switch (v) {
		case 0:
		case 1:
			*mode = 0;
			break;
		case 2:
			*mode = 1;
			break;
		case 3:
			*mode = 2;
			break;
		case 4:
		case 5:
			*mode = 2;
			break;
		case 6:
		case 7:
		case 8:
			*mode = 0;
			break;
		case 9:
			*mode = 3;
			break;
		case 10:
			*mode = 4;
			break;
		}
	}
	return ret;
}

int hbext_set_random(struct hbext_mnt *mnt, unsigned char mode)
{
	unsigned				v = 0;

	switch (mode) {
	case 1:
		v = 2;
		break;
	case 2:
		v = 3;
		break;
	case 3:
		v = 9;
		break;
	case 4:
		v = 10;
		break;
	case 0:
	default:
		v = 1;
		break;
	}
	return hbextdrive_device_devctl((struct hbext_dev *)mnt, 0, 0x80040524, &v, 4);
}

int hbext_set_repeat(struct hbext_mnt *mnt, unsigned char mode)
{
	unsigned				v = 0;

	switch (mode) {
	case 1:
		v = 2;
		break;
	case 2:
		v = 6;
		break;
	case 3:
		v = 5;
		break;
	case 4:
		v = 6;
		break;
	case 0:
	default:
		v = 1;
		break;
	}
	return hbextdrive_device_devctl((struct hbext_dev *)mnt, 0, 0x80040522, &v, 4);
}

int hbext_get_repeat(struct hbext_mnt *mnt, unsigned char *mode)
{
	unsigned				v = 0;
	int						ret;

	if ((ret = hbextdrive_device_devctl((struct hbext_dev *)mnt, 0, 0x4004051f, &v, 4)) == 0) {
		switch (v) {
		case 2:
			*mode = 1;
			break;
		case 5:
			*mode = 3;
			break;
		case 6:
			*mode = 4;
			break;
		case 0:
		case 1:
		case 3:
		case 4:
		case 7:
		case 8:
			*mode = 0;
			break;
		}
	}
	return ret;
}

int hbext_get_signal(struct hbext_dev *dev, int *sig)
{
	int						ret = EINVAL;

	if (dev != NULL && sig != NULL) {
		ret = dev->fd2 == -1 ? EIO : 0;
		if (ret == 0)
			ret = hbextdrive_device_devctl(dev, 1, 0x4004051e, sig, 4);
	}
	return ret;
}

int hbext_get_time_pos(struct hbext_dev *dev, struct hbext_trackpos *tp)
{
	int						ret = EINVAL;

	if (tp != NULL)
		ret = hbextdrive_device_devctl(dev, 0, 0x40080510, tp, 8);
	return ret;
}

int hbext_get_track_pos(struct hbext_dev *dev, struct hbext_trackpos *tp)
{
	int						ret = EINVAL;

	if (tp != NULL)
		ret = hbextdrive_device_devctl(dev, 0, 0x4008050f, tp, 8);
	return ret;
}

int hbext_get_play_state(struct hbext_dev *dev, int *state)
{
	int						ret = EINVAL;

	if (state != NULL)
		ret = hbextdrive_device_devctl(dev, 0, 0x4004050e, state, 4);
	return ret;
}

int hbext_reset(struct hbext_dev *dev)
{
	int						ret;

	if ((ret = hbextdrive_device_devctl(dev, 1, 0x5ff, NULL, 0)) == 0)
		delay(400);
	return ret;
}

int hbext_get_meta(struct hbext_dev *dev, unsigned id, int dcmd, char *buf, int size)
{
	struct hbext_folder		m;
	int						ret = EINVAL;

	if (buf != NULL && size > 0) {
		memset(&m, 0, sizeof(m));
		m.id = id;
		if ((ret = hbextdrive_device_devctl(dev, 0, dcmd, &m, sizeof(m))) == 0) {
			if (m.name[0] == '\0')
				ret = EAGAIN;
			else
				strncpy(buf, m.name, size);
		}
	}
	return ret;
}

int hbext_get_year(struct hbext_dev *dev, unsigned id, struct hbext_year *y)
{
	y->id = id;
	return hbextdrive_device_devctl(dev, 0, 0xc038051b, y, sizeof(*y));
}

int hbext_slot_label(struct hbext_dev *changer, int slot, char *buf, int size)
{
	struct {
		unsigned			slot;
		unsigned			x4;
		char				name[604];
	}						l;
	int						ret = EINVAL;

	if (buf != NULL && size > 0) {
		memset(&l, 0, sizeof(l));
		l.slot = slot;
		if ((ret = hbextdrive_device_devctl(changer, 0, 0xc2640513, &l, sizeof(l))) == 0)
			strncpy(buf, l.name, size);
	}
	return ret;
}
