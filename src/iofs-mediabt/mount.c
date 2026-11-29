#include <alloca.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "mediabt.h"

struct subopt_ctx {
	struct {
		const char			*name;
		unsigned			any;
	}						log;
	int						arg;
	char					data[0];
};

int suboptif(struct subopt_ctx *ctx, char **value);
void subopthelp(struct subopt_ctx *ctx, char *const *opts, char *const *usage, int flags);
long strtosize(const char *s, char **end, long min, long max);
int timer_setdev(struct mediabt_dev *dev, int on);
struct mediabt_dev *iofsmediabt_devio_alloc(void *drv, const char *options);
void *sGCF_ReaderThread(void *arg);

static int iofsmediabt_info() __asm__("FUN_00005b84");
static int iofsmediabt_readdir() __asm__("FUN_00005d90");
static int iofsmediabt_readnowplaying() __asm__("FUN_00006024");
static int iofsmediabt_stat() __asm__("FUN_00006194");
static int iofsmediabt_devctl() __asm__("FUN_00006b7c");
static int iofsmediabt_timer() __asm__("FUN_00008900");
static int iofsmediabt_test() __asm__("FUN_0000912c");
static int iofsmediabt_mount(void *drv, void *unused, char *options) __attribute__((used));

static int iofsmediabt_options(struct mediabt_dev *dev, char *options)
{
	static char *const opts[] = {
		"use",
		"device\0?={devpath}",
		"verbose\0?={number}",
		"poll\0?={sec}",
		"mount\0?={path}",
		"rcount\0?={number}",
		"events",
		NULL
	};
	static char *const usage[] = {
		"device",
		"\tThe device to be used to communicate with the remote media source.",
		"verbose",
		"\tIncrease verbosity.",
		"mount",
		"\tMount WMS here.",
		"poll",
		"\tTimeout in seconds to poll the device (default 3 secs).",
		"rcount\tThe number of times the streamer should attempt to open the A2DP stream.",
		NULL
	};
	struct subopt_ctx ctx = { { dev->driver->iofs->name } };
	char *value;
	int err;

	dev->bt->poll = 1000;
	dev->bt->rcount = -1;
	dev->bt->device = strdup("/dev/wms/player1");
	while (options != NULL && *options != '\0') {
		if (ctx.log.any) {
			if ((err = suboptif(&ctx, &options)) != 0)
				return err;
			continue;
		}
		value = NULL;
		switch (getsubopt(&options, opts, &value)) {
		case 0:
			subopthelp(&ctx, opts, usage, 0);
			return 44;
		case 1:
			if (value == NULL) {
				if (dev->bt->verbose) {
#line 1938
					wms_log(dev, 2, __FUNCTION__, __LINE__, "Invalid device");
				}
				return 22;
			}
			snprintf(dev->bt->device, 4, value);
			break;
		case 2:
			dev->bt->verbose = strtosize(value != NULL ? value : "1", NULL, 0, 0x40000000);
			break;
		case 3:
			dev->bt->poll = strtosize(value, NULL, 1, 60);
			break;
		case 4:
			if (value != NULL)
				dev->bt->mount = strdup(value);
			break;
		case 5:
			if (value != NULL)
				dev->bt->rcount = strtosize(value, NULL, 1, 60);
			break;
		case 6:
			dev->bt->events = 1;
			break;
		default:
			if ((err = suboptif(&ctx, &value)) != 0)
				return err;
			break;
		}
	}
	if (dev->bt->mount == NULL)
		dev->bt->mount = "/fs/avrcp%#";
	return 0;
}

static int iofsmediabt_mount(void *drv, void *unused, char *options)
{
	struct mediabt *bt;
	struct mediabt_dev *dev;
	struct mediabt_dev *first;
	struct mediabt_dev *d;
	char *opts;
	int ret;
	int i;

#line 2024
	wms_log(0, 5, __FUNCTION__, __LINE__, "iofsmediabt_mount");
	bt = calloc(1, sizeof(*bt));
	if (bt == NULL) {
		ret = 11;
	} else {
		for (i = 0; i < 4; i++) {
			if (options != NULL && *options != '\0')
				opts = strcpy(_alloca(strlen(options) + 1), options);
			else
				opts = "";
			dev = iofsmediabt_devio_alloc(drv, opts);
			if (dev == NULL)
				return 11;
			bt->connected = 1;
			dev->readdir = iofsmediabt_readdir;
			dev->stat = iofsmediabt_stat;
			dev->devctl = iofsmediabt_devctl;
			dev->info = iofsmediabt_info;
			dev->timer = iofsmediabt_timer;
			dev->initialized = 0;
			dev->test = iofsmediabt_test;
			dev->readnowplaying = iofsmediabt_readnowplaying;
			dev->change_count = 0;
			dev->settings_changed = 0;
			dev->repeat = 0;
			dev->shuffle = 0;
			dev->player_num = i;
			dev->bt = bt;
			bt->devs[i] = dev;
		}
		bt->device = NULL;
		bt->x5c = -1;
		bt->device_name[0] = 0;
		bt->address[0] = 0;
		bt->conn_changed = 1;
		bt->logged_time = 0;
		bt->logged_state = 0;
		bt->skipped = 0;
		first = bt->devs[0];
		ret = iofsmediabt_options(first, opts);
		if (ret != 0) {
#line 2073
			wms_log(0, 2, __FUNCTION__, __LINE__, "error getting options");
		} else if (pthread_mutex_init(&bt->reader, NULL) != 0) {
#line 2079
			wms_log(0, 2, __FUNCTION__, __LINE__, "error mutex init");
		} else if (pthread_mutex_init(&bt->mutex, NULL) != 0) {
#line 2083
			wms_log(0, 2, __FUNCTION__, __LINE__, "error mutex init");
		} else if (sem_init(&bt->ready, 0, 0) != 0) {
#line 2087
			wms_log(0, 2, __FUNCTION__, __LINE__, "error sema init");
		} else if (IOFSMedia_BT_init(bt) <= 0) {
#line 2093
			wms_log(0, 2, __FUNCTION__, __LINE__, "error IOFSMedia_BT_init failed");
			ret = 11;
		} else {
			ret = pthread_create(&first->bt->thread, NULL, sGCF_ReaderThread, first);
			if (ret != 0) {
#line 2098
				wms_log(0, 2, __FUNCTION__, __LINE__, "iofsmediabt: could not create GCFReader thread, err=%d", ret);
			} else {
				for (i = 0; i < 4; i++) {
					d = bt->devs[i];
					sprintf(d->mountname, "/fs/avrcp%d", i);
					d->mount = d->mountname;
					timer_setdev(d, 1);
				}
			}
		}
	}
	return ret;
}
