#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <sys/stat.h>
#include "ipodfs.h"

__SRCVERSION("ipod.c $Rev$");

int acp_devno(struct ipod_acp *acp, void *arg, unsigned *options, unsigned *devno);
int acp_cert(struct ipod_dev *dev, struct ipod_pkt *pkt, const unsigned char *data, int len);
int acp_cert_ack(struct ipod_dev *dev, struct ipod_pkt *pkt, int status, const unsigned char *data, int len);
int acp_challenge(struct ipod_dev *dev, struct ipod_pkt *pkt, const unsigned char *data, int len);
int acp_status(struct ipod_dev *dev, struct ipod_pkt *pkt, const unsigned char *data, int len);
int ipod_mount_identify(struct ipod_mount *mnt);
int ipod_mount_event(struct ipod_mount *mnt);
void ipod_mount_notify(struct ipod_mount *mnt);
void ipod_play_state(struct ipod_mount *mnt, int stopped);
static int ipod_play_caps(struct ipod_mount *mnt);
int ipod_connect(struct ipod_dev *dev);

int ipod_string(struct ipod_mount *mnt, int id, char *str, size_t len)
{
	char					*p, *next;
	unsigned short			size;
	int						get;

	get = 0;
	if (id < 0) {
		id = -id;
		get = 1;
	}
	for (next = mnt->strings, p = next; (size = *(unsigned short *)p) != 0; p = next) {
		next = p + (size + 1 & ~1);
		p += 2;
		if (id == *p++) {
			if (get)
				return straddstr(p, next[-1] != 0 ? size - 3 : size - 4, &str, &len);
			*--p = -1;
		}
	}
	if (get)
		goto fail;
	if (len == 0)
		len = strlen(str);
	size = len + 4 & ~1;
	if (size >= sizeof(mnt->strings) - 3 - (next - mnt->strings)) {
fail:
		return -1;
	}
	*(unsigned short *)next = size;
	next[2] = id;
	strncpy(next + 3, str, len);
	*(unsigned short *)(next + size) = 0;
	return len;
}

int ipod_string_clear(struct ipod_mount *mnt)
{
	*(unsigned short *)mnt->strings = 0;
	return 0;
}

int ipod_identify(struct ipod_dev *dev)
{
	struct ipod_pkt			pkt;
	unsigned				lingoes, options, devid;

	if (dev->genver <= 0x100) {
		dev->lingoes = 0x10;
		pkt.data[0] = 4;
		return ipod_send_general(dev, 0x01, &pkt, 1);
	}
	lingoes = 0x11;
	if (dev->flags & IPOD_DISPLAY)
		lingoes |= 0x08;
	if (dev->flags & IPOD_DIGAUDIO)
		lingoes |= 0x400;
	options = 0;
	if (!(dev->flags & IPOD_AUTH) || acp_devno(dev->driver->acp, &lingoes, &options, &devid) != 0) {
		if (dev->flags & IPOD_GENERALONLY)
			lingoes &= 0x01;
		else
			lingoes &= 0x3f;
		options &= ~0x03;
		devid = 0;
		dev->flags &= ~(IPOD_AUTH | IPOD_DIGAUDIO);
	}
	dev->lingoes = lingoes;
	UNALIGNED_PUT32(&pkt.data[0], IPOD_BE32(lingoes));
	UNALIGNED_PUT32(&pkt.data[4], IPOD_BE32(options));
	UNALIGNED_PUT32(&pkt.data[8], IPOD_BE32(devid));
	return ipod_send_general(dev, 0x13, &pkt, sizeof(pkt));
}

