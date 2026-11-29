#line 1 "subsystem\\WICOME\\tools\\iofsmediabt\\src\\gcfstub.c"
#include <stdio.h>
#include <string.h>
#include "mediabt.h"

int mediaBt_SetAddressedPlayerCreateMsg(struct mediabt_dev *dev, const char *id, char **text)
{
	struct gcf_msg *msg = 0;
	char dest[50] = "";
	int ret = 0;

	if (GCFStruct_Init(&msg) != 0) {
		printf("Can not init Call");
		ret = -1;
	} else {
		msg->type = 1;
		msg->callId = ++callIDs;
		currentCallId = msg->callId;
		StarRec_PAL_strcpy(dest, dev->bt->instance);
		StarRec_PAL_strcat(dest, "_SetAddressedPlayer");
		if (GCFStruct_AddGCFAddr(&msg->src, "IOFSMediaBT") != 0) {
#line 4269
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Can not add source in Struct");
			ret = -1;
		} else if (GCFStruct_AddGCFAddr(&msg->dest, dest) != 0) {
#line 4274
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Can not add Dest to Struct");
			ret = -1;
		} else if (GCFStruct_AppendStringFV(msg, "player_id", id) != 0) {
#line 4280
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Can not add Parameter");
			ret = -1;
		} else if (GCFCreator_Create(msg, text) != 0) {
#line 4286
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

int mediaBt_SetAddressedPlayer(struct mediabt_dev *dev, const char *id)
{
	char *text = 0;
	char *result = 0;
	int ret;

	if (mediaBt_SetAddressedPlayerCreateMsg(dev, id, &text) != 0) {
#line 4209
		wms_log(dev, 2, __FUNCTION__, __LINE__, "mediaBt_SetAddressedPlayerCreateMsg failed");
		ret = 5;
	} else if (StarRec_PAL_strlen(text) != sss_write(fildes, text, StarRec_PAL_strlen(text))) {
#line 4214
		wms_log(dev, 2, __FUNCTION__, __LINE__, "sss_write failed");
		ret = 5;
	} else if (waitResponse(30) != 0) {
#line 4219
		wms_log(dev, 2, __FUNCTION__, __LINE__, "timeout waiting for response");
		ret = 6;
	} else {
		if (GCFStruct_GetIdentifier(pRespGcfStruct, "result", &result) != 0) {
#line 4226
			wms_log(dev, 2, __FUNCTION__, __LINE__, "GCFStruct_GetIdentifier %s failed", "result");
			ret = 5;
		} else if ((ret = str2mediaResult(result)) != 3) {
#line 4231
			wms_log(dev, 2, __FUNCTION__, __LINE__, "SetAddressedPlayer failed, result %s", result);
		}
		sem_post(&gSemaParseRespReady);
	}
	return ret;
}

int mediaBt_GetAddressedPlayerCreateMsg(struct mediabt_dev *dev, char **text)
{
	struct gcf_msg *msg = 0;
	char dest[50] = "";
	int ret = 0;

	if (GCFStruct_Init(&msg) != 0) {
		printf("Can not init Call");
		ret = -1;
	} else {
		msg->type = 1;
		msg->callId = ++callIDs;
		currentCallId = msg->callId;
		StarRec_PAL_strcpy(dest, dev->bt->instance);
		StarRec_PAL_strcat(dest, "_GetAddressedPlayer");
		if (GCFStruct_AddGCFAddr(&msg->src, "IOFSMediaBT") != 0) {
#line 4383
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Can not add source in Struct");
			ret = -1;
		} else if (GCFStruct_AddGCFAddr(&msg->dest, dest) != 0) {
#line 4388
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Can not add Dest to Struct");
			ret = -1;
		} else if (GCFCreator_Create(msg, text) != 0) {
#line 4394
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

int mediaBt_GetAddressedPlayer(struct mediabt_dev *dev, char *id, int size)
{
	char *text = 0;
	char *result = 0;
	char *value = 0;
	int ret;

	if (mediaBt_GetAddressedPlayerCreateMsg(dev, &text) != 0) {
#line 4313
		wms_log(dev, 2, __FUNCTION__, __LINE__, "mediaBt_GetAddressedPlayerCreateMsg failed");
		ret = 5;
	} else if (StarRec_PAL_strlen(text) != sss_write(fildes, text, StarRec_PAL_strlen(text))) {
#line 4318
		wms_log(dev, 2, __FUNCTION__, __LINE__, "sss_write failed");
		ret = 5;
	} else if (waitResponse(30) != 0) {
#line 4323
		wms_log(dev, 2, __FUNCTION__, __LINE__, "timeout waiting for response");
		ret = 6;
	} else {
		if (GCFStruct_GetIdentifier(pRespGcfStruct, "result", &result) != 0) {
#line 4330
			wms_log(dev, 2, __FUNCTION__, __LINE__, "GCFStruct_GetIdentifier %s failed", "result");
			ret = 5;
		} else if ((ret = str2mediaResult(result)) != 3) {
#line 4335
			wms_log(dev, 2, __FUNCTION__, __LINE__, "GetAddressedPlayer failed, result %s", result);
		} else if (GCFStruct_GetString(pRespGcfStruct, "player_id", &value) != 0) {
#line 4339
			wms_log(dev, 2, __FUNCTION__, __LINE__, "GCFStruct_GetString %s failed", "player_id");
			ret = 5;
		} else if (size < (unsigned)StarRec_PAL_strlen(value)) {
#line 4344
			wms_log(dev, 2, __FUNCTION__, __LINE__, "string buffer too small");
			ret = 5;
		} else {
			strncpy(id, value, size);
		}
		sem_post(&gSemaParseRespReady);
	}
	return ret;
}
