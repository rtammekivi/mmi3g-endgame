#include <errno.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <alloca.h>
#include <string.h>
#include <libgen.h>
#include <pthread.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/neutrino.h>
#include <sys/dispatch.h>
#include <sys/slog.h>
#include <devctl.h>
#include <sys/slog.h>
#include <sys/cdrom.h>
#include "hbext.h"

__SRCVERSION("hbextdrive.c $Rev$");

struct hbext_dirent {
	unsigned				id;
	unsigned				mode;
	const char				*name;
};

extern char *__progname;

struct hbext_unit {
	char					_pad0[0x74];
	unsigned				slot;
	char					_pad1[0x88 - 0x78];
	unsigned				serial;
	char					name[0x80];
	char					type[0x84];
	int						devtype;
};

struct subopt_ctx {
	struct {
		const char			*name;
		unsigned			any;
	}						log;
	int						arg;
	char					data[0];
};

struct hbext_playinfo {
	unsigned				x0;
	unsigned				track;
	unsigned char			state;
	unsigned char			flags;
	unsigned short			metaseq;
	int						xc;
	unsigned				pos;
	int						speed;
};

struct hbext_yeardata {
	unsigned short			year;
	char					_pad0[6];
	char					str[40];
};

int verbose = 0;
static int hbext_print = 0;
static int hbext_pulse_code = 0;
static int hbext_thread_started = 0;
struct hbext_state *hbext_state = 0;

struct iofs_node *attr_open(struct hbext_mnt *mnt, struct hier_node *dir, unsigned ino);
void attr_close(struct hbext_mnt *mnt, struct iofs_node *a, int x, int y);
struct hier_node *hier_getdir(struct hbext_mnt *h, int idx, int create);
void notify(struct iofs_node *node);
unsigned path_sum(const char *name);

int hbext_folder_info(void *dev, struct hbext_folder *f);
int hbext_folder_name(void *dev, struct hbext_folder *f);
const char *hbext_dcmd_name(int dcmd);
int hbext_dev_state(struct hbext_mnt *mnt, struct hbext_devstate *ds);
int hbext_play(struct hbext_mnt *mnt);
int hbext_play_at(struct hbext_mnt *mnt, struct hbext_trackpos *pos);
int hbext_pause(struct hbext_mnt *mnt);
int hbext_resume(struct hbext_mnt *mnt);
int hbext_next_track(struct hbext_mnt *mnt);
int hbext_prev_track(struct hbext_mnt *mnt);
int hbext_fastfwd(struct hbext_mnt *mnt, int speed);
int hbext_fastrwd(struct hbext_mnt *mnt, int speed);
int hbext_select_slot(struct hbext_mnt *mnt, unsigned slot);
int hbext_get_random(struct hbext_mnt *mnt, void *arg);
int hbext_set_random(struct hbext_mnt *mnt, unsigned char mode);
int hbext_set_repeat(struct hbext_mnt *mnt, unsigned char mode);
int hbext_get_repeat(struct hbext_mnt *mnt, void *arg);
int hbext_get_signal(struct hbext_dev *dev, int *sig);
int hbext_get_time_pos(struct hbext_dev *dev, struct hbext_trackpos *tp);
int hbext_get_track_pos(struct hbext_dev *dev, struct hbext_trackpos *tp);
int hbext_get_play_state(struct hbext_dev *dev, int *state);
const char *hbext_play_state_name(int state);
int hbext_dev_start(struct hbext_dev *dev);
int hbext_dev_check(struct hbext_dev *dev);
int hbext_slot_count(struct hbext_dev *dev, int *count);
struct hbext_state *hbext_state_create(void *drv, char *options);
void hbext_dev_destroy(struct hbext_dev *dev);
struct hbext_dev *hbext_media_alloc();
int hbext_media_destroy(struct hbext_dev *dev);
void hbext_dev_close(struct hbext_dev *dev);
int timer_setdev(struct hbext_dev *dev, int on);
int hbext_get_meta(struct hbext_mnt *mnt, unsigned id, int type, char *buf, int size);
int hbext_get_year(struct hbext_mnt *mnt, unsigned id, struct hbext_year *y);
int hbextdrive_device_open(struct hbext_dev *dev);
int hbext_dev_mount(struct hbext_dev *dev);
int hbext_media_init(struct hbext_dev *dev);
int hbext_media_nomedia(struct hbext_dev *dev);
const char *hbext_device_path(struct hbext_dev *dev);
void hbext_set_mount(struct hbext_dev *dev, const char *path);
void hbext_set_device(struct hbext_dev *dev, const char *name);
void subopthelp(struct subopt_ctx *ctx, char **opts, char **usage, int flags);
long strtosize(const char *s, char **end, long min, long max);
int hbextdrive_changer_fsm(struct hbext_state *st);
int hbextdrive_slot_fsm(struct hbext_state *st, int slot);
int hbext_dev_unmount(struct hbext_dev *dev);
int hbext_update_status(struct hbext_state *st);
int hbext_update_slots(struct hbext_state *st);
int hbext_slot_label(struct hbext_dev *changer, int slot, char *buf, int size);
int hbext_deactivate_slots(struct hbext_state *st);
int hbext_activate_slot(struct hbext_state *st);
int hbext_active_slot(struct hbext_dev *changer, int *slot);
struct iofs_node *mount_find(struct hbext_dev *dev, int flags);
int hbext_play_path(struct hbext_mnt *mnt, char *buf, size_t size);
int fsys_stat(struct hbext_mnt *mnt, struct iofs_entry *ino, unsigned flags, const char *name);

void hbext_control_notify(struct hbext_mnt *mnt)
{
	struct iofs_node		*a;

	if ((a = attr_open(mnt, hier_getdir(mnt, mnt->menuid + 1, 1), 2)) != NULL) {
		if (a->waiting < 0)
			notify(a);
		attr_close(mnt, a, 0, 0);
	}
}

int hbext_control_stat(struct hbext_mnt *mnt, struct iofs_entry *ent, void *arg, const char *name)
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
		ent->size = hbext_play_path(mnt, NULL, 0);
		memcpy(ent->name, "current", 8);
		break;
	default:
		return ENOENT;
	}
	ent->flags = (ent->flags & 0xfcffffff) | 0x2b00;
	if (name != NULL && strcmp(ent->name, name) != 0)
		return ENOENT;
	return 0;
}

int hbext_readdir_menu(struct hbext_mnt *mnt, struct iofs_dir *dir, unsigned *parent, unsigned pos)
{
	struct iofs_entry		ent;
	unsigned				ino;
	struct hier_node		*node;

	for (ino = 2; ino <= 3; ino++) {
		ent.ino = ino;
		if (fsys_stat(mnt, &ent, 0x2000, NULL) != 0)
			continue;
		if (parent != NULL)
			*parent = (*parent & 0xff000000) | (ino & 0xffffff);
		else
			dir->node->w8 = (dir->node->w8 & 0xff000000) | ino;
		parent = &mnt->table[ino << mnt->shift];
		*parent = (path_sum(ent.name) << 24) & 0xff000000;
		if ((ent.mode & 0xf000) == 0x4000) {
			node = hier_getdir(mnt, ino, 1);
			dir->node->nlink++;
			node->w4 = (node->w4 & 0x1fffffff) | ((dir->attr & 0xffe00000) << 8);
			node->w8 = (node->w8 & 0xffffff) | ((dir->attr & 0x1fe000) << 11);
			node->nlink = (node->nlink & 0x7ffff) | ((dir->attr & 0x1fff) << 19);
			node->w8 = (node->w8 & 0xff000000) | 0xffffff;
		}
	}
	return 0;
}

