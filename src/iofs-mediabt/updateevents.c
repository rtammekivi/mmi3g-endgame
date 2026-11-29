#include <stdlib.h>
#include <string.h>
#include "mediabt.h"

static int iofsmediabt_getItemAttr(struct mediabt_dev *dev, unsigned *handpath, struct item_attributes **attr)
	__asm__("FUN_000061b0");
static int iofsmediabt_updateEventQueue(struct mediabt_dev *dev, unsigned *handpath) __attribute__((used));

static int iofsmediabt_updateEventQueue(struct mediabt_dev *dev, unsigned *handpath)
{
	struct media_event ev;
	struct item_attributes *attr;
	int ret = 0;
	int index;
	int duration;

	if (dev->track_changed) {
#line 890
		wms_log(dev, 5, __FUNCTION__, __LINE__, "adding track changed and metadata events to queue");
		ret = iofsmediabt_getItemAttr(dev, handpath, &attr);
		if (ret != 0) {
#line 894
			wms_log(dev, 2, __FUNCTION__, __LINE__, "unable to get item attributes");
		} else {
			index = atoi(attr->track_number) - 1;
			duration = atoi(attr->duration);
			memset(&ev, 0, sizeof(ev));
			ev.u.track.index = index;
			ev.type = 2;
			ev.size = 21;
			ev.u.track.duration = duration;
			*(char *)&ev.u.track.flag = ret;
			if (media_event_add(dev->playback->events, &ev, 21) != 0) {
#line 909
				wms_log(dev, 2, __FUNCTION__, __LINE__, "failed to add track changed event");
			} else {
#line 913
				wms_log(dev, 5, __FUNCTION__, __LINE__, "added track changed event to queue, index=%d", index);
			}
			memset(&ev, 0, sizeof(ev));
			ev.type = 4;
			ev.u.meta.attr = 1;
			ev.u.meta.index = index;
			ev.u.meta.duration = duration;
			strncpy(ev.u.meta.text, attr->title, sizeof(ev.u.meta.text) - 1);
			ev.size = strlen(ev.u.meta.text) + 0x49;
			if (media_event_add(dev->playback->events, &ev, ev.size) != 0) {
#line 925
				wms_log(dev, 2, __FUNCTION__, __LINE__, "failed to add metadata song event");
			} else {
#line 929
				wms_log(dev, 5, __FUNCTION__, __LINE__, "added metadata event to queue, song=%s", attr->title);
			}
			memset(&ev, 0, sizeof(ev));
			ev.type = 4;
			ev.u.meta.attr = 3;
			ev.u.meta.index = index;
			ev.u.meta.duration = duration;
			strncpy(ev.u.meta.text, attr->artist, sizeof(ev.u.meta.text) - 1);
			ev.size = strlen(ev.u.meta.text) + 0x49;
			if (media_event_add(dev->playback->events, &ev, ev.size) != 0) {
#line 941
				wms_log(dev, 2, __FUNCTION__, __LINE__, "failed to add metadata artist event");
			} else {
#line 945
				wms_log(dev, 5, __FUNCTION__, __LINE__, "added metadata event to queue, artist=%s", attr->artist);
			}
			memset(&ev, 0, sizeof(ev));
			ev.type = 4;
			ev.u.meta.attr = 2;
			ev.u.meta.index = index;
			ev.u.meta.duration = duration;
			strncpy(ev.u.meta.text, attr->album, sizeof(ev.u.meta.text) - 1);
			ev.size = strlen(ev.u.meta.text) + 0x49;
			if (media_event_add(dev->playback->events, &ev, ev.size) != 0) {
#line 957
				wms_log(dev, 2, __FUNCTION__, __LINE__, "failed to add metadata album event");
			} else {
#line 961
				wms_log(dev, 5, __FUNCTION__, __LINE__, "added metadata event to queue, album=%s", attr->album);
			}
			memset(&ev, 0, sizeof(ev));
			ev.type = 4;
			ev.u.meta.attr = 4;
			ev.u.meta.index = index;
			ev.u.meta.duration = duration;
			strncpy(ev.u.meta.text, attr->genre, sizeof(ev.u.meta.text) - 1);
			ev.size = strlen(ev.u.meta.text) + 0x49;
			if (media_event_add(dev->playback->events, &ev, ev.size) != 0) {
#line 973
				wms_log(dev, 2, __FUNCTION__, __LINE__, "failed to add metadata genre event");
			} else {
#line 977
				wms_log(dev, 5, __FUNCTION__, __LINE__, "added metadata event to queue, genre=%s", attr->genre);
			}
			memset(&ev, 0, sizeof(ev));
			ev.type = 4;
			ev.u.meta.attr = 7;
			ev.u.meta.index = index;
			ev.u.meta.duration = duration;
			strncpy(ev.u.meta.text, attr->track_number, sizeof(ev.u.meta.text) - 1);
			ev.size = strlen(ev.u.meta.text) + 0x49;
			if (media_event_add(dev->playback->events, &ev, ev.size) != 0) {
#line 989
				wms_log(dev, 2, __FUNCTION__, __LINE__, "failed to add metadata tracknumber event");
			} else {
#line 993
				wms_log(dev, 5, __FUNCTION__, __LINE__, "added metadata event to queue, track_num=%s",
					attr->track_number);
			}
			memset(&ev, 0, sizeof(ev));
			ev.type = 4;
			ev.u.meta.index = index;
			ev.u.meta.duration = duration;
			ev.u.meta.attr = 9;
			strncpy(ev.u.meta.text, attr->duration, sizeof(ev.u.meta.text) - 1);
			ev.size = strlen(ev.u.meta.text) + 0x49;
			if (media_event_add(dev->playback->events, &ev, ev.size) != 0) {
#line 1005
				wms_log(dev, 2, __FUNCTION__, __LINE__, "failed to add metadata duration event");
			} else {
#line 1009
				wms_log(dev, 5, __FUNCTION__, __LINE__, "added metadata event to queue, duration=%s",
					attr->duration);
			}
		}
		dev->track_changed = 0;
	}
	if (dev->position_changed) {
#line 1018
		wms_log(dev, 6, __FUNCTION__, __LINE__, "adding time changed event to queue");
		memset(&ev, 0, sizeof(ev));
		ev.type = 3;
		ev.size = 20;
		ev.u.time.index = dev->bt->track_number - 1;
		ev.u.time.position = dev->bt->track_position;
		ev.u.time.length = dev->bt->track_length;
		if (media_event_add(dev->playback->events, &ev, 20) != 0) {
#line 1027
			wms_log(dev, 2, __FUNCTION__, __LINE__, "failed to add position event");
		}
		dev->position_changed = 0;
	}
	if (dev->nowplaying_changed) {
#line 1035
		wms_log(dev, 5, __FUNCTION__, __LINE__, "adding now playing changed event to queue");
		memset(&ev, 0, sizeof(ev));
		ev.type = 5;
		strcpy(ev.u.name, "MEDIABT_EVENT_NOW_PLAYING_CHANGED");
		ev.size = strlen(ev.u.name) + 13;
		if (media_event_add(dev->playback->events, &ev, ev.size) != 0) {
#line 1043
			wms_log(dev, 2, __FUNCTION__, __LINE__, "failed to add  now playing changed event");
		}
		dev->nowplaying_changed = 0;
	}
	return ret;
}