void ipod_general(struct ipod_dev *dev, struct ipod_mount *mnt, unsigned cmd, unsigned char *data, int len)
{
	struct ipod_pkt			pkt;
	struct ipod_play		*play;
	unsigned				i;

	switch (cmd) {
	case 0x00:
		if ((mnt != NULL ? ipod_mount_identify(mnt) : ipod_identify(dev)) != 0) {
			dev->flags |= IPOD_CHANGED;
			device_verify(dev);
		}
		break;
	case 0x27:
		if (data[0] == 0) {
			UNALIGNED_PUT32(&pkt.data[0], 0);
			pkt.data[4] = 1;
			ipod_send_general(dev, 0x28, &pkt, 5);
		}
		break;
	case 0x14:
		acp_cert(dev, &pkt, data, len);
		break;
	case 0x02:
		if (data[1] == 0x15)
			acp_cert_ack(dev, &pkt, data[0], data, len);
		break;
	case 0x16:
		acp_cert_ack(dev, &pkt, -1, data, len);
		break;
	case 0x17:
		acp_challenge(dev, &pkt, data, len);
		break;
	case 0x19:
		acp_status(dev, &pkt, data, len);
		break;
	case 0x23:
		if (dev->flags & IPOD_EXTPWR)
			data[0]++;
		switch (data[0]) {
		case 0:
			break;
		case 1:
		case 2:
		case 3:
			dev->flags |= IPOD_SLEEP;
			break;
		case 4:
			dev->flags &= ~IPOD_SLEEP;
			break;
		}
		dev->flags |= IPOD_CHANGED;
		device_verify(dev);
		break;
	case 0xa0002:
		if (dev->nrates != 0) {
			for (i = 0; i < dev->nrates; i++)
				UNALIGNED_PUT32(&pkt.data[i * 4], IPOD_BE32(dev->rates[i]));
			if (ipod_send_general(dev, 0xa0003, &pkt, dev->nrates * 4) != 0)
				dev->flags &= ~IPOD_DIGAUDIO;
		}
		break;
	case 0xa0004:
		mnt->audio.rate = IPOD_BE32(UNALIGNED_RET32(&data[0]));
		mnt->audio.gain = IPOD_BE32(UNALIGNED_RET32(&data[4]));
		mnt->audio.volume = IPOD_BE32(UNALIGNED_RET32(&data[8]));
		pkt.data[0] = 0;
		pkt.data[1] = 4;
		ipod_send_general(dev, 0xa0000, &pkt, 2);
		break;
	case 0x40027:
		if (mnt == NULL)
			break;
		ipod_mount_event(mnt);
		mnt->play.time = systime_ns() >> 16;
		if (mnt->play.state == 0 || mnt->play.state == 2)
			mnt->pbflags &= ~0x11;
		switch (data[0]) {
		case 0:
			ipod_play_state(mnt, 1);
			mnt->play.state = 0;
			mnt->pbflags |= 0x01;
			break;
		case 1:
			ipod_play_state(mnt, 0);
			mnt->play.pos = IPOD_BE32(UNALIGNED_RET32(&data[1]));
			break;
		case 2:
			mnt->pbflags = mnt->pbflags & ~0x01000000 | 0x10;
			break;
		case 3:
			mnt->pbflags = mnt->pbflags & ~0x02000000 | 0x10;
			break;
		case 4:
			mnt->play.length = IPOD_BE32(UNALIGNED_RET32(&data[1]));
			break;
		case 5:
			play = &mnt->play;
			play->chapter = IPOD_BE32(UNALIGNED_RET32(&data[1]));
			play->chapter_pos = -1;
			play->chapter_len = 0;
			break;
		}
		break;
	}
}

struct ipod_lingover {
	int						lingo;
	unsigned short			*ver;
};

static int ipod_lingo_rsp(void *arg, int status, unsigned char *data, int len)
{
	struct ipod_lingover	*lv = arg;

	if (status == -1) {
		if (data[0] == lv->lingo) {
			*lv->ver = IPOD_BE16(UNALIGNED_RET16(&data[1]));
			return 0;
		}
		return EAGAIN;
	} else if (status == 6) {
		return EAGAIN;
	} else if (status == 7) {
		return 0x137;
	}
	return EINVAL;
}

static int ipod_lingo_version(struct ipod_dev *dev, struct ipod_pkt *pkt, int lingo, unsigned short *ver)
{
	struct ipod_lingover	lv;

	lv.lingo = lingo;
	lv.ver = ver;
	pkt->data[0] = lingo;
	return ipod_command(dev, 0x0f, pkt, 1, 0x10, ipod_lingo_rsp, &lv);
}

