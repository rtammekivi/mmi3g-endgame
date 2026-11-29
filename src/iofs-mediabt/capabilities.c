#line 1 "subsystem\\WICOME\\tools\\iofsmediabt\\src\\gcfstub.c"
#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "mediabt.h"

int mediaBt_GetCapabilitiesCreateMsg(struct mediabt_dev *dev, int start, int num, char **text)
{
	struct gcf_msg *msg = 0;
	int ret = 0;
	char dest[50] = "";

	if (GCFStruct_Init(&msg) != 0) {
		printf("Can not init Call");
		ret = -1;
	} else {
		msg->type = 1;
		msg->callId = ++callIDs;
		currentCallId = msg->callId;
		StarRec_PAL_strcpy(dest, dev->bt->instance);
		StarRec_PAL_strcat(dest, "_GetCapabilities");
		if (GCFStruct_AddGCFAddr(&msg->src, "IOFSMediaBT") != 0) {
#line 4164
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Can not add source in Struct");
			ret = -1;
		} else if (GCFStruct_AddGCFAddr(&msg->dest, dest) != 0) {
#line 4169
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Can not add Dest to Struct");
			ret = -1;
		} else if (GCFStruct_AppendStringFV(msg, "player_id", dev->player_id) != 0) {
#line 4175
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Can not add Parameter");
			ret = -1;
		}
		if (GCFCreator_Create(msg, text) != 0) {
#line 4182
			wms_log(dev, 2, __FUNCTION__, __LINE__, "GCFCreate is NOT CREATE_OK");
			ret = -1;
		}
	}
	if (msg != 0) {
		GCFStruct_FreeGCFStruct(msg);
		msg = 0;
	}
	return ret;
}

int mediaBt_GetCapabilities(struct mediabt_dev *dev, void *writer)
{
	char *text = 0;
	char *result = 0;
	struct gcf_fv *list = 0;
	struct gcf_fv *cap = 0;
	struct gcf_fv *status = 0;
	char *capname;
	char *statname;
	char *c = 0;
	char *s = 0;
	struct gcf_fv *item;
	char *p;
	int ret;

	if (mediaBt_GetCapabilitiesCreateMsg(dev, 0, 4, &text) != 0) {
#line 4038
		wms_log(dev, 2, __FUNCTION__, __LINE__, "mediaBt_GetCapabilitiesCreateMsg failed");
		ret = 5;
	} else if (StarRec_PAL_strlen(text) != sss_write(fildes, text, StarRec_PAL_strlen(text))) {
#line 4043
		wms_log(dev, 2, __FUNCTION__, __LINE__, "sss_write failed");
		ret = 5;
	} else if (waitResponse(30) != 0) {
#line 4048
		wms_log(dev, 2, __FUNCTION__, __LINE__, "timeout waiting for response");
		ret = 6;
	} else {
		if (GCFStruct_GetIdentifier(pRespGcfStruct, "result", &result) != 0) {
#line 4059
			wms_log(dev, 2, __FUNCTION__, __LINE__, "GCFStruct_GetIdentifier %s failed", "result");
			ret = 5;
		} else if ((ret = str2mediaResult(result)) != 3) {
#line 4064
			wms_log(dev, 2, __FUNCTION__, __LINE__, "GetCapabilities failed, result %s", result);
		} else if (GCFStruct_GetNextFV4Name(pRespGcfStruct->params, "capability_list", &list) != 0) {
#line 4069
			wms_log(dev, 2, __FUNCTION__, __LINE__, "GCFStruct_GetNextFV4Name %s failed", "capability_list");
			ret = 5;
		} else if (list == 0 || list->type != 5) {
#line 4074
			wms_log(dev, 2, __FUNCTION__, __LINE__, "GCFStruct_GetNextFV4Name %s failed", "capability_list");
			ret = 5;
		} else {
			for (item = list->value; item != 0; item = item->next) {
				if (GCFStruct_GetNextFV4Name(item->value, "capability", &cap) != 0) {
#line 4085
					wms_log(dev, 2, __FUNCTION__, __LINE__, "GCFStruct_GetNextFV4Name %s failed", "capability");
					ret = 5;
				} else if (cap == 0 || cap->type != 1) {
#line 4090
					wms_log(dev, 2, __FUNCTION__, __LINE__, "GCFStruct_GetNextFV4Name %s failed", "capability");
					ret = 5;
				} else if (GCFStruct_GetNextFV4Name(item->value, "status", &status) != 0) {
#line 4096
					wms_log(dev, 2, __FUNCTION__, __LINE__, "GCFStruct_GetNextFV4Name %s failed", "status");
					ret = 5;
				} else if (status == 0 || status->type != 1) {
#line 4101
					wms_log(dev, 2, __FUNCTION__, __LINE__, "GCFStruct_GetNextFV4Name %s failed", "status");
					ret = 5;
				} else {
					capname = cap->value;
					statname = status->value;
					if ((unsigned)StarRec_PAL_strlen(capname) <= (unsigned)StarRec_PAL_strlen("MEDIA_CAPABILITY_")) {
#line 4111
						wms_log(dev, 2, __FUNCTION__, __LINE__, "capability string too short: %s", capname);
					} else if ((unsigned)StarRec_PAL_strlen(statname) <= (unsigned)StarRec_PAL_strlen("MEDIA_CAPABILITY_STATUS_")) {
#line 4115
						wms_log(dev, 2, __FUNCTION__, __LINE__, "capability string too short: %s", statname);
					} else {
						c = capname + StarRec_PAL_strlen("MEDIA_CAPABILITY_");
						s = statname + StarRec_PAL_strlen("MEDIA_CAPABILITY_STATUS_");
						for (p = c; *p != 0; p++)
							*p = tolower(*p) & 0xff;
						for (p = s; *p != 0; p++)
							*p = tolower(*p) & 0xff;
					}
					xmlTextWriterStartElement(writer, c);
					xmlTextWriterWriteFormatAttribute(writer, "status", "%s", s);
					xmlTextWriterEndElement(writer);
				}
			}
		}
		sem_post(&gSemaParseRespReady);
	}
	return ret;
}