int hbext_control_open(struct hbext_mnt *mnt, struct iofs_node *a, struct iofs_entry *ent)
{
	unsigned				ino;

	ino = a->ino;
	if (ino - 2 <= 1) {
		a->waiting |= 0x50000;
		if (ino == 2)
			a->waiting |= 0x200000;
		else
			a->waiting |= 0x100000;
		return 0;
	}
	return ENOSYS;
}

int hbextdrive_readlink_current(struct hbext_mnt *mnt, struct iofs_node *a, char *buf)
{
	if (a->ino != 3)
		return ENOTSUP;
	a->size = hbext_play_path(mnt, buf, mnt->frsize);
	return 0;
}

void hbextdrive_log(int level, const char *func, const char *fmt, ...)
{
	va_list					ap;
	char					buf[200];
	const char				*lvl;
	int						n;

	switch (level) {
	case 5:
		lvl = "INFO";
		break;
	case 3:
		lvl = "WARNING";
		break;
	case 2:
		lvl = "ERROR";
		break;
	default:
		lvl = "UNKNOWN";
		break;
	}
	n = snprintf(buf, sizeof(buf), "%s(%s) %s: ", __progname, func, lvl);
	va_start(ap, fmt);
	vsnprintf(buf + n, sizeof(buf) - n, fmt, ap);
	va_end(ap);
	slogf(0x32000003, level, "%s", buf);
	if (hbext_print) {
		fflush(stdout);
		printf("%s\n", buf);
	}
}

static struct hbext_folder hbext_folder;

static int hbextdrive_readdir(struct hbext_mnt *mnt, unsigned *pos, struct hbext_dirent *ent, int unused, unsigned flags)
{
	int						n = 0;

	switch (mnt->devtype) {
	case 1:
		if (mnt->active) {
			if (verbose > 4)
				hbextdrive_log(5, __FUNCTION__, "slot is active");
			memset(&hbext_folder, 0, sizeof(hbext_folder));
			if (flags & 1) {
				hbext_folder.id = pos[0] == 0 ? 0x10000 : pos[1];
				if (verbose > 4)
					hbextdrive_log(5, __FUNCTION__, "Getting info for HANDPATH=%d FolderEntry ID=%d", pos[0],
						hbext_folder.id);
				n = hbext_folder_info(mnt, &hbext_folder);
				if (verbose > 4)
					hbextdrive_log(5, __FUNCTION__, "devctl() returned %d", n);
				if (n == 0) {
					if (verbose > 3)
						hbextdrive_log(5, __FUNCTION__, "add track %d/%d: \"%s\" (%s) entryID=%d",
							hbext_folder.id >> 16, hbext_folder.id, hbext_folder.name,
							(hbext_folder.id & 0xffff) == 0 ? "DIR" : "FILE", hbext_folder.id);
					ent->name = hbext_folder.name;
					ent->id = hbext_folder.id;
					ent->mode = (hbext_folder.id & 0xffff) == 0 ? 0x416d : 0x8124;
					n = 1;
				} else if (n == 2) {
					if (verbose > 4)
						hbextdrive_log(5, __FUNCTION__, "Finished readdir()");
					n = 0;
				} else {
					if (verbose > 4)
						hbextdrive_log(5, __FUNCTION__, "Error on readdir()");
					errno = EIO;
					n = -1;
				}
			} else if (flags == 0) {
				hbext_folder.id = *pos;
				if (verbose > 3)
					hbextdrive_log(5, __FUNCTION__, "Name information requested for entryID=%d", hbext_folder.id);
				hbext_folder_name(mnt, &hbext_folder);
				ent->name = basename(hbext_folder.name);
				ent->id = hbext_folder.id;
				ent->mode = (hbext_folder.id & 0xffff) == 0 ? 0x416d : 0x8124;
				n = 1;
			} else {
				if (verbose > 1)
					hbextdrive_log(2, __FUNCTION__, "Unexpected flags=%x", flags);
			}
		} else {
			if (verbose > 4)
				hbextdrive_log(5, __FUNCTION__, "Slot is not active");
			errno = 122;
			n = -1;
		}
		break;
	case 0:
		if (verbose > 4)
			hbextdrive_log(5, __FUNCTION__, "Changer device does not have a filesystem");
		n = 0;
		break;
	}
	if (verbose > 4)
		hbextdrive_log(5, __FUNCTION__, "Returning with %d entries", n);
	return n;
}

static int hbextdrive_stat(struct hbext_mnt *mnt, unsigned *pos, struct iofs_entry *ent)
{
	int						err = 0;

	ent->size = 0;
	ent->mtime = 0;
	ent->atime = 0;
	ent->ctime = 0;
	ent->serial = *pos;
	if (*pos != 0 && mnt->devtype == 1 && mnt->active == 0)
		err = 122;
	return err;
}

static void *hbextdrive_signal_thread_func(void *arg);

static void hbext_start_signal_thread(struct hbext_dev *dev)
{
	pthread_attr_t			attr;

	if (!hbext_thread_started) {
		pthread_attr_init(&attr);
		pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
		pthread_create(NULL, &attr, hbextdrive_signal_thread_func, dev);
		hbext_thread_started = 1;
	}
}

static int hbextdrive_timer(struct hbext_dev *dev)
{
	int						rc, err, i;

	rc = hbextdrive_device_open(dev);
	if (verbose > 0)
		hbextdrive_log(5, __FUNCTION__, "hbextdrive_device_open returned %d", rc);
	if (rc == 0) {
		if (verbose > 0)
			hbextdrive_log(5, __FUNCTION__, "successfully opened %s", hbext_device_path(dev));
		if ((err = hbextdrive_device_open(hbext_state->changer)) != 0) {
			if (verbose > 0)
				hbextdrive_log(5, __FUNCTION__, "Unable to open the changer device");
			return err;
		}
		hbext_dev_mount(hbext_state->changer);
		for (i = 0; i <= 5; i++) {
			if ((err = hbextdrive_device_open(hbext_state->slot[i])) != 0) {
				if (verbose > 0)
					hbextdrive_log(5, __FUNCTION__, "Unable to open the device on slot %d", i);
				return err;
			}
		}
		hbext_start_signal_thread(hbext_state->changer);
		hbextdrive_changer_fsm(hbext_state);
	}
	return rc ? 2000 : 0;
}

static struct {
	int						dcmd;
	int						type;
	const char				*name;
} hbext_meta[] = {
	{ 0x40010e64, 0xc2680516, "SONG" },
	{ 0x40010e65, 0xc2680517, "ALBUM" },
	{ 0x40010e66, 0xc2680518, "ARTIST" },
	{ 0x40010e67, 0xc2680519, "GENRE" },
	{ 0x40010e68, 0xc268051a, "COMPOSER" },
	{ 0x40010e6b, 0xc268051c, "PUBLISHER" },
	{ 0x40010e6d, 0xc268051d, "COMMENT" },
};

#define PLAY					(hbext_state->changer->play)

static inline unsigned hbext_pos_id(const unsigned *pos)
{
	if (pos[0])
		return pos[1];
	return 0x10000;
}