int ipod_connect(struct ipod_dev *dev)
{
	struct ipod_pkt			pkt;
	unsigned char			buf[16];
	unsigned short			ver;
	int						n, err;

	if (dev->flags & 0x3000)
		dev->flags |= IPOD_DISPLAY;
	if (dev->driver->acp != NULL) {
		dev->flags |= IPOD_AUTH;
		if (dev->nrates != 0)
			dev->flags |= IPOD_DIGAUDIO;
	}
	if (dev->genver > 0x100 || !(dev->flags & 0x01)) {
		ver = dev->genver;
		if (ver <= 0x100)
			dev->genver = 0x101;
		dev->flags |= IPOD_SLEEP;
		n = 3;
		do {
			switch (err = ipod_identify(dev)) {
			case 0:
				dev->flags |= 0x04;
				if (ver <= 0x100)
					ver = 0x101;
				if (dev->extver <= 0x104)
					dev->extver = 0x105;
				goto done;
			case ETIMEDOUT:
				delay(100);
				n--;
				break;
			case EINVAL:
				if (dev->extver <= 0x104)
					dev->extver = 0x105;
				if (dev->flags & IPOD_DIGAUDIO)
					dev->flags &= ~IPOD_DIGAUDIO;
				else if (dev->flags & IPOD_AUTH)
					dev->flags &= ~IPOD_AUTH;
				else if (dev->flags & IPOD_DISPLAY)
					dev->flags &= ~IPOD_DISPLAY;
				else
					goto done;
				break;
			default:
				dev->genver = ver;
				return err;
			}
		} while (n != 0);
done:
		dev->genver = ver;
	}
	if (!(dev->flags & 0x04)) {
		if (dev->genver > 0x100)
			return ETIMEDOUT;
		for (n = 1; n >= 0; n--) {
			if ((err = ipod_identify(dev)) != 0)
				return err;
			if ((err = ipod_query(dev, 0x40012, buf, 16)) != ETIMEDOUT) {
				if (err != 0)
					return err;
				dev->extver = IPOD_BE16(UNALIGNED_RET16(buf));
				dev->flags |= 0x02;
				if (dev->extver > 0x104) {
					if (dev->genver <= 0x100) {
						if ((err = ipod_lingo_version(dev, &pkt, 0, &dev->genver)) != 0)
							return err;
						dev->flags |= 0x01;
						if (dev->genver <= 0x100)
							dev->flags |= 0x04;
					}
				} else {
					dev->flags |= 0x04;
				}
				break;
			}
			delay(100);
		}
	}
	if (!(dev->flags & 0x04)) {
		if (dev->genver <= 0x100)
			return ETIMEDOUT;
		delay(100);
		ipod_command(dev, 0, NULL, 0, 0, NULL, NULL);
		return ipod_connect(dev);
	}
	if (dev->genver > 0xff) {
		if (!(dev->flags & 0x01)) {
			if ((err = ipod_lingo_version(dev, &pkt, 0, &dev->genver)) != 0)
				return err;
			dev->flags |= 0x01;
		}
		if (!(dev->flags & 0x02)) {
			if ((err = ipod_lingo_version(dev, &pkt, 4, &dev->extver)) != 0)
				return err;
			dev->flags |= 0x02;
		}
		ipod_lingo_version(dev, &pkt, 3, &dev->dispver);
	}
	if (dev->extver > 0x109)
		ipod_lingo_version(dev, &pkt, 10, &dev->audver);
	if (dev->genver > 0x104) {
		if (ipod_request(dev, 0x24, &pkt, sizeof(pkt), buf, 16) == 0)
			dev->options = IPOD_BE64(UNALIGNED_RET64(buf));
		if (dev->options & 0x02) {
			pkt.data[0] = 3;
			pkt.data[1] = 1;
			pkt.data[2] = 1;
			ipod_send_general(dev, 0x2b, &pkt, sizeof(pkt));
		}
	}
	n = 0;
	if (dev->dispver > 0xff && (dev->flags & 0x3000)) {
		dev->flags |= IPOD_DISPLAY;
		if (!(dev->lingoes & 0x08))
			n = 1;
	}
	if (dev->audver > 0x100 && dev->nrates != 0) {
		dev->flags |= IPOD_DIGAUDIO;
		if (!(dev->lingoes & 0x400))
			n = 1;
	}
	if (n && (err = ipod_identify(dev)) != 0)
		return err;
	n = 0;
	if (dev->lingoes & 0x08) {
		if (dev->flags & 0x1000) {
			UNALIGNED_PUT32(&pkt.data[0], 0);
			pkt.data[4] = dev->flags >> 26 & 1;
			if (ipod_send_general(dev, 0x30003, &pkt, sizeof(pkt)) == 0)
				n |= 0x1000;
		}
		if ((dev->flags & 0x2000) && dev->dispver > 0x101) {
			pkt.data[0] = dev->flags >> 14 & 1;
			pkt.data[1] = dev->flags >> 27 & 1;
			if (ipod_send_general(dev, 0x3001e, &pkt, sizeof(pkt)) == 0)
				n |= 0x2000;
		}
	} else {
		dev->flags &= ~IPOD_DISPLAY;
	}
	dev->flags = dev->flags & ~0x3000 | n;
	if (!(dev->lingoes & 0x400))
		dev->flags &= ~IPOD_DIGAUDIO;
	if (dev->genver > 0x100 && (dev->lingoes & 0x10)) {
		if ((err = ipod_simple(dev, 5)) != 0)
			return err;
	}
	return 0;
}

void ipod_play_state(struct ipod_mount *mnt, int stopped)
{
	if (stopped) {
		mnt->pbflags &= ~0x11;
		mnt->play.ntracks = 0;
	}
	mnt->play.nchapters = -1;
	mnt->play.caps = -1;
	mnt->play.pos = -1;
	mnt->play.tracklen = -1;
	mnt->play.length = 0;
	mnt->play.chapter = -1;
	mnt->play.chapter_pos = -1;
	mnt->play.chapter_len = 0;
	ipod_string_clear(mnt);
}

