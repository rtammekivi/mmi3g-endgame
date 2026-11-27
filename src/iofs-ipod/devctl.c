#include <errno.h>
#include <string.h>
#include <time.h>
#include "ipodfs.h"

__SRCVERSION("devctl.c $Rev$");

#define IOFS_DEFAULT			0x80000001

struct ipod_playinfo {
	unsigned				ntracks;
	unsigned				track;
	unsigned char			state;
	unsigned char			flags;
	unsigned				tracklen;
	unsigned				length;
	unsigned				mode;
};

int hier_nfiles(struct ipod_mount *mnt, struct iofs_dir *dir, int x);
unsigned ipod_menu_count(struct iofs_dir *dir);
int ipod_db_sync(struct iofs_dir *dir);
char *ipod_menu_name(struct ipod_mount *mnt, const char *item);
int ipod_menu_getname(struct iofs_dir *dir, int key, unsigned idx, char *buf, size_t size, int fmt);
int ipod_node_name(struct iofs_dir *node, int meta, char *buf, size_t size);
int ipod_request_timeout(struct ipod_dev *dev, unsigned cmd, void *pkt, int len, unsigned timeout);
int ipod_send_general(struct ipod_dev *dev, unsigned cmd, void *pkt, int len);
void ipod_play_state(struct ipod_mount *mnt, int stopped);
int ipod_play_status(struct ipod_mount *mnt);
int ipod_play_get(struct ipod_mount *mnt);
int ipod_play_ntracks(struct ipod_mount *mnt);
int ipod_play_track(struct ipod_mount *mnt);
int ipod_play_refresh(struct ipod_mount *mnt);
int ipod_play_shuffle(struct ipod_mount *mnt, unsigned char *shuffle);
int ipod_play_set_shuffle(struct ipod_mount *mnt, unsigned char shuffle);
int ipod_play_repeat(struct ipod_mount *mnt, unsigned char *repeat);
int ipod_play_set_repeat(struct ipod_mount *mnt, unsigned char repeat);
int ipod_play_notify(struct ipod_mount *mnt);
int ipod_play_set_track(struct ipod_mount *mnt, unsigned track);
int ipod_track_title(struct ipod_mount *mnt, int track, char *buf, size_t size);
int ipod_track_album(struct ipod_mount *mnt, int track, char *buf, size_t size);
int ipod_track_artist(struct ipod_mount *mnt, int track, char *buf, size_t size);
int ipod_track_date(struct ipod_mount *mnt, int track, int chapter, struct tm *tm);
int ipod_track_genre(struct ipod_mount *mnt, int track, int chapter, char *buf, int size);
int ipod_track_composer(struct ipod_mount *mnt, int track, int chapter, char *buf, int size);