static int hbextdrive_devctl(struct hbext_mnt *mnt, unsigned *pos, void *ocb, int dcmd, void *arg, int nbytes, int *ret)
{
	struct hbext_devstate	ds;
	struct hbext_folder		folder;
	struct hbext_year		year;
	struct hbext_trackpos	tp;
	int						status, i, j;
	unsigned				id;
	int						*data;

	status = 0x80000001;
	data = arg;
	if (*pos == -1)
		id = mnt->curid;
	else
		id = *pos == 0 ? 0x10000 : pos[1];
	if (dcmd != 0x40180e12 && dcmd != 0xc4040c40 && verbose > 1)
		hbextdrive_log(5, __FUNCTION__, "received dcmd %s", hbext_dcmd_name(dcmd));
	if (nbytes < (((unsigned)dcmd >> 16) & 0x3fff)) {
		if (verbose >= 0)
			hbextdrive_log(2, __FUNCTION__, "insufficient buffer size for DCMD %s", hbext_dcmd_name(dcmd));
	} else if (mnt->devtype == 1 && !mnt->active && dcmd != 0xc4040c40 && dcmd != 0x800c0c3f) {
		if (verbose > 3)
			hbextdrive_log(5, __FUNCTION__, "DEVCTL issued on non-active slot, not supported");
		return status = ENOTSUP;
	} else switch (dcmd) {
	case 0xe0a:
		if (pos[0] == 0 || (pos[1] & 0xffff) == 0) {
			if (verbose > 3)
				hbextdrive_log(5, __FUNCTION__, "playing ...");
			if ((status = hbext_play(mnt)) != 0) {
				PLAY.track = 0;
				PLAY.state = 2;
				PLAY.speed = 0;
			} else {
				PLAY.track = 0;
				PLAY.pos = 0;
				PLAY.state = 1;
				PLAY.speed = 1;
			}
		} else {
			*(uint64_t *)&tp = 0;
			tp.id = hbext_pos_id(pos);
			if ((status = hbext_play_at(mnt, &tp)) != 0) {
				PLAY.track = 0;
				PLAY.pos = 0;
				PLAY.state = 2;
				PLAY.speed = 0;
				break;
			}
			mnt->curid = tp.id;
			PLAY.track = tp.id;
			PLAY.pos = 0;
			PLAY.state = 1;
			PLAY.speed = 1;
			memset(&folder, 0, sizeof(folder));
			folder.id = tp.id;
			if (hbext_folder_name(hbext_state->changer, &folder) == 0) {
				if (verbose > 2)
					hbextdrive_log(5, __FUNCTION__, "symlink file = %s", folder.name);
				strncpy(hbext_state->path, folder.name, 600);
			}
			if (verbose > 3)
				hbextdrive_log(5, __FUNCTION__, "playing at %d/%d", tp.id >> 16, tp.id);
		}
		break;
	case 0xe0c:
		status = hbext_pause(mnt);
		PLAY.state = 2;
		PLAY.speed = 0;
		break;
	case 0xe0d:
		if ((status = hbext_resume(mnt)) != 0) {
			PLAY.state = 2;
			PLAY.speed = 0;
		} else {
			PLAY.state = 1;
			PLAY.speed = 1;
		}
		break;
	case 0xe0e:
		status = hbext_next_track(mnt);
		break;
	case 0xe0f:
		status = hbext_prev_track(mnt);
		break;
	case 0x80040e10:
	case 0x80040e11:
		if (verbose > 1)
			hbextdrive_log(5, __FUNCTION__, "speed = %d", *(int *)data);
		if (*(int *)data == 1) {
			status = hbextdrive_devctl(mnt, pos, ocb, 0xe0d, arg, nbytes, ret);
			if (verbose > 3)
				hbextdrive_log(5, __FUNCTION__, "Resuming playback ");
			PLAY.state = 1;
			PLAY.speed = 1;
		} else if (dcmd == 0x80040e10) {
			status = hbext_fastfwd(mnt, *(int *)data);
			PLAY.state = 1;
			PLAY.speed = 4;
		} else {
			status = hbext_fastrwd(mnt, *(int *)data);
			PLAY.state = 1;
			PLAY.speed = -4;
		}
		break;
	case 0x40010e64:
	case 0x40010e65:
	case 0x40010e66:
	case 0x40010e67:
	case 0x40010e68:
	case 0x40010e6b:
	case 0x40010e6d:
		for (i = 0; i <= 6; i++) {
			if (hbext_meta[i].dcmd == dcmd) {
				if ((status = hbext_get_meta(mnt, id, hbext_meta[i].type, data, 64)) == 0) {
					if (verbose > 4)
						hbextdrive_log(5, __FUNCTION__, "%s='%s'", hbext_meta[i].name, (char *)data);
					*ret = strlen(data) + 1;
				}
				if (hbext_state->pollmeta) {
					if (status == 0) {
						if (mnt->metastate <= 1) {
							if (verbose > 4)
								hbextdrive_log(5, __FUNCTION__, "Got valid meta-data up metaseq number");
							mnt->metastate = 2;
							mnt->metaseq++;
						}
					} else if (mnt->metastate == 0)
						mnt->metastate = 1;
				}
				break;
			}
		}
		break;
	case 0x40300e69:
		if ((status = hbext_get_year(mnt, id, &year)) == 0) {
			struct hbext_yeardata	*yd = data;

			yd->year = atoi(year.str);
			strncpy(yd->str, year.str, 39);
			if (verbose > 4)
				hbextdrive_log(5, __FUNCTION__, "YEAR=%d, YEAR(ASCII)='%s'", yd->year, yd->str);
			*ret = 1;
		}
		break;
	case 0x40010e6a:
		if (nbytes > 10) {
			status = 0;
			utoa((unsigned short)id, data, 10);
			*ret = strlen(data) + 1;
			if (verbose > 4)
				hbextdrive_log(5, __FUNCTION__, "TRACKNUMBER='%s'", (char *)data);
		} else
			status = ENOMEM;
		break;
	case 0x40180e12:
		memset(data, 0, sizeof(struct hbext_playinfo));
		((struct hbext_playinfo *)data)->track = PLAY.track;
		((struct hbext_playinfo *)data)->pos = PLAY.pos;
		((struct hbext_playinfo *)data)->state = PLAY.state;
		((struct hbext_playinfo *)data)->metaseq = mnt->metaseq;
		if ((((struct hbext_playinfo *)data)->speed = PLAY.speed) == 4)
			((struct hbext_playinfo *)data)->flags |= 1;
		else if (((struct hbext_playinfo *)data)->speed == -4)
			((struct hbext_playinfo *)data)->flags |= 2;
		if (verbose > 4)
			hbextdrive_log(5, __FUNCTION__,
				"DCMD_MEDIA_PLAYBACK_INFO: track %u - %d/%d [PBSTATE=%d speed=%d flags=%x] metaseq=%d metastate=%d",
				((struct hbext_playinfo *)data)->track, ((struct hbext_playinfo *)data)->pos, ((struct hbext_playinfo *)data)->xc, ((struct hbext_playinfo *)data)->state, ((struct hbext_playinfo *)data)->speed, ((struct hbext_playinfo *)data)->flags, ((struct hbext_playinfo *)data)->metaseq, mnt->metastate);
		status = 0;
		break;
	case 0x40010e13:
		status = hbext_get_repeat(mnt, data);
		break;
	case 0x80010e14:
		status = hbext_set_repeat(mnt, *(unsigned char *)data);
		break;
	case 0x40010e15:
		status = hbext_get_random(mnt, data);
		break;
	case 0x80010e16:
		status = hbext_set_random(mnt, *(unsigned char *)data);
		break;
	case 0xc4040c40:
		memset(&ds, 0, sizeof(ds));
		memset(data, 0, sizeof(cdrom_mechanism_status_t));
		if ((status = hbext_dev_state(mnt, &ds)) != 0)
			break;
		switch (ds.state) {
		case 1:
			((cdrom_mechanism_status_t *)data)->hdr.mech_state = CDROM_MSH_MECHANISM_IDLE;
			break;
		case 5:
		case 14:
			((cdrom_mechanism_status_t *)data)->hdr.changer_state_slot = CDROM_MSH_CHANGER_LOADING;
			break;
		case 6:
			((cdrom_mechanism_status_t *)data)->hdr.changer_state_slot = CDROM_MSH_CHANGER_UNLOADING;
			break;
		default:
			((cdrom_mechanism_status_t *)data)->hdr.changer_state_slot = CDROM_MSH_CHANGER_READY;
			break;
		}
		((cdrom_mechanism_status_t *)data)->hdr.num_slots_avail = ds.nslots;
		((cdrom_mechanism_status_t *)data)->hdr.slot_table_len = ds.nslots;
		for (j = 0; j < ds.nslots && j < 10; j++)
			if (ds.slotstate[j] == 1)
				((cdrom_mechanism_status_t *)data)->str[j].flags |= CDROM_STR_DISC_PRESENT;
		((cdrom_mechanism_status_t *)data)->hdr.mech_state &= ~0x07;
		((cdrom_mechanism_status_t *)data)->hdr.changer_state_slot &= ~0x1f;
		((cdrom_mechanism_status_t *)data)->hdr.mech_state |= hbext_state->curslot >> 5;
		((cdrom_mechanism_status_t *)data)->hdr.changer_state_slot |= hbext_state->curslot & 0x1f;
		break;
	case 0x800c0c3f:
		if (((cdrom_exchange_t *)data)->operation == CDROM_EXCHANGE_LOAD) {
			if (verbose > 1)
				hbextdrive_log(5, __FUNCTION__, "changer operation: CDROM_EXCHANGE_LOAD %d", ((cdrom_exchange_t *)data)->slot);
			status = hbext_select_slot(mnt, ((cdrom_exchange_t *)data)->slot);
		} else {
			if (verbose > 1)
				hbextdrive_log(3, __FUNCTION__, "unknown changer operation (%d)", ((cdrom_exchange_t *)data)->operation);
		}
		break;
	case 0xc38:
	case 0xc39:
		break;
	}
	return status;
}