int ipod_play_status(struct ipod_mount *mnt)
{
	unsigned char			buf[32];
	int						err;

	if ((err = ipod_query(mnt->media->dev, 0x4001c, buf, sizeof(buf))) != 0) {
		errno = err;
		return -1;
	}
	mnt->play.tracklen = IPOD_BE32(UNALIGNED_RET32(&buf[0]));
	mnt->play.length = IPOD_BE32(UNALIGNED_RET32(&buf[4]));
	mnt->play.state = buf[8];
	mnt->pbflags |= 0x01;
	return mnt->play.state;
}

int ipod_play_get(struct ipod_mount *mnt)
{
	if (!(mnt->pbflags & 0x01)) {
		ipod_play_state(mnt, 1);
		return ipod_play_status(mnt);
	}
	return mnt->play.state;
}

static int ipod_play_check(struct ipod_mount *mnt)
{
	switch (ipod_play_get(mnt)) {
	case -1:
		break;
	case 1:
	case 2:
		return 0;
	default:
		errno = EINVAL;
		break;
	}
	return errno;
}

int ipod_play_ntracks(struct ipod_mount *mnt)
{
	struct ipod_dev			*dev;
	unsigned char			buf[32];
	int						err;

	dev = mnt->media->dev;
	if (mnt->play.ntracks == 0) {
		if (ipod_play_check(mnt) != 0)
			return -1;
		if ((err = ipod_query(dev, 0x40035, buf, sizeof(buf))) != 0) {
			errno = err;
			return -1;
		}
		mnt->play.ntracks = IPOD_BE32(UNALIGNED_RET32(&buf[0]));
		if (mnt->play.ntracks < 0)
			printf("*** INVALID STATE ipod_playing_tracks(n=%d)\n", mnt->play.ntracks);
	}
	return mnt->play.ntracks;
}

int ipod_play_track(struct ipod_mount *mnt)
{
	struct ipod_dev			*dev;
	unsigned char			buf[32];
	int						err;

	dev = mnt->media->dev;
	if (mnt->play.pos == -1) {
		if (ipod_play_check(mnt) != 0)
			return -1;
		if ((err = ipod_query(dev, 0x4001e, buf, sizeof(buf))) != 0) {
			errno = err;
			return -1;
		}
		if (mnt->play.pos == -1) {
			if ((mnt->play.pos = IPOD_BE32(UNALIGNED_RET32(&buf[0]))) == -1)
				errno = EINVAL;
		}
	}
	return mnt->play.pos;
}

static int ipod_play_chapters(struct ipod_mount *mnt)
{
	struct ipod_dev			*dev;
	unsigned char			buf[32];
	int						err;

	dev = mnt->media->dev;
	if (mnt->play.nchapters == -1) {
		if (ipod_play_check(mnt) != 0)
			return -1;
		if (dev->extver <= 0x105) {
			mnt->play.nchapters = 0;
			mnt->play.caps = 0;
			mnt->play.chapter = -1;
		} else {
			if ((err = ipod_query(dev, 0x40002, buf, sizeof(buf))) != 0) {
				errno = err;
				return -1;
			}
			if (mnt->play.chapter == -1)
				mnt->play.chapter = IPOD_BE32(UNALIGNED_RET32(&buf[0]));
			mnt->play.nchapters = IPOD_BE16(UNALIGNED_RET16(&buf[4]));
			if (dev->extver <= 0x107)
				mnt->play.caps = mnt->play.chapter != -1 ? 2 : 0;
		}
		if (mnt->play.chapter == -1) {
			if (mnt->play.nchapters != 0) {
				errno = EIO;
				mnt->play.nchapters = -1;
				return -1;
			}
			mnt->play.chapter_pos = 0;
			mnt->play.chapter_len = 0;
		}
	}
	return mnt->play.nchapters;
}

static int ipod_play_chapter(struct ipod_mount *mnt)
{
	if (ipod_play_chapters(mnt) == -1)
		return -1;
	return mnt->play.chapter;
}

static int ipod_play_chapter_info(struct ipod_mount *mnt, int track, int chapter, int *pos, int *len)
{
	struct ipod_dev			*dev;
	unsigned char			buf[32];
	struct ipod_pkt			pkt;
	int						err;

	dev = mnt->media->dev;
	if (ipod_play_track(mnt) == -1)
		return errno;
	if (track != mnt->play.pos)
		return EINVAL;
	if (chapter == -1) {
		*len = 0;
		*pos = 0;
		return 0;
	}
	if (chapter == ipod_play_chapter(mnt) && mnt->play.chapter_pos != -1) {
		*pos = mnt->play.chapter_pos;
		*len = mnt->play.chapter_len;
		return 0;
	}
	UNALIGNED_PUT32(&pkt.data[0], IPOD_BE32(chapter));
	if ((err = ipod_request(dev, 0x40005, &pkt, sizeof(pkt), buf, sizeof(buf))) != 0)
		return err;
	*pos = IPOD_BE32(UNALIGNED_RET32(&buf[0]));
	*len = IPOD_BE16(UNALIGNED_RET16(&buf[4]));
	if (chapter == mnt->play.chapter) {
		mnt->play.chapter_pos = *pos;
		mnt->play.chapter_len = *len;
	}
	return 0;
}

