#line 1 "subsystem\\WICOME\\tools\\iofsmediabt\\src\\gcfstub.c"
#include <stdio.h>
#include <string.h>
#include "mediabt.h"

int mediaBt_ChangePathCreateMsg(struct mediabt_dev *dev, int up, const char *uid, char **text)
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
		StarRec_PAL_strcat(dest, "_ChangePath");
		if (GCFStruct_AddGCFAddr(&msg->src, "IOFSMediaBT") != 0) {
#line 3601
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Can not add source in Struct");
			ret = -1;
		} else if (GCFStruct_AddGCFAddr(&msg->dest, dest) != 0) {
#line 3606
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Can not add Dest to Struct");
			ret = -1;
		} else if (GCFStruct_AppendIdentFV(msg, "direction", getStrDirection(up)) != 0) {
#line 3612
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Can not add Parameter");
			ret = -1;
		} else if (GCFStruct_AppendStringFV(msg, "uid", uid) != 0) {
#line 3617
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Can not add Parameter");
			ret = -1;
		} else if (GCFStruct_AppendIntFV(msg, "uid_counter", dev->uid_counter) != 0) {
#line 3622
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Can not add Parameter");
			ret = -1;
		} else if (GCFCreator_Create(msg, text) != 0) {
#line 3628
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

int mediaBt_ChangePath(struct mediabt_dev *dev, int up, const char *uid)
{
	char *text = 0;
	char *result = 0;
	int *num_items = 0;
	int ret;

	if (up == 1 && dev->depth <= 0) {
#line 3516
		wms_log(dev, 2, __FUNCTION__, __LINE__, "folder depth 0, change path up not possible");
		ret = 0;
	} else if (up == 0 && dev->depth >= 31) {
#line 3521
		wms_log(dev, 2, __FUNCTION__, __LINE__, "max folder depth reached, change path down not possible");
		ret = 0;
	} else if (mediaBt_ChangePathCreateMsg(dev, up, uid, &text) != 0) {
#line 3526
		wms_log(dev, 2, __FUNCTION__, __LINE__, "mediaBt_ChangePathCreateMsg failed");
		ret = 5;
	} else if (StarRec_PAL_strlen(text) != sss_write(fildes, text, StarRec_PAL_strlen(text))) {
#line 3531
		wms_log(dev, 2, __FUNCTION__, __LINE__, "sss_write failed");
		ret = 5;
	} else if (waitResponse(30) != 0) {
#line 3536
		wms_log(dev, 2, __FUNCTION__, __LINE__, "timeout waiting for response");
		ret = 6;
	} else {
		if (GCFStruct_GetIdentifier(pRespGcfStruct, "result", &result) != 0) {
#line 3543
			wms_log(dev, 2, __FUNCTION__, __LINE__, "GCFStruct_GetIdentifier %s failed", "result");
			ret = 5;
		} else if ((ret = str2mediaResult(result)) != 3) {
#line 3548
			wms_log(dev, 2, __FUNCTION__, __LINE__, "ChangePath failed, result %s", result);
		} else if (GCFStruct_GetInteger(pRespGcfStruct, "num_items", &num_items) != 0) {
#line 3552
			wms_log(dev, 2, __FUNCTION__, __LINE__, "GCFStruct_GetIdentifier %s failed", "num_items");
			ret = 5;
		} else {
			dev->nitems = *num_items;
			if (up == 1) {
				dev->depth--;
			} else {
				dev->depth++;
				dev->path[dev->depth] = (unsigned)uid;
			}
		}
		sem_post(&gSemaParseRespReady);
	}
	return ret;
}