static int hbextdrive_getinfo(struct hbext_unit *unit, void *xml)
{
	char					buf[256];
	int						i;

	if (verbose > 1)
		hbextdrive_log(5, __FUNCTION__, "START");
	xmlbuf_del(xml, "media");
	xmlbuf_del(xml, "slots");
	xmlbuf_del(xml, "changer");
	switch (unit->devtype) {
	case 1:
		xmlbuf_add(xml, "media", NULL);
		xmlbuf_add(xml, "device", "HBExtDrive");
		utoa(unit->slot, buf, 10);
		xmlbuf_add(xml, "slot", buf);
		utoa(unit->serial, buf, 16);
		xmlbuf_add(xml, "serial", buf);
		xmlbuf_add(xml, "name", unit->name);
		xmlbuf_add(xml, "type", unit->type);
		xmlbuf_add(xml, NULL, NULL);
		break;
	case 0:
		xmlbuf_add(xml, "changer", NULL);
		xmlbuf_add(xml, "device", "HBExtDrive");
		xmlbuf_add(xml, "slots", NULL);
		xmlbuf_add(xml, "number", "6");
		for (i = 0; i <= 5; i++) {
			xmlbuf_add(xml, "info", NULL);
			utoa(((struct hbext_unit *)hbext_state->slot[i])->slot, buf, 10);
			xmlbuf_add(xml, "slot", buf);
			device_string(hbext_state->slot[i], buf, 255);
			xmlbuf_add(xml, "device", buf);
			xmlbuf_add(xml, NULL, NULL);
		}
		xmlbuf_add(xml, NULL, NULL);
		break;
	default:
		if (verbose > 1)
			hbextdrive_log(2, __FUNCTION__, "Error creating info.xml due to unexpected device type");
		return ENOTSUP;
	}
	return 0;
}

int hbextdrive_options(struct hbext_state *st, char *options, int arg)
{
	int						i = 0;
	int						ret = EINVAL;
	static char				*hbext_opts[] = {
		"use",
		"device",
		"mount",
		"verbose",
		"print",
		"pollmeta",
		NULL
	};
	static char				*hbext_usage[] = {
		"device", "\tThe extmediaplayer device name (default is /dev/extmediaplayer/player1)",
		"verbose", "\tIncrease verbosity.",
		"mount", "\tThe filesystem mountpoint",
		"print", "\tPrint",
		"pollmeta", "\tPoll for metadata rather than use drive notifications",
		NULL
	};
	char					buf[128];
	struct subopt_ctx		ctx = { { st->changer->driver->module->name }, arg };
	char					*value, *opt;

	if (st != NULL) {
		value = NULL;
		ret = 0;
		while (ret == 0 && options != NULL && *options != '\0') {
			opt = options;
			switch (getsubopt(&options, hbext_opts, &value)) {
			case 0:
				subopthelp(&ctx, hbext_opts, hbext_usage, 0);
				return 44;
			case 1:
				hbext_set_device(st->changer, value);
				for (i = 0; i <= 5; i++)
					hbext_set_device(st->slot[i], value);
				break;
			case 2:
				snprintf(buf, sizeof(buf), "%s/changer", value);
				hbext_set_mount(st->changer, buf);
				for (i = 0; i <= 5; i++) {
					snprintf(buf, sizeof(buf), "%s/changer/slot%d", value, i);
					hbext_set_mount(st->slot[i], buf);
				}
				break;
			case 3:
				verbose = strtosize(value, NULL, 0, 5);
				break;
			case 4:
				hbext_print = 1;
				break;
			case 5:
				st->pollmeta = 1;
				break;
			default:
				if (verbose >= 0)
					hbextdrive_log(2, __FUNCTION__, "Unknown option: %s", opt);
				ret = EINVAL;
				break;
			}
		}
	}
	return ret;
}

static void *hbextdrive_signal_thread_func(void *arg)
{
	int						sig = 0;
	int						ret = 0;
	struct hbext_dev		*dev = arg;

	if (verbose > 0)
		hbextdrive_log(5, __FUNCTION__, "signal thread is running.");
	if (dev != NULL) {
		while (sig != 0x5ff) {
			if ((ret = hbext_get_signal(dev, &sig)) != 0) {
				if (verbose > 0)
					hbextdrive_log(2, __FUNCTION__, "error receiving signal (%d)", ret);
				delay(100);
			} else
				MsgSendPulse(dev->driver->ctl->coid, 12, hbext_pulse_code, sig);
		}
	}
	if (verbose > 0)
		hbextdrive_log(5, __FUNCTION__, "signal thread stopped. ret=%d", ret);
	return NULL;
}