int ipod_play_refresh(struct ipod_mount *mnt)
{
	unsigned char			buf[32];
	int						err;

	if (ipod_play_track(mnt) == -1)
		return errno;
	if (mnt->play.tracklen == -1) {
		if ((err = ipod_query(mnt->media->dev, 0x4001c, buf, sizeof(buf))) != 0)
			return err;
		mnt->play.tracklen = IPOD_BE32(UNALIGNED_RET32(&buf[0]));
		mnt->play.length = IPOD_BE32(UNALIGNED_RET32(&buf[4]));
		mnt->play.state = buf[8];
		mnt->pbflags |= 0x01;
	}
	return 0;
}

static int ipod_play_refresh_chapter(struct ipod_mount *mnt)
{
	int						caps, pos, len;

	if ((caps = ipod_play_caps(mnt)) == -1)
		return errno;
	if (caps & 0x02)
		ipod_play_chapter_info(mnt, mnt->play.pos, mnt->play.chapter, &pos, &len);
	return 0;
}

static int ipod_play_update(struct ipod_mount *mnt)
{
	if (ipod_play_refresh_chapter(mnt) == -1)
		return -1;
	if (ipod_play_refresh(mnt) == -1)
		return -1;
	return 0;
}

int ipod_play_shuffle(struct ipod_mount *mnt, unsigned char *shuffle)
{
	struct ipod_dev			*dev;
	unsigned char			buf[32];
	int						err;

	dev = mnt->media->dev;
	if (!(mnt->pbflags & 0x02)) {
		if ((err = ipod_query(dev, 0x4002c, buf, sizeof(buf))) != 0)
			return err;
		mnt->play.shuffle = buf[0];
		mnt->pbflags |= 0x02;
	}
	*shuffle = mnt->play.shuffle;
	return 0;
}

int ipod_play_set_shuffle(struct ipod_mount *mnt, unsigned char shuffle)
{
	struct ipod_dev			*dev;
	struct ipod_pkt			pkt;
	int						err;

	dev = mnt->media->dev;
	if (!(mnt->pbflags & 0x02) || shuffle != mnt->play.shuffle) {
		pkt.data[0] = shuffle;
		pkt.data[1] = dev->flags >> 24 & 1;
		if ((err = ipod_send_general(dev, 0x4002e, &pkt, dev->extver > 0x106 ? 2 : 1)) != 0)
			return err;
		mnt->play.shuffle = shuffle;
		mnt->pbflags |= 0x02;
		mnt->play.pos = -1;
	}
	return 0;
}

int ipod_play_repeat(struct ipod_mount *mnt, unsigned char *repeat)
{
	struct ipod_dev			*dev;
	unsigned char			buf[32];
	int						err;

	dev = mnt->media->dev;
	if (!(mnt->pbflags & 0x04)) {
		if ((err = ipod_query(dev, 0x4002f, buf, sizeof(buf))) != 0)
			return err;
		mnt->play.repeat = buf[0];
		mnt->pbflags |= 0x04;
	}
	*repeat = mnt->play.repeat;
	return 0;
}

int ipod_play_set_repeat(struct ipod_mount *mnt, unsigned char repeat)
{
	struct ipod_dev			*dev;
	struct ipod_pkt			pkt;
	int						err;

	dev = mnt->media->dev;
	if (!(mnt->pbflags & 0x04) || repeat != mnt->play.repeat) {
		pkt.data[0] = repeat;
		pkt.data[1] = dev->flags >> 25 & 1;
		if ((err = ipod_send_general(dev, 0x40031, &pkt, dev->extver > 0x106 ? 2 : 1)) != 0)
			return err;
		mnt->play.repeat = repeat;
		mnt->pbflags |= 0x04;
	}
	return 0;
}

static int ipod_display_limits(void *arg, int status, unsigned char *data, int len)
{
	struct ipod_mount		*mnt = arg;
	struct ipod_limit		limit;
	unsigned				i;

	if (status != -1)
		return EINVAL;
	while (len > 4) {
		limit.width = IPOD_BE16(UNALIGNED_RET16(&data[0]));
		limit.height = IPOD_BE16(UNALIGNED_RET16(&data[2]));
		limit.format = data[4];
		data += 5;
		len -= 5;
		if (mnt->disp.nlimits > 7) {
			fs_log("IPOD", 5, "Too many display limits, ignoring %d,%d,%d", limit.format, limit.width, limit.height);
			continue;
		}
		for (i = 0; i < mnt->disp.nlimits; i++) {
			if (limit.format == mnt->disp.limits[i].format || (limit.format != 1 && mnt->disp.limits[i].format != 1)) {
				if (limit.width == mnt->disp.limits[i].width) {
					if (limit.height > mnt->disp.limits[i].height)
						break;
				} else if (limit.height > mnt->disp.limits[i].height)
					break;
			} else if (limit.format != 1)
				break;
		}
		memmove(&mnt->disp.limits[i] + 1, &mnt->disp.limits[i], (mnt->disp.nlimits - i) * sizeof(limit));
		mnt->disp.limits[i] = limit;
		mnt->disp.nlimits++;
	}
	return 0;
}