int ipod_devctl(struct ipod_mount *mnt, void *ocb, struct iofs_dir *dir, void *attr, int dcmd, void *arg, int nbytes, int *ret)
{
	struct ipod_pkt			pkt;
	struct tm				tm;
	char					*p;
	size_t					size;
	struct ipod_dev			*dev;
	struct iofs_dir			*parent;
	int						play;
	void					*data;
	int						status, count, timeout, tries, track;
	unsigned				idx;

	dev = mnt->media->dev;
	data = arg;
	status = IOFS_DEFAULT;
	play = 0;
	switch (dcmd) {
	case 0x216:
		if ((count = hier_nfiles(mnt, dir, 0)) == -1)
			return errno;
		if (count < 0) {
			count = ipod_menu_count(dir);
			count = count > dir->first ? count - dir->first : 0;
			count += 2 + dir->nstatic;
		}
		if (count >= 0) {
			*ret = count;
			return 0;
		}
		return IOFS_DEFAULT;
	case 0x40010e64:
	case 0x40010e65:
	case 0x40010e66:
	case 0x40010e67:
	case 0x40010e68:
	case 0x40300e69:
		if (dev->flags & 0x10000000)
			play = 1;
		else {
			if (dir->parent == NULL)
				return EINVAL;
			if (dir->parent != NULL && dir->parent->attr == 4)
				play = 1;
			if (dir->attr == 2)
				play = 1;
		}
		break;
	case 0x40010e6c:
		if (dev->flags & 0x400)
			return ENOTSUP;
		if (dir->parent == NULL)
			break;
	case 0xe0a:
		if (dir->parent == NULL)
			return EINVAL;
		if (dir->parent->attr == 4) {
			play = 1;
			break;
		}
		if (dir->parent->category != 0 || dir->menu != NULL)
			break;
		return EINVAL;
	case 0x80040e0b:
		if (dir->attr == 4)
			play = 1;
		else
			return ENOTSUP;
		break;
	case 0xe0c:
	case 0xe0d:
	case 0xe0e:
	case 0xe0f:
	case 0x80040e10:
	case 0x80040e11:
	case 0x80010e14:
	case 0x80010e16:
	case 0x40010e13:
	case 0x40010e15:
	case 0x40180e12:
		if (dir->attr != 2 && !(dev->flags & 0x10000000))
			return ENOTSUP;
		play = 1;
		break;
	default:
		return IOFS_DEFAULT;
	}
	if (play) {
		if (!(mnt->pbflags & 0x100000)) {
			if ((unsigned)(systime_ns() >> 16) - mnt->play.time > 0xee6)
				ipod_play_state(mnt, 1);
		} else if (mnt->play.state == 1 && (unsigned)(systime_ns() >> 16) - mnt->play.time > 0x2cb4)
			mnt->pbflags &= ~0x11;
		if (dev->extver <= 0x104)
			mnt->pbflags &= ~0x10;
	}
	switch (dcmd) {
	case 0x80040e0b:
		if (!play)
			break;
		if ((status = ipod_play_set_track(mnt, *(unsigned *)data)) != 0)
			ipod_play_notify(mnt);
		break;
	case 0xe0a:
		if (play) {
			if ((status = ipod_play_set_track(mnt, dir->index)) != 0)
				ipod_play_notify(mnt);
			break;
		}
		ipod_play_notify(mnt);
		if (dir->category == 0)
			idx = dir->index - dir->parent->nstatic;
		else
			idx = -1;
		ipod_db_sync(dir);
		timeout = ipod_menu_count(dir) * 3;
		ipod_play_state(mnt, 1);
		mnt->play.state = 1;
		if (dir->parent->dflags & 2) {
			pkt.data[0] = dir->parent->category;
			UNALIGNED_PUT32(&pkt.data[1], IPOD_BE32(idx));
			status = ipod_request_timeout(dev, 0x40017, &pkt, sizeof(pkt), timeout);
		} else {
			UNALIGNED_PUT32(&pkt.data[0], IPOD_BE32(idx));
			status = ipod_request_timeout(dev, 0x40028, &pkt, sizeof(pkt), timeout);
		}
		if (status == 0)
			mnt->pbflags |= 1;
		break;
	case 0xe0c:
		switch (ipod_play_get(mnt)) {
		case 1:
			tries = 3;
			do {
				pkt.data[0] = dev->extver > 0x10c ? 11 : 1;
				if ((status = ipod_send_general(dev, 0x40029, &pkt, sizeof(pkt))) == 0)
					mnt->play.state = 2;
				if (dev->extver > 0x10c)
					break;
			} while (status == 0 && ipod_play_status(mnt) == 1 && --tries != 0);
			if (tries == 0)
				status = EAGAIN;
			break;
		case 2:
			status = 0;
			break;
		default:
			status = EINVAL;
			break;
		}
		break;
	case 0xe0d:
		switch (ipod_play_get(mnt)) { /* A */
		case 2:
			tries = 3;
			do {
				pkt.data[0] = dev->extver > 0x10c ? 10 : 1;
				if ((status = ipod_send_general(dev, 0x40029, &pkt, sizeof(pkt))) == 0)
					mnt->play.state = 1;
				if (dev->extver > 0x10c)
					break;
			} while (status == 0 && ipod_play_status(mnt) == 2 && --tries != 0);
			if (tries == 0)
				status = EAGAIN;
			break;
		case 1:
			status = 0;
			break;
		default:
			status = EINVAL;
			break;
		}
		break;
	case 0xe0e:
		pkt.data[0] = 3;
		ipod_play_state(mnt, 0);
		status = ipod_send_general(dev, 0x40029, &pkt, sizeof(pkt));
		break;
	case 0xe0f:
		pkt.data[0] = 4;
		ipod_play_state(mnt, 0);
		status = ipod_send_general(dev, 0x40029, &pkt, sizeof(pkt));
		break;
	case 0x80040e10:
		if (*(unsigned *)data == 1)
			pkt.data[0] = 7;
		else if (*(unsigned *)data > 1)
			pkt.data[0] = 5;
		else {
			status = EINVAL;
			break;
		}
		mnt->pbflags &= ~0x2000010;
		if (*(unsigned *)data == 1)
			mnt->pbflags &= ~0x1000000;
		else
			mnt->pbflags |= 0x1000000;
		if ((status = ipod_send_general(dev, 0x40029, &pkt, sizeof(pkt))) == 0)
			mnt->pbflags |= 0x10;
		break;
	case 0x80040e11:
		if (*(unsigned *)data == 0) {
			status = EINVAL;
			break;
		}
		pkt.data[0] = 6;
		mnt->pbflags = (mnt->pbflags & ~0x1000010) | 0x2000000;
		if ((status = ipod_send_general(dev, 0x40029, &pkt, sizeof(pkt))) == 0)
			mnt->pbflags |= 0x10;
		break;
	case 0x40180e12: {

		memset(data, 0, nbytes);
		if ((status = ipod_play_refresh(mnt)) != 0) {
			if (status != EINVAL || ipod_play_get(mnt) != 0)
				break;
			status = 0;
		}
		switch (ipod_play_get(mnt)) {
		case 1:
			((struct ipod_playinfo *)data)->state = 1;
			break;
		case 2:
			((struct ipod_playinfo *)data)->state = 2;
			break;
		case -1:
			status = errno;
		default:
			ipod_play_notify(mnt);
			((struct ipod_playinfo *)data)->state = 0;
			break;
		}
		((struct ipod_playinfo *)data)->ntracks = ipod_play_ntracks(mnt);
		((struct ipod_playinfo *)data)->track = ipod_play_track(mnt);
		((struct ipod_playinfo *)data)->tracklen = mnt->play.tracklen;
		((struct ipod_playinfo *)data)->length = mnt->play.length;
		((struct ipod_playinfo *)data)->mode = 1;
		if (mnt->pbflags & 0x1000000) {
			((struct ipod_playinfo *)data)->flags |= 1;
			((struct ipod_playinfo *)data)->mode = 2;
		}
		if (mnt->pbflags & 0x2000000) {
			((struct ipod_playinfo *)data)->flags |= 2;
			((struct ipod_playinfo *)data)->mode = 2;
		}
		break;
	}
	case 0x40010e13:
		status = ipod_play_shuffle(mnt, data);
		break;
	case 0x80010e14:
		status = ipod_play_set_shuffle(mnt, *(unsigned char *)data);
		break;
	case 0x40010e15:
		status = ipod_play_repeat(mnt, data);
		break;
	case 0x80010e16:
		status = ipod_play_set_repeat(mnt, *(unsigned char *)data);
		break;
	case 0x40300e69:
		status = ENOTSUP;
		if (!play)
			break;
		track = ipod_play_track(mnt);
		if (dir->parent != NULL && dir->parent->attr == 4)
			track = dir->index;
		if ((status = ipod_track_date(mnt, track, 0, &tm)) == 0) {
			unsigned char			*d = data;

			*(unsigned short *)d = tm.tm_year + 1900;
			d += 2;
			*d++ = tm.tm_sec;
			*d++ = tm.tm_min;
			*d++ = tm.tm_hour;
			*d++ = tm.tm_mday;
			*d++ = tm.tm_mon + 1;
			*d = tm.tm_wday;
			((unsigned char *)data)[8] = status;
		}
		*ret = 8;
		break;
	case 0x40010e6c:
		status = 0;
		if (play) {
			track = ipod_play_track(mnt);
			if (dir->parent->attr == 4)
				track = dir->index;
			if ((*ret = ipod_track_title(mnt, track, data, nbytes)) == -1)
				status = errno;
			break;
		}
		if ((parent = dir->parent) == NULL) {
			*ret = 0;
			((char *)data)[*ret] = 0;
			break;
		}
		if (dir->menu != NULL && dir->index < parent->nstatic) {
			size = nbytes;
			p = data;
			*ret = straddstr(ipod_menu_name(mnt, dir->menu), 0, &p, &size);
		} else if ((*ret = ipod_menu_getname(parent, dir->attr, dir->index - parent->nstatic, data, nbytes, 0)) == -1)
			status = errno;
		break;
	case 0x40010e64:
		status = 0;
		if (play) {
			track = ipod_play_track(mnt);
			if (dir->parent != NULL && dir->parent->attr == 4)
				track = dir->index;
			if ((*ret = ipod_track_title(mnt, track, data, nbytes)) == -1)
				status = errno;
		} else if ((*ret = ipod_node_name(dir, 5, data, nbytes)) == -1)
			status = errno;
		break;
	case 0x40010e65:
		status = 0;
		if (play) {
			track = ipod_play_track(mnt);
			if (dir->parent != NULL && dir->parent->attr == 4)
				track = dir->index;
			if ((*ret = ipod_track_album(mnt, track, data, nbytes)) == -1)
				status = errno;
		} else if ((*ret = ipod_node_name(dir, 3, data, nbytes)) == -1)
			status = errno;
		break;
	case 0x40010e66:
		status = 0;
		if (play) {
			track = ipod_play_track(mnt);
			if (dir->parent != NULL && dir->parent->attr == 4)
				track = dir->index;
			if ((*ret = ipod_track_artist(mnt, track, data, nbytes)) == -1)
				status = errno;
		} else if ((*ret = ipod_node_name(dir, 2, data, nbytes)) == -1)
			status = errno;
		break;
	case 0x40010e67:
		status = 0;
		if (play) {
			track = ipod_play_track(mnt);
			if (dir->parent != NULL && dir->parent->attr == 4)
				track = dir->index;
			if ((*ret = ipod_track_genre(mnt, track, mnt->play.chapter, data, nbytes)) == -1) {
				if (dev->flags & 0x10000000) {
					*ret = 0;
					((char *)data)[*ret] = 0;
				} else
					status = errno;
			}
		} else if ((*ret = ipod_node_name(dir, 4, data, nbytes)) == -1)
			status = errno;
		break;
	case 0x40010e68:
		status = 0;
		if (play) {
			track = ipod_play_track(mnt);
			if (dir->parent != NULL && dir->parent->attr == 4)
				track = dir->index;
			if ((*ret = ipod_track_composer(mnt, track, mnt->play.chapter, data, nbytes)) == -1) {
				if (dev->flags & 0x10000000) {
					*ret = 0;
					((char *)data)[*ret] = 0;
				} else
					status = errno;
			}
		} else if ((*ret = ipod_node_name(dir, 6, data, nbytes)) == -1)
			status = errno;
		break;
	}
	return status;
}