static int hbextdrive_pulse_handler(message_context_t *ctp, int code, unsigned flags, void *handle)
{
	struct hbext_folder		folder;
	struct hbext_devstate	ds;
	char					buf[64];
	struct hbext_trackpos	tp;
	int						state = 0;
	int						value = ctp->msg->pulse.value.sival_int;
	struct hbext_state		*st = handle;
	int						notify = 0;
	int						got;
	unsigned				id;

	if (verbose > 2)
		hbextdrive_log(5, __FUNCTION__, "**** recieved signal for %s ****", hbext_dcmd_name(value));
	switch (value) {
	case 0x40040512:
	case 0x4084050d:
		hbextdrive_changer_fsm(hbext_state);
		break;
	case 0x40080510:
		*(uint64_t *)&tp = 0;
		if (hbext_get_time_pos(st->changer, &tp) == 0) {
			if (verbose > 2)
				hbextdrive_log(5, __FUNCTION__, "play time pos = %d", tp.x4);
			st->changer->play.pos = tp.x4;
			notify = 1;
		}
		if (st->pollmeta && st->mnt != NULL && st->mnt->metastate == 1) {
			got = 0;
			id = st->mnt->curid;
			if (verbose > 4)
				hbextdrive_log(5, __FUNCTION__, "Waiting for meta-data");
			if (hbext_get_meta((struct hbext_mnt *)st->changer, id, 0xc2680516, buf, 64) == 0)
				got = 1;
			if (hbext_get_meta((struct hbext_mnt *)st->changer, id, 0xc2680517, buf, 64) == 0)
				got = 1;
			if (hbext_get_meta((struct hbext_mnt *)st->changer, id, 0xc2680518, buf, 64) == 0)
				got = 1;
			if (hbext_get_meta((struct hbext_mnt *)st->changer, id, 0xc2680519, buf, 64) == 0)
				got = 1;
			if (hbext_get_meta((struct hbext_mnt *)st->changer, id, 0xc268051a, buf, 64) == 0)
				got = 1;
			if (hbext_get_meta((struct hbext_mnt *)st->changer, id, 0xc038051b, buf, 64) == 0)
				got = 1;
			if (hbext_get_meta((struct hbext_mnt *)st->changer, id, 0xc268051c, buf, 64) == 0)
				got = 1;
			if (hbext_get_meta((struct hbext_mnt *)st->changer, id, 0xc268051d, buf, 64) == 0)
				got = 1;
			if (got) {
				if (verbose > 4)
					hbextdrive_log(5, __FUNCTION__, "Got valid meta-data now up the metaseq to %d+1",
						st->mnt->metaseq++);
				st->mnt->metastate = 2;
				st->mnt->metaseq++;
			}
		}
		break;
	case 0x4008050f:
		*(uint64_t *)&tp = 0;
		if (hbext_get_track_pos(st->changer, &tp) != 0)
			break;
		if (verbose > 2)
			hbextdrive_log(5, __FUNCTION__, "play track pos = %d/%d", tp.id >> 16, tp.id);
		st->changer->play.track = tp.id;
		st->changer->play.pos = 0;
		memset(&folder, 0, sizeof(folder));
		folder.id = tp.id;
		if (hbext_folder_name(st->changer, &folder) == 0) {
			if (verbose > 2)
				hbextdrive_log(5, __FUNCTION__, "path = %s", folder.name);
			strncpy(hbext_state->path, folder.name, 600);
		}
		if (st->mnt != NULL) {
			st->mnt->metastate = 0;
			st->mnt->curid = tp.id;
			if (verbose > 4)
				hbextdrive_log(5, __FUNCTION__, "New track reset the metadata, state=%d seq=%d",
					st->mnt->metastate, st->mnt->metaseq);
		}
		notify = 1;
		break;
	case 0x4004050e:
		if (hbext_get_play_state(st->changer, &state) != 0)
			break;
		if (verbose > 2)
			hbextdrive_log(5, __FUNCTION__, "play state = %s", hbext_play_state_name(state));
		switch (state) {
		case 1:
			st->changer->play.state = 1;
			hbext_state->changer->play.speed = 1;
			*(uint64_t *)&tp = 0;
			if (hbext_get_track_pos(st->changer, &tp) != 0)
				break;
			memset(&folder, 0, sizeof(folder));
			folder.id = tp.id;
			st->changer->play.track = tp.id;
			if (hbext_folder_name(st->changer, &folder) != 0)
				break;
			if (verbose > 2)
				hbextdrive_log(5, __FUNCTION__, "path = %s", folder.name);
			strncpy(hbext_state->path, folder.name, 128);
			break;
		case 2:
			st->changer->play.state = 2;
			hbext_state->changer->play.speed = 0;
			break;
		case 4:
			st->changer->play.state = 1;
			if (hbext_dev_state((struct hbext_mnt *)st->changer, &ds) != 0)
				break;
			if (ds.state == 7)
				hbext_state->changer->play.speed = 4;
			else if (ds.state == 8)
				hbext_state->changer->play.speed = -4;
			break;
		}
		notify = 1;
		break;
	case 0xc2680516:
	case 0xc2680517:
	case 0xc2680518:
	case 0xc2680519:
	case 0xc268051a:
	case 0xc038051b:
	case 0xc268051c:
	case 0xc268051d:
		if (st->pollmeta || st->mnt == NULL)
			break;
		st->mnt->metaseq++;
		notify = 1;
		break;
	}
	if (st->mnt != NULL && st->mnt->notify != NULL && notify) {
		if (verbose > 4)
			hbextdrive_log(5, __FUNCTION__, "Sending notification on control point");
		hbext_control_notify(st->mnt->notify);
	}
	return 0;
}

static int hbextdrive_readlink(void)
{
	if (verbose > 2)
		hbextdrive_log(3, __FUNCTION__, "hbextdrive_readlink not implemented");
	return EIO;
}

static int hbextdrive_read(void)
{
	if (verbose > 2)
		hbextdrive_log(3, __FUNCTION__, "hbextdrive_read not implemented");
	return EIO;
}

static int hbextdrive_write(void)
{
	if (verbose > 2)
		hbextdrive_log(3, __FUNCTION__, "hbextdrive_write not implemented");
	return EIO;
}

static int hbextdrive_notify(void)
{
	if (verbose > 2)
		hbextdrive_log(3, __FUNCTION__, "hbextdrive_notify not implemented");
	return EIO;
}

int hbextdrive_init(void *drv, void *unused, char *options)
{
	int						ret = EAGAIN;
	int						i;
	struct hbext_dev		*dev;

	if (verbose >= 0)
		hbextdrive_log(5, __FUNCTION__, "Module: hbextdrive, Build: Jan 12 2009 11:02:49");
	if (verbose >= 0)
		hbextdrive_log(5, __FUNCTION__, "Options: %s", options != NULL ? options : "<none>");
	hbext_state = hbext_state_create(drv, options);
	if (hbext_state == NULL) {
		if (verbose >= 0)
			hbextdrive_log(2, __FUNCTION__, "failed to create all devices");
	} else {
		if (verbose > 0)
			hbextdrive_log(5, __FUNCTION__, "Successfully created changer device pDev=%p", hbext_state->changer);
		hbext_dev_start(hbext_state->changer);
		if ((ret = hbextdrive_options(hbext_state, options, 0)) != 0) {
			hbext_dev_destroy(hbext_state->changer);
			return ret;
		}
		for (i = 0; i <= 5; i++) {
			dev = hbext_state->slot[i];
			hbext_dev_start(dev);
			if (verbose > 0)
				hbextdrive_log(5, __FUNCTION__, "Successfully created slot device #%d pDev=%p", i, dev);
		}
		hbext_pulse_code = pulse_attach((dispatch_t *)hbext_state->changer->driver->ctl->dpp, 2, 0,
			hbextdrive_pulse_handler, hbext_state);
		if (hbext_pulse_code == -1) {
			ret = errno;
			hbext_dev_destroy(hbext_state->changer);
			for (i = 0; i <= 5; i++)
				hbext_dev_destroy(hbext_state->slot[i]);
			if (verbose > 0)
				hbextdrive_log(5, __FUNCTION__, "Unable to attach pulse handler");
		} else
			timer_setdev(hbext_state->changer, 1);
	}
	return ret;
}