int ipod_display_get_limits(struct ipod_mount *mnt)
{
	struct ipod_dev			*dev;
	struct ipod_pkt			pkt;

	dev = mnt->media->dev;
	if (mnt->disp.nlimits == 0 && (dev->lingoes & 0x10)) {
		if (dev->extver > 0x108)
			ipod_command(dev, 0x40039, &pkt, 0, 0x4003a, ipod_display_limits, mnt);
		if (dev->extver > 0x100)
			ipod_command(dev, 0x40033, &pkt, 0, 0x40034, ipod_display_limits, mnt);
	}
	return mnt->disp.nlimits;
}

static int ipod_display_send(struct ipod_mount *mnt, int format, struct ipod_imghdr *img)
{
	struct ipod_dev			*dev;
	struct ipod_pkt			pkt;
	unsigned				n, chunk;
	int						err;

	dev = mnt->media->dev;
	UNALIGNED_PUT16(&pkt.data[0], IPOD_BE16(mnt->disp.block));
	n = 2;
	if (img != NULL) {
		pkt.data[2] = format;
		UNALIGNED_PUT16(&pkt.data[3], IPOD_BE16(img->width));
		UNALIGNED_PUT16(&pkt.data[5], IPOD_BE16(img->height));
		UNALIGNED_PUT32(&pkt.data[7], IPOD_BE32(img->stride));
		n = 11;
	}
	chunk = min(mnt->disp.remain, 500 - n);
	if (fread(&pkt.data[n], chunk, 1, mnt->disp.fp) != 1)
		return EIO;
	n += chunk;
	if ((err = ipod_send_general(dev, 0x40032, &pkt, n)) != 0)
		return err;
	mnt->disp.remain -= chunk;
	mnt->disp.block++;
	return mnt->disp.remain ? EAGAIN : 0;
}

static int ipod_image_open(struct ipod_mount *mnt, const char *path, struct ipod_image *img)
{
	struct stat				st;
	struct ipod_imghdr		*hdr;

	if (img->state != 0)
		return img->fp == NULL ? 2 : 0;
	img->state = 1;
	if (path == NULL)
		return 2;
	if ((img->fp = fopen(path, "rb")) == NULL)
		return errno;
	hdr = &img->hdr;
	if (fread(hdr, sizeof(*hdr), 1, img->fp) == 1) {
		img->hdr.width = ENDIAN_LE16(img->hdr.width);
		img->hdr.height = ENDIAN_LE16(img->hdr.height);
		img->hdr.stride = ENDIAN_LE32(img->hdr.stride);
		img->size = img->hdr.height * img->hdr.stride + 8;
		if (fstat(fileno(img->fp), &st) != -1 && st.st_size >= img->size)
			return 0;
	}
	fclose(img->fp);
	img->fp = NULL;
	return 2;
}

static struct ipod_image *ipod_image_fit(struct ipod_mount *mnt, struct ipod_limit *limit, const char *path, struct ipod_image *img)
{
	if (ipod_image_open(mnt, path, img) == 0 && limit->width >= img->hdr.width && limit->height >= img->hdr.height)
		return img;
	return NULL;
}

static int ipod_display_start(struct ipod_mount *mnt)
{
	struct iofs_driver		*driver;
	struct ipod_image		imgs[3], *img;
	int						i;
	unsigned				format;

	driver = mnt->media->dev->driver;
	format = 0;
	img = NULL;
	memset(imgs, 0, sizeof(imgs));
	for (i = 0; img == NULL && i < mnt->disp.nlimits; i++) {
		switch (format = mnt->disp.limits[i].format) {
		case 1:
			img = ipod_image_fit(mnt, &mnt->disp.limits[i], driver->image[0], &imgs[0]);
			break;
		case 2:
			if (!(img = ipod_image_fit(mnt, &mnt->disp.limits[i], driver->image[2], &imgs[2])))
				img = ipod_image_fit(mnt, &mnt->disp.limits[i], driver->image[1], &imgs[1]);
			break;
		case 3:
			break;
		}
	}
	for (i = 0; i < 3; i++) {
		if (imgs[i].fp != NULL && img != &imgs[i])
			fclose(imgs[i].fp);
	}
	if (img == NULL)
		return 2;
	mnt->disp.block = 0;
	mnt->disp.fp = img->fp;
	mnt->disp.remain = img->size - 8;
	return ipod_display_send(mnt, format, &img->hdr);
}

