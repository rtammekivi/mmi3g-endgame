#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <sys/dispatch.h>
#include <sys/neutrino.h>
#include <sys/netmgr.h>
#include "mediabt.h"

static int iofsmediabt_sendcmdGCF(struct mediabt_dev *dev, int cmd, void *data, int nbytes) __asm__("FUN_00005b08");
static int iofsmediabt_getItemAttr(struct mediabt_dev *dev, unsigned *handpath, struct item_attributes **attr)
	__asm__("FUN_000061b0");
static void iofsmediabt_update_events(struct mediabt_dev *dev, unsigned *handpath) __asm__("FUN_000063dc");
static int iofsmediabt_devctl(struct mediabt_dev *dev, unsigned *handpath, int unused, int dcmd, unsigned char *data,
	unsigned nbytes, int *retlen) __attribute__((used));

#define STATUS ((struct playback_status *)out)

static int wms_build_xml(struct mediabt_dev *dev, char *data, unsigned nbytes)
{
	char major[4];
	char minor[4];
	char id[0x40];
	char alternatives[0x40];
	struct xml_buffer *buf;
	void *writer;
	int len;
	int i;

	id[0] = 0;
	alternatives[0] = 0;
	switch (dev->bt->version) {
	case 0x100:
		strcpy(major, "1");
		strcpy(minor, "0");
		break;
	case 0x103:
		strcpy(major, "1");
		strcpy(minor, "3");
		break;
	case 0x104:
		strcpy(major, "1");
		strcpy(minor, "4");
		break;
	default:
		if (dev->bt->version > 0x104) {
			strcpy(major, "1");
			strcpy(minor, "4");
		} else {
			strcpy(major, "0");
			strcpy(minor, "0");
		}
		break;
	}
	buf = xmlBufferCreate();
	if (buf == 0)
		return -1;
	writer = xmlNewTextWriterMemory(buf, 0);
	if (writer == 0) {
		xmlBufferFree(buf);
		errno = EIO;
		return -1;
	}
	if (xmlTextWriterStartDocument(writer, "1.0", "UTF-8", "yes") < 0) {
		xmlFreeTextWriter(writer);
		xmlBufferFree(buf);
		errno = EIO;
		return -1;
	}
	xmlTextWriterSetIndent(writer, 1);
	xmlTextWriterStartElement(writer, "device");
	xmlTextWriterWriteFormatAttribute(writer, "api_version", "%d", 1);
	xmlTextWriterSetIndent(writer, 2);
	xmlTextWriterStartElement(writer, "interface");
	xmlTextWriterWriteFormatAttribute(writer, "type", "%s", "device");
	xmlTextWriterWriteFormatAttribute(writer, "path", "%s", dev->bt->device);
	xmlTextWriterEndElement(writer);
	xmlTextWriterStartElement(writer, "media");
	xmlTextWriterSetIndent(writer, 3);
	xmlTextWriterStartElement(writer, "AVRCP");
	xmlTextWriterSetIndent(writer, 4);
	xmlTextWriterStartElement(writer, "version");
	xmlTextWriterSetIndent(writer, 5);
	xmlTextWriterStartElement(writer, "major");
	xmlTextWriterWriteFormatAttribute(writer, "value", "%s", major);
	xmlTextWriterWriteFormatAttribute(writer, "valuetype", "%s", "int");
	xmlTextWriterEndElement(writer);
	xmlTextWriterStartElement(writer, "minor");
	xmlTextWriterWriteFormatAttribute(writer, "value", "%s", minor);
	xmlTextWriterWriteFormatAttribute(writer, "valuetype", "%s", "int");
	xmlTextWriterEndElement(writer);
	xmlTextWriterEndElement(writer);
	xmlTextWriterStartElement(writer, "activeplayer");
	if (dev->bt->version > 0x103) {
		if (mediaBt_GetAddressedPlayer(dev, id, sizeof(id)) != 3) {
#line 254
			wms_log(dev, 2, __FUNCTION__, __LINE__, "mediaBt_GetAddressedPlayer failed");
		}
		xmlTextWriterWriteFormatAttribute(writer, "id", "%s", id);
		for (i = 0; i <= 3; i++) {
			if (dev->bt->devs[i]->present) {
				if (strlen(alternatives) + strlen(dev->bt->devs[i]->player_id) + 2 > sizeof(alternatives)) {
#line 266
					wms_log(dev, 2, __FUNCTION__, __LINE__, "alternatives buffer too small");
				} else {
					strcat(alternatives, dev->bt->devs[i]->player_id);
					strcat(alternatives, ",");
				}
			}
		}
		if (alternatives[0] != 0)
			alternatives[strlen(alternatives) - 1] = 0;
		xmlTextWriterWriteFormatAttribute(writer, "alternatives", "%s", alternatives);
	} else {
		xmlTextWriterWriteFormatAttribute(writer, "id", "%s", "");
		xmlTextWriterWriteFormatAttribute(writer, "alternatives", "%s", "");
	}
	xmlTextWriterEndElement(writer);
	xmlTextWriterStartElement(writer, "capabilities");
	xmlTextWriterSetIndent(writer, 5);
	xmlTextWriterStartElement(writer, "player");
	xmlTextWriterWriteFormatAttribute(writer, "name", "%s", dev->player_name);
	xmlTextWriterWriteFormatAttribute(writer, "id", "%s", dev->player_id);
	xmlTextWriterEndElement(writer);
	if (mediaBt_GetCapabilities(dev, writer) != 3) {
#line 295
		wms_log(dev, 2, __FUNCTION__, __LINE__, "no capablilities available");
	}
	xmlTextWriterEndElement(writer);
	xmlTextWriterEndElement(writer);
	xmlTextWriterEndElement(writer);
	xmlTextWriterEndElement(writer);
	xmlTextWriterEndDocument(writer);
	xmlFreeTextWriter(writer);
	if (data != 0) {
		memcpy(data, buf->content, buf->use > nbytes ? nbytes : buf->use);
		data[buf->use > nbytes - 1 ? nbytes - 1 : buf->use] = 0;
	}
	len = buf->use;
	xmlBufferFree(buf);
	return len + 1;
}