static char hbext_dcmd_buf[32];

const char *hbext_dcmd_name(int dcmd)
{
	const char				*s = "";

	switch (dcmd) {
	case 0x500:
		s = "DCMD_HBEXTPLAYER_PLAY";
		break;
	case 0x501:
		s = "DCMD_HBEXTPLAYER_PAUSE";
		break;
	case 0x502:
		s = "DCMD_HBEXTPLAYER_RESUME";
		break;
	case 0x503:
		s = "DCMD_HBEXTPLAYER_STOP";
		break;
	case 0x504:
		s = "DCMD_HBEXTPLAYER_NEXT_TRACK";
		break;
	case 0x505:
		s = "DCMD_HBEXTPLAYER_PREV_TRACK";
		break;
	case 0x506:
		s = "DCMD_HBEXTPLAYER_FASTFWD";
		break;
	case 0x507:
		s = "DCMD_HBEXTPLAYER_FASTRWD";
		break;
	case 0x80080508:
		s = "DCMD_HBEXTPLAYER_SET_PLAY_TRACK_POS";
		break;
	case 0x80080509:
		s = "DCMD_HBEXTPLAYER_SET_PLAY_TIME_POS";
		break;
	case 0x8004050a:
		s = "DCMD_HBEXTPLAYER_SELECT_SLOT";
		break;
	case 0x4084050d:
		s = "DCMD_HBEXTPLAYER_GET_DEVICE_STATE";
		break;
	case 0x4004050e:
		s = "DCMD_HBEXTPLAYER_GET_PLAY_STATE";
		break;
	case 0x4008050f:
		s = "DCMD_HBEXTPLAYER_GET_PLAY_TRACK_POS";
		break;
	case 0x40080510:
		s = "DCMD_HBEXTPLAYER_GET_PLAY_TIME_POS";
		break;
	case 0x40040511:
		s = "DCMD_HBEXTPLAYER_GET_NUMBER_OF_SLOTS";
		break;
	case 0x40040512:
		s = "DCMD_HBEXTPLAYER_GET_SELECTED_SLOT";
		break;
	case 0xc2680514:
		s = "DCMD_HBEXTPLAYER_GET_FOLDERENTRY";
		break;
	case 0xc0080515:
		s = "DCMD_HBEXTPLAYER_GET_ATTR";
		break;
	case 0xc2680516:
		s = "DCMD_HBEXTPLAYER_GET_SONG";
		break;
	case 0xc2680517:
		s = "DCMD_HBEXTPLAYER_GET_ALBUM";
		break;
	case 0xc2680518:
		s = "DCMD_HBEXTPLAYER_GET_ARTIST";
		break;
	case 0xc2680519:
		s = "DCMD_HBEXTPLAYER_GET_GENRE";
		break;
	case 0xc268051a:
		s = "DCMD_HBEXTPLAYER_GET_COMPOSER";
		break;
	case 0xc038051b:
		s = "DCMD_HBEXTPLAYER_GET_RELEASEDATE";
		break;
	case 0xc268051c:
		s = "DCMD_HBEXTPLAYER_GET_PUBLISHER";
		break;
	case 0xc268051d:
		s = "DCMD_HBEXTPLAYER_GET_COMMENT";
		break;
	case 0x4004051e:
		s = "DCMD_HBEXTPLAYER_SIGNAL_GET_EVENT";
		break;
	case 0x4004051f:
		s = "DCMD_HBEXTPLAYER_GET_RANDOM_MODE";
		break;
	case 0x40040520:
		s = "DCMD_HBEXTPLAYER_GET_SCAN_MODE";
		break;
	case 0x40040521:
		s = "DCMD_HBEXTPLAYER_GET_REPEAT_MODE";
		break;
	case 0x80040522:
		s = "DCMD_HBEXTPLAYER_SET_RANDOM_MODE";
		break;
	case 0x80040523:
		s = "DCMD_HBEXTPLAYER_SET_SCAN_MODE";
		break;
	case 0x80040524:
		s = "DCMD_HBEXTPLAYER_SET_REPEAT_MODE";
		break;
	case 0x5ff:
		s = "DCMD_HBEXTPLAYER_FORCE_EXIT";
		break;
	case 0xe0a:
		s = "DCMD_MEDIA_PLAY";
		break;
	case 0x80040e0b:
		s = "DCMD_MEDIA_PLAY_AT";
		break;
	case 0xe0c:
		s = "DCMD_MEDIA_PAUSE";
		break;
	case 0xe0d:
		s = "DCMD_MEDIA_RESUME";
		break;
	case 0xe0e:
		s = "DCMD_MEDIA_NEXT_TRACK";
		break;
	case 0xe0f:
		s = "DCMD_MEDIA_PREV_TRACK";
		break;
	case 0x80040e10:
		s = "DCMD_MEDIA_FASTFWD";
		break;
	case 0x80040e11:
		s = "DCMD_MEDIA_FASTRWD";
		break;
	case 0x40180e12:
		s = "DCMD_MEDIA_PLAYBACK_INFO";
		break;
	case 0x40010e13:
		s = "DCMD_MEDIA_GET_SHUFFLE";
		break;
	case 0x80010e14:
		s = "DCMD_MEDIA_SET_SHUFFLE";
		break;
	case 0x40010e15:
		s = "DCMD_MEDIA_GET_REPEAT";
		break;
	case 0x80010e16:
		s = "DCMD_MEDIA_SET_REPEAT";
		break;
	case 0x40010e64:
		s = "DCMD_MEDIA_SONG";
		break;
	case 0x40010e65:
		s = "DCMD_MEDIA_ALBUM";
		break;
	case 0x40010e66:
		s = "DCMD_MEDIA_ARTIST";
		break;
	case 0x40010e67:
		s = "DCMD_MEDIA_GENRE";
		break;
	case 0x40010e68:
		s = "DCMD_MEDIA_COMPOSER";
		break;
	case 0x40300e69:
		s = "DCMD_MEDIA_RELEASE_DATE";
		break;
	case 0x40010e6a:
		s = "DCMD_MEDIA_TRACK_NUM";
		break;
	case 0x40010e6b:
		s = "DCMD_MEDIA_PUBLISHER";
		break;
	case 0x60000e77:
		s = "DCMD_MEDIA_GET_DEVINFO";
		break;
	case 0x80080e78:
		s = "DCMD_MEDIA_UPNP_CDS_BROWSE";
		break;
	case 0xe0000e79:
		s = "DCMD_MEDIA_DRM_IS_AUTH";
		break;
	case 0xe0000e7a:
		s = "DCMD_MEDIA_DRM_REGISTER";
		break;
	case 0xe0000e7b:
		s = "DCMD_MEDIA_DRM_PROXIMTY";
		break;
	case 0xe0000e7c:
		s = "DCMD_MEDIA_DRM_LICENSE";
		break;
	case 0xe0000e7d:
		s = "DCMD_MEDIA_DRM_CHALLENGE";
		break;
	case 0x800c0c3f:
		s = "DCMD_CAM_CDROM_EXCHANGE";
		break;
	case 0xc4040c40:
		s = "DCMD_CAM_CDROM_MECHANISM_STATUS";
		break;
	default:
		s = hbext_dcmd_buf;
		snprintf(hbext_dcmd_buf, sizeof(hbext_dcmd_buf), "0x%08X", dcmd);
		break;
	}
	return s;
}