int ipod_display_next(struct ipod_mount *mnt)
{
	int						err;

	err = mnt->disp.fp != NULL ? ipod_display_send(mnt, 0, NULL) : ipod_display_start(mnt);
	if (err != EAGAIN && mnt->disp.fp != NULL) {
		fclose(mnt->disp.fp);
		mnt->disp.fp = NULL;
	}
	return err;
}

static int ipod_string_rsp(void *arg, int status, unsigned char *data, int len)
{
	struct ipod_strreq		*req = arg;

	if (status != -1)
		return ENOTSUP;
	if (req->id != 0)
		ipod_string(req->mnt, req->id, data, len);
	req->len = len;
	memcpy(req->buf, data + req->skip, min(len, req->size));
	return 0;
}

int ipod_track_title(struct ipod_mount *mnt, int track, char *buf, size_t size)
{
	struct ipod_dev			*dev = mnt->media->dev;
	struct ipod_pkt			pkt;
	struct ipod_strreq		req = { mnt, buf, 0x10, size };
	int						n;

	if (track == mnt->play.pos && (n = ipod_string(mnt, -0x10, buf, size)) != -1)
		return n;
	if (track != mnt->play.pos)
		req.id = 0;
	UNALIGNED_PUT32(&pkt.data[0], IPOD_BE32(track));
	if ((n = ipod_command(dev, 0x40020, &pkt, sizeof(pkt), 0x40021, ipod_string_rsp, &req)) != 0) {
		errno = n;
		return -1;
	}
	return req.len;
}

int ipod_track_album(struct ipod_mount *mnt, int track, char *buf, size_t size)
{
	struct ipod_dev			*dev = mnt->media->dev;
	struct ipod_pkt			pkt;
	struct ipod_strreq		req = { mnt, buf, 0x11, size };
	int						n;

	if (track == mnt->play.pos && (n = ipod_string(mnt, -0x11, buf, size)) != -1)
		return n;
	if (track != mnt->play.pos)
		req.id = 0;
	UNALIGNED_PUT32(&pkt.data[0], IPOD_BE32(track));
	if ((n = ipod_command(dev, 0x40024, &pkt, sizeof(pkt), 0x40025, ipod_string_rsp, &req)) != 0) {
		errno = n;
		return -1;
	}
	return req.len;
}

int ipod_track_artist(struct ipod_mount *mnt, int track, char *buf, size_t size)
{
	struct ipod_dev			*dev = mnt->media->dev;
	struct ipod_pkt			pkt;
	struct ipod_strreq		req = { mnt, buf, 0x12, size };
	int						n;

	if (track == mnt->play.pos && (n = ipod_string(mnt, -0x12, buf, size)) != -1)
		return n;
	if (track != mnt->play.pos)
		req.id = 0;
	UNALIGNED_PUT32(&pkt.data[0], IPOD_BE32(track));
	if ((n = ipod_command(dev, 0x40022, &pkt, sizeof(pkt), 0x40023, ipod_string_rsp, &req)) != 0) {
		errno = n;
		return -1;
	}
	return req.len;
}

static int ipod_info_rsp(void *arg, int status, unsigned char *data, unsigned len)
{
	struct ipod_inforeq		*req = arg;

	if (status != -1 || len-- <= 1)
		return EINVAL;
	if (*data++ != req->type)
		return EAGAIN;
	if (req->id != 0)
		ipod_string(req->mnt, req->id, data, len);
	memcpy(req->buf, data, min(len, req->size));
	req->size = len;
	return 0;
}

static int ipod_track_info(struct ipod_mount *mnt, int track, int chapter, unsigned char type, int id, void *buf, unsigned size)
{
	struct ipod_dev			*dev = mnt->media->dev;
	struct ipod_pkt			pkt;
	struct ipod_inforeq		req = { mnt, buf, size, id, type };
	int						err;

	if (track == -1) {
		errno = EINVAL;
		return -1;
	}
	if (track != mnt->play.pos)
		req.id = 0;
	if (dev->extver <= 0x107) {
		errno = ENOTSUP;
		return -1;
	}
	if (dev->extver <= 0x109 && type > 4) {
		errno = ENOTSUP;
		return -1;
	}
	pkt.data[0] = type;
	UNALIGNED_PUT32(&pkt.data[1], IPOD_BE32(track));
	UNALIGNED_PUT16(&pkt.data[5], IPOD_BE16(chapter));
	if ((err = ipod_command(dev, 0x4000c, &pkt, sizeof(pkt), 0x4000d, ipod_info_rsp, &req)) != 0) {
		errno = err;
		return -1;
	}
	return req.size;
}