static int iofsmediabt_devctl(struct mediabt_dev *dev, unsigned *handpath, int unused, int dcmd, unsigned char *data,
	unsigned nbytes, int *retlen)
{
	char buf[0x400];
	struct player_setting get;
	struct player_setting set;
	struct stream_info info;
	char url[0x400];
	struct item_attributes *attr;
	unsigned char *out;
	int ret = -1;
	char *p;
	size_t n;
	int zero = 0;
	int quiet;
	unsigned i;

	(void)&quiet;
	out = data;
	p = (char *)data;
	n = nbytes;
	quiet = zero;
	buf[0] = zero;
	buf[sizeof(buf) - 1] = zero;
	switch (dcmd) {
	case DCMD_MEDIA_PLAY:
		for (i = 0; i <= handpath[0]; i++) {
#line 1109
			wms_log(dev, 6, __FUNCTION__, __LINE__, "handpath[%d]: 0x%x", i, handpath[i]);
		}
		if (dev->bt->version <= 0x103 || handpath[0] == 0 || handpath[1] == 0) {
#line 1116
			wms_log(dev, 5, __FUNCTION__, __LINE__, "DCMD_MEDIA_PLAY without uid");
			ret = iofsmediabt_sendcmdGCF(dev, 1, 0, 0);
		} else {
#line 1122
			wms_log(dev, 5, __FUNCTION__, __LINE__, "DCMD_MEDIA_PLAY with uid=%s (playItem)", handpath[1]);
			ret = mediaBt_PlayItem(dev, handpath[handpath[0]] == 0, (char *)handpath[1]) == 3 ? 0 : -1;
		}
		break;
	case DCMD_MEDIA_PAUSE:
#line 1149
		wms_log(dev, 5, __FUNCTION__, __LINE__, "dcmd DCMD_MEDIA_PAUSE");
		ret = iofsmediabt_sendcmdGCF(dev, 2, 0, 0);
		break;
	case DCMD_MEDIA_RESUME:
#line 1154
		wms_log(dev, 5, __FUNCTION__, __LINE__, "dcmd DCMD_MEDIA_RESUME");
		ret = iofsmediabt_sendcmdGCF(dev, 3, 0, 0);
		break;
	case DCMD_MEDIA_NEXT_TRACK:
#line 1159
		wms_log(dev, 5, __FUNCTION__, __LINE__, "dcmd DCMD_MEDIA_NEXT_TRACK");
		ret = iofsmediabt_sendcmdGCF(dev, 4, 0, 0);
		break;
	case DCMD_MEDIA_PREV_TRACK:
#line 1164
		wms_log(dev, 5, __FUNCTION__, __LINE__, "dcmd DCMD_MEDIA_PREV_TRACK");
		ret = iofsmediabt_sendcmdGCF(dev, 5, 0, 0);
		break;
	case DCMD_MEDIA_FASTFWD:
#line 1169
		wms_log(dev, 5, __FUNCTION__, __LINE__, "dcmd DCMD_MEDIA_FASTFWD speed=%d", *(int *)data);
		if (*(int *)data == 1)
			ret = iofsmediabt_sendcmdGCF(dev, 3, 0, 0);
		else
			ret = iofsmediabt_sendcmdGCF(dev, 6, 0, 0);
		break;
	case DCMD_MEDIA_FASTRWD:
#line 1181
		wms_log(dev, 5, __FUNCTION__, __LINE__, "dcmd DCMD_MEDIA_FASTRWD speed=%d", *(int *)data);
		if (*(int *)data == 1)
			ret = iofsmediabt_sendcmdGCF(dev, 3, 0, 0);
		else
			ret = iofsmediabt_sendcmdGCF(dev, 7, 0, 0);
		break;
	case DCMD_MEDIA_SONG:
#line 1193
		wms_log(dev, 5, __FUNCTION__, __LINE__, "dcmd DCMD_MEDIA_SONG");
		ret = iofsmediabt_getItemAttr(dev, handpath, &attr);
		if (ret == 0) {
#line 1197
			wms_log(dev, 5, __FUNCTION__, __LINE__, "received attributes title=%s", attr->title);
			*retlen = straddstr(attr->title, 0, &p, &n);
		} else {
			ret = ENOTSUP;
		}
		break;
	case DCMD_MEDIA_ALBUM:
#line 1207
		wms_log(dev, 5, __FUNCTION__, __LINE__, "dcmd DCMD_MEDIA_ALBUM");
		ret = iofsmediabt_getItemAttr(dev, handpath, &attr);
		if (ret == 0) {
#line 1211
			wms_log(dev, 5, __FUNCTION__, __LINE__, "received attributes album=%s", attr->album);
			*retlen = straddstr(attr->album, 0, &p, &n);
		} else {
			ret = ENOTSUP;
		}
		break;
	case DCMD_MEDIA_ARTIST:
#line 1221
		wms_log(dev, 5, __FUNCTION__, __LINE__, "dcmd DCMD_MEDIA_ARTIST");
		ret = iofsmediabt_getItemAttr(dev, handpath, &attr);
		if (ret == 0) {
#line 1225
			wms_log(dev, 5, __FUNCTION__, __LINE__, "received attributes artist=%s", attr->artist);
			*retlen = straddstr(attr->artist, 0, &p, &n);
		} else {
			ret = ENOTSUP;
		}
		break;
	case DCMD_MEDIA_GENRE:
#line 1235
		wms_log(dev, 5, __FUNCTION__, __LINE__, "dcmd DCMD_MEDIA_GENRE");
		ret = iofsmediabt_getItemAttr(dev, handpath, &attr);
		if (ret == 0) {
#line 1239
			wms_log(dev, 5, __FUNCTION__, __LINE__, "received attributes genre=%s", attr->genre);
			*retlen = straddstr(attr->genre, 0, &p, &n);
		} else {
			ret = ENOTSUP;
		}
		break;
	case DCMD_MEDIA_INFO_STREAM:
#line 1249
		wms_log(dev, 5, __FUNCTION__, __LINE__, "dcmd DCMD_MEDIA_INFO_STREAM");
		ret = iofsmediabt_sendcmdGCF(dev, 18, &info, sizeof(info));
		if (ret == 0)
			memcpy(data, &info, nbytes);
		else
			ret = ENOTSUP;
		break;
	case DCMD_MEDIA_DURATION:
#line 1262
		wms_log(dev, 5, __FUNCTION__, __LINE__, "dcmd DCMD_MEDIA_DURATION");
		ret = iofsmediabt_getItemAttr(dev, handpath, &attr);
		if (ret == 0)
			*retlen = atoi(attr->duration);
		else
			ret = ENOTSUP;
		break;
	case DCMD_MEDIA_TRACK_NUM:
#line 1275
		wms_log(dev, 5, __FUNCTION__, __LINE__, "dcmd DCMD_MEDIA_TRACK_NUM");
		ret = iofsmediabt_getItemAttr(dev, handpath, &attr);
		if (ret == 0) {
#line 1279
			wms_log(dev, 5, __FUNCTION__, __LINE__, "received attributes tracknum=%s", attr->track_number);
			*retlen = straddstr(attr->track_number, 0, &p, &n);
		} else {
			ret = ENOTSUP;
		}
		break;
	case DCMD_MEDIA_GET_SHUFFLE:
#line 1289
		wms_log(dev, 5, __FUNCTION__, __LINE__, "dcmd DCMD_MEDIA_GET_SHUFFLE");
		if (dev->bt->version > 0x100) {
			get.attrib = 3;
			get.value = 0;
			ret = iofsmediabt_sendcmdGCF(dev, 21, &get, sizeof(get));
			if (ret != 0) {
				ret = ENOTSUP;
				*data = 0;
#line 1301
				wms_log(dev, 5, __FUNCTION__, __LINE__, "received error");
			} else if (get.result != 3) {
				ret = ENOTSUP;
				*data = 0;
#line 1307
				wms_log(dev, 5, __FUNCTION__, __LINE__, "mobile returned error");
			} else {
				switch (get.value) {
				case 1:
					*out = 0;
#line 1315
					wms_log(dev, 5, __FUNCTION__, __LINE__, "received SHUFFLE OFF");
					break;
				case 2:
					*out = 1;
#line 1319
					wms_log(dev, 5, __FUNCTION__, __LINE__, "received SHUFFLE ALL");
					break;
				case 3:
					*out = 3;
#line 1323
					wms_log(dev, 5, __FUNCTION__, __LINE__, "received SHUFFLE GROUP");
					break;
				default:
					*out = 0;
#line 1327
					wms_log(dev, 5, __FUNCTION__, __LINE__, "received error");
					break;
				}
				dev->shuffle = *out;
			}
		} else {
			ret = ENOTSUP;
			*data = 0;
#line 1337
			wms_log(dev, 5, __FUNCTION__, __LINE__, "function not supported by this AVRCP version");
		}
		break;
	case DCMD_MEDIA_SET_SHUFFLE:
#line 1342
		wms_log(dev, 5, __FUNCTION__, __LINE__, "dcmd DCMD_MEDIA_SET_SHUFFLE");
		if (dev->bt->version > 0x100) {
			set.attrib = 3;
			switch (*data) {
			case 0:
				set.value = 1;
#line 1350
				wms_log(dev, 5, __FUNCTION__, __LINE__, "setting SHUFFLE OFF");
				break;
			case 1:
				set.value = 2;
#line 1354
				wms_log(dev, 5, __FUNCTION__, __LINE__, "setting SHUFFLE ALL");
				break;
			case 2:
			case 3:
			case 4:
				set.value = 3;
#line 1360
				wms_log(dev, 5, __FUNCTION__, __LINE__, "setting SHUFFLE GROUP");
				break;
			default:
				set.value = 0;
#line 1364
				wms_log(dev, 5, __FUNCTION__, __LINE__, "illegal shuffle value %d", *data);
				break;
			}
			ret = iofsmediabt_sendcmdGCF(dev, 23, &set, sizeof(set));
		}
		if (ret != 0) {
			ret = ENOTSUP;
#line 1371
			wms_log(dev, 5, __FUNCTION__, __LINE__, "setting shuffle returned error");
		} else if (set.result != 3) {
			ret = ENOTSUP;
#line 1376
			wms_log(dev, 5, __FUNCTION__, __LINE__, "mobile returned error");
		} else {
			dev->shuffle_changed = 1;
			dev->change_count++;
			if (MsgSendPulse(dev->driver->module->coid, -1, dev->pulse_code, 0) == -1) {
#line 1388
				wms_log(dev, 2, __FUNCTION__, __LINE__, "iofsmediabt: error sending notifying pulse");
			}
		}
		break;
	case DCMD_MEDIA_GET_REPEAT:
#line 1394
		wms_log(dev, 5, __FUNCTION__, __LINE__, "dcmd DCMD_MEDIA_GET_REPEAT");
		if (dev->bt->version > 0x100) {
			get.attrib = 2;
			get.value = 0;
			ret = iofsmediabt_sendcmdGCF(dev, 21, &get, sizeof(get));
			if (ret != 0) {
				ret = ENOTSUP;
				*data = 0;
#line 1404
				wms_log(dev, 5, __FUNCTION__, __LINE__, "received error");
			} else if (get.result != 3) {
				ret = ENOTSUP;
				*data = 0;
#line 1410
				wms_log(dev, 5, __FUNCTION__, __LINE__, "mobile returned error");
			} else {
				switch (get.value) {
				case 1:
					*out = 0;
#line 1418
					wms_log(dev, 5, __FUNCTION__, __LINE__, "received REPEAT OFF");
					break;
				case 2:
					*out = 1;
#line 1422
					wms_log(dev, 5, __FUNCTION__, __LINE__, "received REPEAT TRACK");
					break;
				case 3:
					*out = 2;
#line 1426
					wms_log(dev, 5, __FUNCTION__, __LINE__, "received REPEAT ALL");
					break;
				case 4:
					*out = 3;
#line 1430
					wms_log(dev, 5, __FUNCTION__, __LINE__, "received REPEAT GROUP");
					break;
				default:
					*out = ret;
#line 1434
					wms_log(dev, 5, __FUNCTION__, __LINE__, "received error");
					break;
				}
				dev->repeat = *out;
			}
		} else {
			ret = ENOTSUP;
			*data = 0;
#line 1444
			wms_log(dev, 5, __FUNCTION__, __LINE__, "function not supported by this AVRCP version");
		}
		break;
	case DCMD_MEDIA_SET_REPEAT:
#line 1449
		wms_log(dev, 5, __FUNCTION__, __LINE__, "dcmd DCMD_MEDIA_SET_REPEAT");
		if (dev->bt->version > 0x100) {
			set.attrib = 2;
			switch (*data) {
			case 0:
				set.value = 1;
#line 1457
				wms_log(dev, 5, __FUNCTION__, __LINE__, "setting REPEAT OFF");
				break;
			case 1:
				set.value = 2;
#line 1461
				wms_log(dev, 5, __FUNCTION__, __LINE__, "setting REPEAT TRACK");
				break;
			case 2:
				set.value = 3;
#line 1465
				wms_log(dev, 5, __FUNCTION__, __LINE__, "setting REPEAT ALL");
				break;
			case 3:
			case 4:
				set.value = 4;
#line 1470
				wms_log(dev, 5, __FUNCTION__, __LINE__, "setting REPEAT GROUP");
				break;
			default:
				set.value = 0;
#line 1474
				wms_log(dev, 5, __FUNCTION__, __LINE__, "illegal repeat value %d", *data);
				break;
			}
			ret = iofsmediabt_sendcmdGCF(dev, 23, &set, sizeof(set));
		}
		if (ret != 0) {
			ret = ENOTSUP;
#line 1481
			wms_log(dev, 5, __FUNCTION__, __LINE__, "setting repeat returned error");
		} else if (set.result != 3) {
			ret = ENOTSUP;
#line 1486
			wms_log(dev, 5, __FUNCTION__, __LINE__, "mobile returned error");
		}
		break;
	case DCMD_MEDIA_PLAYBACK_STATUS: {
		int now;

#line 1496
		wms_log(dev, 6, __FUNCTION__, __LINE__, "dcmd DCMD_MEDIA_PLAYBACK_STATUS");
		memset(data, 0, nbytes);
		switch (dev->bt->media_state) {
		case 0:
#line 1528
			wms_log(dev, 2, __FUNCTION__, __LINE__, "state is unknown!");
			STATUS->state = 1;
			STATUS->speed = 1000;
			STATUS->flags = 0;
			break;
		case 1:
			STATUS->state = 1;
			STATUS->speed = 1000;
			STATUS->flags = 0;
			break;
		case 2:
			STATUS->state = 2;
			STATUS->speed = 0;
			STATUS->flags = 0;
			break;
		case 3:
			STATUS->state = 0;
			STATUS->speed = 0;
			STATUS->flags = 0;
			break;
		case 4:
			STATUS->state = 1;
			STATUS->speed = 2000;
			STATUS->flags = 1;
			break;
		case 5:
			STATUS->state = 1;
			STATUS->speed = 2000;
			STATUS->flags = 2;
			break;
		default:
#line 1534
			wms_log(dev, 2, __FUNCTION__, __LINE__, "illegal state!");
			STATUS->state = 1;
			STATUS->speed = 1000;
			STATUS->flags = 0;
			break;
		}
		if (dev->bt->events) {
			iofsmediabt_update_events(dev, handpath);
			if (media_event_getnextlen(dev->playback->events) > 0)
				STATUS->flags |= 8;
			else
				STATUS->flags &= ~8;
		}
		if (dev->settings_changed) {
			STATUS->repeat = dev->repeat;
			STATUS->shuffle = dev->shuffle;
			STATUS->flags |= 0x100;
			dev->settings_changed = 0;
		}
		STATUS->position = dev->bt->track_position;
		STATUS->length = dev->bt->track_length;
		if (dev->bt->events)
			STATUS->track = dev->bt->track_number - 1;
		else
			STATUS->track = dev->bt->track_count;
		STATUS->_unk1c = 0;
		STATUS->total = dev->bt->total_number;
		STATUS->_unk20 = -1;
		STATUS->change_count = dev->change_count;
		now = StarRec_PAL_getCurrentTime();
		if (dev->bt->media_state == dev->bt->logged_state) {
			if (now - dev->bt->logged_time < 500)
				quiet = 1;
		} else {
			dev->bt->logged_state = dev->bt->media_state;
		}
		if (!quiet) {
#line 1605
			wms_log(dev, 5, __FUNCTION__, __LINE__, "DCMD_MEDIA_PLAYBACK_STATUS playstate: %d, speed: %d, "
				"playstate_flags: %d, trk_curr: %d, trk_total: %d, skipped: %d", STATUS->state, STATUS->speed,
				STATUS->flags, STATUS->track, STATUS->total, dev->bt->skipped);
			dev->bt->skipped = 0;
			dev->bt->logged_time = now;
		} else {
			dev->bt->skipped++;
		}
		ret = 0;
		break;
	}
	case DCMD_MEDIA_SET_XML: {
		int len;

#line 1630
		wms_log(dev, 5, __FUNCTION__, __LINE__, "dcmd DCMD_MEDIA_SET_XML");
		len = strlen((char *)data);
		if (data[nbytes - 1] != 0) {
			ret = EINVAL;
		} else if ((int)nbytes - 2 > len) {
			if (strcmp("/device/media/AVRCP/activeplayer/@id", (char *)data) == 0) {
				if (mediaBt_SetAddressedPlayer(dev, (char *)data + len + 1) != 3) {
					ret = EFAULT;
#line 1650
					wms_log(dev, 2, __FUNCTION__, __LINE__, "error setting addressed player");
				}
			} else {
#line 1655
				wms_log(dev, 2, __FUNCTION__, __LINE__, "illegal xml handpath: %s", data);
				ret = EINVAL;
			}
		} else {
			ret = EINVAL;
		}
		break;
	}
	case DCMD_MEDIA_GET_XML:
#line 1662
		wms_log(dev, 5, __FUNCTION__, __LINE__, "dcmd DCMD_MEDIA_GET_XML");
		*retlen = wms_build_xml(dev, (char *)data, nbytes);
		if (*retlen == -1)
			ret = errno;
		else
			ret = 0;
		break;
	case DCMD_MEDIA_URL:
#line 1667
		wms_log(dev, 5, __FUNCTION__, __LINE__, "dcmd DCMD_MEDIA_URL");
		if (dev->bt->device == 0)
			return ENOTSUP;
		url[sizeof(url) - 1] = 0;
		strcpy(url, "wms:");
		netmgr_ndtostr(ND2S_DIR_SHOW, 0, url + 4, sizeof(url) - 6);
		strcat(url, dev->bt->device);
		*retlen = straddstr(url, 0, &p, &n);
		memcpy(data, url, nbytes);
		ret = 0;
		break;
	case DCMD_MEDIA_READ_EVENTS:
		ret = ENOTSUP;
		if (dev->bt->events) {
#line 1690
			wms_log(dev, 5, __FUNCTION__, __LINE__, "dcmd DCMD_MEDIA_READ_EVENTS");
			iofsmediabt_update_events(dev, handpath);
			ret = 0;
			*retlen = media_event_getnextlen(dev->playback->events);
			if (*retlen < (int)nbytes)
				*retlen = media_event_readbuf(dev->playback->events, data, nbytes);
		}
		break;
	default:
		ret = 0x80000001;
		break;
	}
	return ret;
}