const char *hbext_play_state_name(int state)
{
	const char				*s;

	switch (state) {
	case 1:
		s = "PLAYING";
		break;
	case 2:
		s = "PAUSED";
		break;
	case 3:
		s = "STOPPED";
		break;
	case 4:
		s = "SEEKING";
		break;
	case 0:
	default:
		s = "UNKNOWN";
		break;
	}
	return s;
}

const char *hbext_disc_state_name(unsigned state)
{
	const char				*s;
	static const char		*names[] = {
		"UNKNOWN",
		"DISCIN",
		"EMPTY",
		"UNAVAILABLE"
	};

	if (state <= 3)
		s = names[state];
	else
		s = "[ERROR]";
	return s;
}

const char *hbext_deck_status_name(unsigned status)
{
	const char				*s;
	static const char		*names[] = {
		"HBDECK_STATUS_UNKNOWN",
		"HBDECK_STATUS_EMPTY",
		"HBDECK_STATUS_PLAY",
		"HBDECK_STATUS_STOP",
		"HBDECK_STATUS_PAUSE",
		"HBDECK_STATUS_LOAD",
		"HBDECK_STATUS_UNLOAD",
		"HBDECK_STATUS_SEARCH_FORWARD",
		"HBDECK_STATUS_SEARCH_BACKWARD",
		"HBDECK_STATUS_FAST_FORWARD",
		"HBDECK_STATUS_FAST_BACKWARD",
		"HBDECK_STATUS_SLOWMOTION_FORWARD",
		"HBDECK_STATUS_SLOWMOTION_BACKWARD",
		"HBDISC_STATUS_FILEPLAY",
		"HBDECK_STATUS_RETRACT",
		"HBDECK_STATUS_STEPBYSTEP",
		"HBDECK_STATUS_PRESTOP",
		"HBDECK_STATUS_REWINDTOBEGINOFTAPE",
		"HBDECK_STATUS_FORWARDTOENDOFTAPE",
		"HBDECK_STATUS_SEARCHSTARTPOSITIONNEXTTITLE",
		"HBDECK_STATUS_SEARCHSTARTPOSITIONLASTTITLE",
		"HBDECK_STATUS_FILETRANSFER"
	};

	if (status <= 21)
		s = names[status];
	else
		s = "[ERROR]";
	return s;
}

int hbextdrive_changer_fsm(struct hbext_state *st)
{
	int						i;

	if (verbose > 2)
		hbextdrive_log(5, __FUNCTION__, "C-FSM: Current state=%s, FSM State=%s",
			hbext_deck_status_name(st->changer->status), hbext_deck_status_name(st->changer->play.fsm));
	hbext_update_status(st);
	hbext_update_slots(st);
	switch (st->changer->play.fsm) {
	case 0:
		for (i = 0; i <= 5; i++)
			hbextdrive_slot_fsm(st, i);
		hbext_activate_slot(st);
		break;
	case 3:
		switch (st->changer->status) {
		case 5:
		case 6:
			if (verbose > 2)
				hbextdrive_log(5, __FUNCTION__, "C-FSM STOP->LOAD/UNLOAD: Mark all active slots inactive");
			hbext_deactivate_slots(st);
			break;
		case 3:
			if (verbose > 2)
				hbextdrive_log(5, __FUNCTION__, "C-FSM STOP->STOP: Call the slot FSM, possible mount");
			for (i = 0; i <= 5; i++)
				hbextdrive_slot_fsm(st, i);
			hbext_activate_slot(st);
			break;
		}
		break;
	case 2:
	case 4:
		switch (st->changer->status) {
		case 3:
			if (verbose > 2)
				hbextdrive_log(5, __FUNCTION__, "C-FSM PLAY/PAUSE->STOP: Deactivate all slots");
			hbext_deactivate_slots(st);
			break;
		case 5:
		case 6:
			if (verbose > 2)
				hbextdrive_log(5, __FUNCTION__, "C-FSM PLAY/PAUSE->LOAD/UNLOAD: Deactivate all slots");
			hbext_deactivate_slots(st);
			break;
		}
		break;
	case 5:
		switch (st->changer->status) {
		case 3:
			if (verbose > 2)
				hbextdrive_log(5, __FUNCTION__, "C-FSM LOAD->STOP: Call the slot FSM, possible mount");
			for (i = 0; i <= 5; i++)
				hbextdrive_slot_fsm(st, i);
			hbext_activate_slot(st);
			break;
		case 5:
			if (verbose > 2)
				hbextdrive_log(5, __FUNCTION__, "C-FSM LOAD->LOAD: Deactivate all slots");
			hbext_deactivate_slots(st);
			break;
		}
		break;
	case 6:
		switch (st->changer->status) {
		case 3:
			if (verbose > 2)
				hbextdrive_log(5, __FUNCTION__, "C-FSM UNLOAD->STOP: Call The slot FSM, possible mount");
			for (i = 0; i <= 5; i++)
				hbextdrive_slot_fsm(st, i);
			hbext_activate_slot(st);
			break;
		case 6:
			hbext_deactivate_slots(st);
			if (verbose > 2)
				hbextdrive_log(5, __FUNCTION__, "C-FSM UNLOAD->UNLOAD: Call The slot FSM, possible umount");
			for (i = 0; i <= 5; i++)
				hbextdrive_slot_fsm(st, i);
			break;
		case 5:
			hbext_deactivate_slots(st);
			if (verbose > 2)
				hbextdrive_log(5, __FUNCTION__, "C-FSM UNLOAD->LOAD");
			for (i = 0; i <= 5; i++)
				hbextdrive_slot_fsm(st, i);
			break;
		}
		break;
	case 7:
		st->changer->play.speed = 4;
		break;
	case 8:
		st->changer->play.speed = -4;
		break;
	default:
		switch (st->changer->status) {
		case 5:
		case 6:
			hbext_deactivate_slots(st);
			break;
		}
		break;
	}
	st->changer->play.fsm = st->changer->status;
	return 0;
}