static int ipod_play_caps(struct ipod_mount *mnt)
{
	unsigned char			buf[32];
	int						n, caps;

	if (mnt->play.caps != -1)
		return mnt->play.caps;
	if ((n = ipod_play_track(mnt)) == -1)
		return n;
	if ((n = ipod_track_info(mnt, n, ipod_play_chapter(mnt), 0, 0, buf, sizeof(buf))) == -1) {
		if (errno != ENOTSUP)
			return -1;
		if (ipod_play_chapters(mnt) == -1)
			return -1;
		return mnt->play.caps;
	}
	if (n <= 9) {
		errno = EIO;
		return -1;
	}
	caps = mnt->play.caps = IPOD_BE32(UNALIGNED_RET32(&buf[0]));
	mnt->play.tracklen = IPOD_BE32(UNALIGNED_RET32(&buf[4]));
	mnt->play.nchapters = IPOD_BE16(UNALIGNED_RET16(&buf[8]));
	return caps;
}

int ipod_play_notify(struct ipod_mount *mnt)
{
	ipod_mount_notify(mnt);
	return 0;
}

int ipod_play_path(struct ipod_mount *mnt, char *buf, size_t size)
{
	int						track;

	if (!(mnt->media->dev->flags & 0x100) || (track = ipod_play_track(mnt)) == -1) {
		if (size != 0)
			*buf = '\0';
		return 0;
	}
	return snprintf(buf, size, "playback/~%d", track);
}

int ipod_play_set_track(struct ipod_mount *mnt, unsigned track)
{
	struct ipod_dev			*dev = mnt->media->dev;
	struct ipod_pkt			pkt;
	unsigned				cur;
	int						err;

	if ((err = ipod_play_check(mnt)) != 0)
		return err;
	ipod_play_state(mnt, 0);
	if (dev->extver > 0x100) {
		UNALIGNED_PUT32(&pkt.data[0], IPOD_BE32(track));
		if ((err = ipod_send_general(dev, 0x40037, &pkt, sizeof(pkt))) == 0 && mnt->play.pos == -1)
			mnt->play.pos = track;
	} else {
		if (ipod_play_get(mnt) == 1) {
			pkt.data[0] = 1;
			err = ipod_send_general(dev, 0x40029, &pkt, sizeof(pkt));
		}
		if ((cur = ipod_play_track(mnt)) == -1)
			return errno;
		while (err == 0 && track > cur) {
			pkt.data[0] = 3;
			if ((err = ipod_send_general(dev, 0x40029, &pkt, sizeof(pkt))) == ETIMEDOUT)
				err = 0;
			else
				cur++;
		}
		while (err == 0 && track < cur) {
			pkt.data[0] = 4;
			if ((err = ipod_send_general(dev, 0x40029, &pkt, sizeof(pkt))) == ETIMEDOUT)
				err = 0;
			else
				cur--;
		}
		if (err == 0) {
			pkt.data[0] = 1;
			err = ipod_send_general(dev, 0x40029, &pkt, sizeof(pkt));
		}
	}
	return err;
}

int ipod_track_date(struct ipod_mount *mnt, int track, int chapter, struct tm *tm)
{
	unsigned char			buf[32];
	int						n;

	if ((n = ipod_track_info(mnt, track, chapter, 2, 0, buf, sizeof(buf))) == -1)
		return errno;
	if (n < 8)
		return ENOTSUP;
	tm->tm_sec = buf[0];
	tm->tm_min = buf[1];
	tm->tm_hour = buf[2];
	tm->tm_mday = buf[3];
	tm->tm_mon = buf[4] - 1;
	tm->tm_year = IPOD_BE16(UNALIGNED_RET16(&buf[5])) - 1900;
	tm->tm_wday = buf[7];
	tm->tm_yday = -1;
	tm->tm_isdst = -1;
	tm->tm_gmtoff = 0;
	tm->tm_zone = NULL;
	return 0;
}

int ipod_track_genre(struct ipod_mount *mnt, int track, int chapter, char *buf, int size)
{
	int						n;

	if (track != mnt->play.pos || (n = ipod_string(mnt, -0x13, buf, size)) == -1) {
		if (size > 0)
			buf[--size] = '\0';
		n = ipod_track_info(mnt, track, chapter, 5, 0x13, buf, size);
	}
	return n;
}

int ipod_track_composer(struct ipod_mount *mnt, int track, int chapter, char *buf, int size)
{
	int						n;

	if (track != mnt->play.pos || (n = ipod_string(mnt, -0x14, buf, size)) == -1) {
		if (size > 0)
			buf[--size] = '\0';
		n = ipod_track_info(mnt, track, chapter, 6, 0x14, buf, size);
	}
	return n;
}
