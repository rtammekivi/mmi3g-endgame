#line 1 "subsystem\\WICOME\\tools\\iofsmediabt\\src\\gcfstub.c"
#include <stdlib.h>
#include <string.h>
#include <sys/neutrino.h>
#include "mediabt.h"

void free_uid_strings(struct mediabt_dev *dev)
{
	struct uid_string *p = dev->uid_strings;
	struct uid_string *next;

	while (p != 0) {
		next = p->next;
#line 3004
		wms_log(dev, 5, __FUNCTION__, __LINE__, "free_uid_strings: playerName=%s, free_bytes=%d", dev->player_name,
		    p->size);
		free(p);
		p = next;
	}
	dev->uid_strings = 0;
}

int processMsgEVNT(struct gcf_msg *msg, struct mediabt_dev *dev)
{
	char buf[256];
	int notify = 0;
	int err = 0;
	char *name = msg->name;
	char *conn_state = 0;
	char *device_name = 0;
	char *status = 0;
	int *codec_type = 0;
	int *handle = 0;
	char *media_state = 0;
	char *streaming_state = 0;
	int *track_position = 0;
	int *track_length = 0;
	char *uid = 0;
	unsigned attrib_count = 0;
	unsigned value_count = 0;
	int *attrib_list = 0;
	int changed = 0;
	int *value_list = 0;
	int i;
	int j;

#line 1622
	wms_log(dev, 6, __FUNCTION__, __LINE__, "received event %s", name);
	if (strcmp("MEDIAPLAYER_EV_CONNECTIONSTATE", name) == 0) {
		dev->bt->conn_changed = 1;
		if (GCFStruct_GetIdentifier(msg, "connection_state", &conn_state) != 0) {
#line 1631
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Event: MEDIAPLAYER_EV_CONNECTIONSTATE, invalid parameter \"connection_state\". ");
			err = 1;
		} else {
			dev->bt->conn_state = str2ConnState(conn_state);
			if (dev->bt->conn_state == 0) {
#line 1641
				wms_log(dev, 5, __FUNCTION__, __LINE__, "DISCONNECTED (%s)", conn_state);
				dev->bt->connected = 0;
				dev->bt->browsed = -1;
			} else {
#line 1647
				wms_log(dev, 5, __FUNCTION__, __LINE__, "CONNECTED (%s)", conn_state);
				dev->bt->connected = 1;
				dev->track_changed = 1;
			}
		}
		if (GCFStruct_GetInteger(msg, "codecType", &codec_type) != 0) {
#line 1654
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Event: MEDIAPLAYER_EV_CONNECTIONSTATE, invalid parameter \"codecType\". ");
			err = 1;
		} else {
			dev->bt->codec_type = *codec_type;
		}
		if (GCFStruct_GetString(msg, "device_name", &device_name) != 0) {
#line 1665
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Event: MEDIAPLAYER_EV_CONNECTIONSTATE, invalid parameter \"device_name\". ");
			err = 1;
		} else {
			StarRec_PAL_strcpy(dev->bt->device_name, device_name);
		}
		if (GCFStruct_GetInteger(msg, "rc_handle", &handle) != 0) {
#line 1675
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Event: MEDIAPLAYER_EV_CONNECTIONSTATE, invalid parameter \"rc_handle\". ");
			err = 1;
		} else {
			notify = 1;
		}
	} else if (strcmp("MEDIAPLAYER_EV_MEDIASTATE", name) == 0) {
		if (GCFStruct_GetIdentifier(msg, "media_state", &media_state) != 0) {
#line 1692
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Event: MEDIAPLAYER_EV_MEDIASTATE, invalid parameter \"media_state\". ");
			err = 1;
		} else {
			dev->bt->media_state = str2MediaState(media_state);
#line 1698
			wms_log(dev, 5, __FUNCTION__, __LINE__, "MEDIA STATE CHANGED state=%s", media_state);
			if (dev->bt->media_state == 1) {
				dev->track_changed = 1;
				if (StarRec_PAL_strlen(dev->current.title) == 0)
					dev->change_count++;
			}
			notify = 1;
		}
	} else if (strcmp("MEDIA_EV_STREAMING_STATE_CHANGED", name) == 0) {
		if (GCFStruct_GetIdentifier(msg, "streaming_state", &streaming_state) != 0) {
#line 1718
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Event: MEDIA_EV_STREAMING_STATE_CHANGED, invalid parameter \"streaming_state\". ");
			err = 1;
		} else {
#line 1723
			wms_log(dev, 6, __FUNCTION__, __LINE__, "STREAMING_STATE_CHANGED streaming_state=%s", streaming_state);
		}
	} else if (strcmp("MEDIA_EV_COMMAND", name) == 0) {
	} else if (strcmp("MEDIA_EV_POSITION_CHANGED", name) == 0) {
		if (GCFStruct_GetInteger(msg, "track_position", &track_position) != 0) {
#line 1741
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Event: MEDIA_EV_POSITION_CHANGED, invalid parameter \"position\". ");
			err = 1;
		} else if (GCFStruct_GetInteger(msg, "track_length", &track_length) != 0) {
#line 1747
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Event: MEDIA_EV_POSITION_CHANGED, invalid parameter \"track_length\". ");
			err = 1;
		} else {
			buf[0] = 0;
#line 1755
			wms_log(dev, 6, __FUNCTION__, __LINE__, "Position: %d, Position length: %d ", *track_position, *track_length);
			dev->bt->track_position = *track_position;
			dev->bt->track_length = *track_length;
			dev->position_changed = 1;
			notify = 1;
		}
	} else if (strcmp("BSS_AVRCP_BATT_STATUS_CHANGED", name) == 0) {
		if (GCFStruct_GetInteger(msg, "handle", &handle) != 0) {
#line 1771
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Event: BSS_AVRCP_BATT_STATUS_CHANGED, invalid parameter \"handle\". ");
			err = 1;
		} else if (GCFStruct_GetIdentifier(msg, "batteryStatus", &status) != 0) {
#line 1777
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Event: BSS_AVRCP_BATT_STATUS_CHANGED, invalid parameter \"batteryStatus\". ");
			err = 1;
		} else {
			dev->bt->batt_state = str2battState(status);
		}
	} else if (strcmp("MEDIA_EV_CHANGED_SYSTEM", name) == 0) {
		if (GCFStruct_GetInteger(msg, "handle", &handle) != 0) {
#line 1793
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Event: MEDIA_EV_CHANGED_SYSTEM, invalid parameter \"handle\". ");
			err = 1;
		} else if (GCFStruct_GetIdentifier(msg, "systemStatus", &status) != 0) {
#line 1799
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Event: MEDIA_EV_CHANGED_SYSTEM, invalid parameter \"systemStatus\". ");
			err = 1;
		}
	} else if (strcmp("MEDIA_EV_TRACK_START", name) == 0) {
		notify = 1;
	} else if (strcmp("MEDIA_EV_TRACK_END", name) == 0) {
		notify = 1;
	} else if (strcmp("MEDIA_EV_TRACK_CHANGED", name) == 0) {
		dev->track_changed = 1;
		dev->bt->track_count++;
		if (GCFStruct_GetString(msg, "uid", &uid) != 0) {
#line 1831
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Event: MEDIA_EV_TRACK_CHANGED, missing parameter \"uid\". ");
			err = 1;
		} else {
			strncpy(dev->uid, uid, sizeof(dev->uid));
			dev->uid[sizeof(dev->uid) - 1] = 0;
#line 1838
			wms_log(dev, 5, __FUNCTION__, __LINE__, "TRACK CHANGED, count=%d uid=%s", dev->bt->track_count, uid);
		}
		notify = 1;
	} else if (strcmp("MEDIA_EV_ADDR_PLAYER_CHANGED", name) == 0) {
		notify = 1;
	} else if (strcmp("MEDIA_EV_UIDCOUNTER_CHANGED", name) == 0) {
		for (i = 0; i < 4; i++) {
			struct mediabt_dev *d = dev->bt->devs[i];

			if (d->present != 0 && (d->flags & 2) != 0) {
				device_refresh(d, 0, 0, iofsmediabt_completion_callback);
				free_uid_strings(d);
				if (MsgSendPulse(d->driver->module->coid, -1, dev->pulse_code, 0) == -1) {
#line 1865
					wms_log(dev, 2, __FUNCTION__, __LINE__, "iofsmediabt: error sending notifying pulse");
				}
			}
		}
		dev->bt->browsed = -1;
	} else if (strcmp("MEDIA_EV_NOW_PLAYING_CHANGED", name) == 0) {
		if ((dev->flags & 2) != 0)
			iofsmediabt_playback_clean(dev->playback);
		dev->nowplaying_changed = 1;
		notify = 1;
	} else if (strcmp("MEDIA_EV_PLAYER_SETTINGS_CHANGED", name) == 0) {
		if (GCFStruct_GetIntList(msg, "attrib_list", &attrib_count, &attrib_list) != 0) {
#line 1908
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Event: MEDIA_EV_PLAYER_SETTINGS_CHANGED, missing parameter \"attrib_list\". ");
			err = 1;
		} else if (GCFStruct_GetIntList(msg, "value_list", &value_count, &value_list) != 0) {
#line 1913
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Event: MEDIA_EV_PLAYER_SETTINGS_CHANGED, missing parameter \"attrib_list\". ");
			err = 1;
		} else if (attrib_count != value_count) {
#line 1918
			wms_log(dev, 2, __FUNCTION__, __LINE__,
			    "Event: MEDIA_EV_PLAYER_SETTINGS_CHANGED, number of list members differs. ");
			err = 1;
		} else {
#line 1923
			wms_log(dev, 5, __FUNCTION__, __LINE__, "PLAYER SETTINGS CHANGED");
			for (j = 0; j < attrib_count; j++) {
				if (attrib_list[j] == 2) {
					changed = 1;
					switch (value_list[j]) {
					case 1:
						dev->repeat = 0;
#line 1935
						wms_log(dev, 5, __FUNCTION__, __LINE__, "received REPEAT OFF");
						break;
					case 2:
						dev->repeat = 1;
#line 1939
						wms_log(dev, 5, __FUNCTION__, __LINE__, "received REPEAT TRACK");
						break;
					case 3:
						dev->repeat = 2;
#line 1943
						wms_log(dev, 5, __FUNCTION__, __LINE__, "received REPEAT ALL");
						break;
					case 4:
						dev->repeat = 3;
#line 1947
						wms_log(dev, 5, __FUNCTION__, __LINE__, "received REPEAT GROUP");
						break;
					default:
						dev->repeat = 0;
#line 1951
						wms_log(dev, 5, __FUNCTION__, __LINE__, "received error");
						break;
					}
				} else if (attrib_list[j] == 3) {
					changed = 1;
					switch (value_list[j]) {
					case 1:
						dev->shuffle = 0;
#line 1963
						wms_log(dev, 5, __FUNCTION__, __LINE__, "received SHUFFLE OFF");
						break;
					case 2:
						dev->shuffle = 1;
#line 1967
						wms_log(dev, 5, __FUNCTION__, __LINE__, "received SHUFFLE ALL");
						break;
					case 3:
						dev->shuffle = 3;
#line 1971
						wms_log(dev, 5, __FUNCTION__, __LINE__, "received SHUFFLE GROUP");
						break;
					default:
						dev->shuffle = 0;
#line 1975
						wms_log(dev, 5, __FUNCTION__, __LINE__, "received error");
						break;
					}
					dev->shuffle_changed = 1;
					dev->change_count++;
				}
			}
			if (changed) {
				dev->settings_changed = 1;
				notify = 1;
			}
		}
		if (value_list != 0) {
			internStarRec_PAL_free(value_list);
			value_list = 0;
		}
		if (attrib_list != 0) {
			internStarRec_PAL_free(attrib_list);
			attrib_list = 0;
		}
	}
	if (notify && (dev->flags & 2) != 0) {
		if (MsgSendPulse(dev->driver->module->coid, -1, dev->pulse_code, 0) == -1) {
#line 2011
			wms_log(dev, 2, __FUNCTION__, __LINE__, "iofsmediabt: error sending notifying pulse");
		}
	}
	return err;
}