int hbextdrive_slot_fsm(struct hbext_state *st, int slot)
{
	int						ret = 0;
	struct hbext_dev		*dev = st->slot[slot];

	if (verbose > 2)
		hbextdrive_log(5, __FUNCTION__, "S-FSM: Current State=%s, FSM State=%s UniqueMediaId=%u",
			hbext_disc_state_name(dev->play.fsm), hbext_disc_state_name(dev->play.track), dev->play.state);
	switch (dev->play.track) {
	case 0:
	case 3:
		if (dev->play.fsm == 1 && dev->play.state != 0 && !dev->mounted) {
			if (verbose > 2)
				hbextdrive_log(5, __FUNCTION__, "S-FSM UNKNOWN/UNAVAILABLE->DISCIN:  Mount slot");
			hbext_dev_mount(dev);
			ret = 1;
		}
		break;
	case 1:
		switch (dev->play.fsm) {
		case 0:
		case 2:
			if (verbose > 2)
				hbextdrive_log(5, __FUNCTION__, "S-FSM DISCIN->EMPTY|UNKNOWN: Unmount Slot");
			if (dev->notify != NULL) {
				if (verbose > 4)
					hbextdrive_log(5, __FUNCTION__, "Sending notification on control point");
				hbext_control_notify(dev->notify);
			}
			hbext_dev_unmount(dev);
			ret = 1;
			break;
		case 3:
			if (verbose > 2)
				hbextdrive_log(5, __FUNCTION__, "S-FSM DISCIN->UNAVAILABLE(MOST UNLOCK): Inactivate slot");
			hbext_deactivate_slots(st);
			break;
		case 1:
			if (dev->play.state != 0 && !dev->mounted) {
				if (verbose > 2)
					hbextdrive_log(5, __FUNCTION__, "S-FSM DISCIN->DISCIN:  Mount slot");
				hbext_dev_mount(dev);
			} else if (dev->mounted && dev->play.pos == 0) {
				if (verbose > 2)
					hbextdrive_log(5, __FUNCTION__, "S-FSM DISCIN->DISCIN:  Media unreadable, unmount");
				hbext_dev_unmount(dev);
			}
			ret = 1;
			break;
		}
		break;
	case 2:
		switch (dev->play.fsm) {
		case 1:
			if (dev->play.state != 0) {
				if (verbose > 2)
					hbextdrive_log(5, __FUNCTION__, "S-FSM UNKNOWN/UNAVAILABLE->DISCIN:  Mount slot");
				hbext_dev_mount(dev);
				ret = 1;
			}
			break;
		case 2:
			if (verbose > 2)
				hbextdrive_log(5, __FUNCTION__, "S-FSM EMPTY->EMPTY: Do nothing");
			break;
		}
		break;
	default:
		if (verbose > 2)
			hbextdrive_log(5, __FUNCTION__, "S-FSM Unexpected State: Do nothing");
		break;
	}
	dev->play.track = dev->play.fsm;
	return ret;
}

const char *hbext_media_type_name(unsigned type)
{
	const char				*s;
	static const char		*names[] = {
		"UNKNOWN",
		"AUDIOCD",
		"VCD",
		"FS",
		"FS",
		"FS",
		"DVDAUDIO",
		"DVDAUDIO"
	};

	if (type <= 7)
		s = names[type];
	else
		s = "[ERROR]";
	return s;
}

int hbext_update_status(struct hbext_state *st)
{
	struct hbext_devstate	ds;

	if (hbext_dev_state((struct hbext_mnt *)st->changer, &ds) == 0) {
		if (verbose > 2)
			hbextdrive_log(5, "hbextdrive_update_changer_states", "Deck Status Changed to %s",
				hbext_deck_status_name(ds.state));
		st->changer->status = ds.state;
	}
	return 0;
}

int hbext_update_slots(struct hbext_state *st)
{
	struct hbext_devstate	ds;
	int						i;

	if (hbext_dev_state((struct hbext_mnt *)st->changer, &ds) != 0 && verbose > 0)
		hbextdrive_log(2, "hbextdrive_update_slot_states", "Error Geting Device State");
	for (i = 0; i <= 5; i++) {
		if (verbose > 2)
			hbextdrive_log(5, "hbextdrive_update_slot_states", "slot[%d]: state:%s id:%X",
				i, hbext_disc_state_name(ds.slotstate[i]), ds.slotid[i]);
		st->slot[i]->play.fsm = ds.slotstate[i];
		st->slot[i]->play.state = ds.slotid[i];
		st->slot[i]->play.pos = ds.slottype[i];
		strncpy(st->slot[i]->mediatype, hbext_media_type_name(ds.slottype[i]), 128);
		hbext_slot_label(st->changer, i, (char *)&st->slot[i]->play.speed, 128);
	}
	return 0;
}

int hbext_deactivate_slots(struct hbext_state *st)
{
	int						i;
	struct hbext_dev		*dev;
	struct iofs_node		*m;

	for (i = 0; i <= 5; i++) {
		dev = st->slot[i];
		if (dev->mounted && dev->status) {
			if (verbose > 2)
				hbextdrive_log(5, "hbextdrive_deactive_all_active_slots", " INACTIVATE Slot=%d", i);
			if ((m = mount_find(dev, 0)) != NULL) {
				if (verbose > 0)
					hbextdrive_log(5, "hbextdrive_deactive_all_active_slots", "Send Notification on slot=%d", i);
				notify(m);
			}
			dev->notified = 0;
		}
		dev->status = 0;
	}
	st->curslot = -1;
	hbext_state->changer->play.track = 0;
	hbext_state->changer->play.pos = 0;
	hbext_state->path[0] = 0;
	return 0;
}

int hbext_activate_slot(struct hbext_state *st)
{
	struct hbext_devstate	ds;
	int						active;
	int						found = 0;
	int						i;
	struct hbext_dev		*dev;
	struct iofs_node		*m;

	if (hbext_dev_state((struct hbext_mnt *)st->changer, &ds) != 0 && verbose > 0)
		hbextdrive_log(2, "hbextdrive_update_active_slot", "Error Geting Device State");
	for (i = 0; i <= 5; i++) {
		if (ds.slotstate[i] == 1) {
			found = 1;
			break;
		}
	}
	if (!found)
		return 0;
	if (hbext_active_slot(st->changer, &active) == -1)
		return -1;
	if (verbose > 0)
		hbextdrive_log(5, "hbextdrive_update_active_slot", "Current Active Slot=%d, Last Active Slot=%d",
			active, st->lastslot);
	st->mnt = (struct hbext_mnt *)st->slot[active];
	dev = st->slot[active];
	if (verbose > 2)
		hbextdrive_log(5, "hbextdrive_update_active_slot", "Active Slot Change to Slot %d Mounted=%s",
			active, dev->mounted ? "YES" : "NO");
	dev->status = 1;
	if (dev->mounted) {
		m = mount_find(dev, 0);
		if (verbose > 2)
			hbextdrive_log(5, "hbextdrive_update_active_slot", "fsMountPoint=%p", m);
		if (m != NULL) {
			if (verbose > 2)
				hbextdrive_log(5, "hbextdrive_update_active_slot", "Send Activation Notification on slot=%d", active);
			notify(m);
		}
	}
	st->lastmnt = st->mnt;
	st->lastslot = st->curslot;
	st->curslot = active;
	return 0;
}

static struct iofs_driver hbext_drvr = {
	"drvr", NULL, NULL, NULL, NULL, 0x3ac, hbextdrive_init
};

static struct iofs_size hbext_sizes[] = {
	{ "=Sglobals", 0x584 },
	{ "=Shier_dir", 0x10 },
	{ "=Spathnode", 0x14 },
	{ "=Scachenode", 0x38 },
	{ "=Sfsys", 0x30 },
	{ "=Sfsocb", 0x18 },
	{ "=Sfsinode", 0x46 },
	{ "=Sfsattr", 0xe8 },
	{ "=Sfsmount", 0x7f0 },
	{ "=Sblkfsattr", 0x190 },
	{ "=Sdriver", 0x44 },
	{ "=Sdevice", 0x3c },
	{ NULL, 0 }
};

extern struct iofs_fsys fsys_fsys;

struct iofs_module iofs_module = {
	"hbextdrive", 0x100, hbext_sizes, NULL, NULL, { NULL }, &hbext_drvr, &fsys_fsys
};

int hbext_dev_start(struct hbext_dev *dev)
{
	dev->readdir = hbextdrive_readdir;
	dev->stat = hbextdrive_stat;
	dev->op58 = hbextdrive_devctl;
	dev->info = hbextdrive_getinfo;
	dev->op64 = hbextdrive_timer;
	dev->readlink = hbextdrive_readlink;
	dev->read = hbextdrive_read;
	dev->write = hbextdrive_write;
	dev->notifyfn = hbextdrive_notify;
	return 0;
}
