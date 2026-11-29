#line 1 "subsystem\\WICOME\\tools\\iofsmediabt\\src\\gcfstub.c"
#include <stdio.h>
#include <string.h>
#include "mediabt.h"

int mediaBt_SetBrowsedPlayerCreateMsg(struct mediabt_dev *dev, char **text)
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
		StarRec_PAL_strcat(dest, "_SetBrowsedPlayer");
		if (GCFStruct_AddGCFAddr(&msg->src, "IOFSMediaBT") != 0) {
#line 3775
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Can not add source in Struct");
			ret = -1;
		} else if (GCFStruct_AddGCFAddr(&msg->dest, dest) != 0) {
#line 3780
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Can not add Dest to Struct");
			ret = -1;
		} else if (GCFStruct_AppendStringFV(msg, "player_id", dev->player_id) != 0) {
#line 3786
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Can not add Parameter");
			ret = -1;
		} else if (GCFCreator_Create(msg, text) != 0) {
#line 3792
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

int mediaBt_SetBrowsedPlayer(struct mediabt_dev *dev)
{
	char *text = 0;
	char *result = 0;
	int *num_items = 0;
	int *uid_counter = 0;
	struct gcf_fv *list = 0;
	struct gcf_fv *item;
	int ret;
	int n;

	if (mediaBt_SetBrowsedPlayerCreateMsg(dev, &text) != 0) {
#line 3682
		wms_log(dev, 2, __FUNCTION__, __LINE__, "mediaBt_SetBrowsedPlayerCreateMsg failed");
		ret = 5;
	} else if (StarRec_PAL_strlen(text) != sss_write(fildes, text, StarRec_PAL_strlen(text))) {
#line 3687
		wms_log(dev, 2, __FUNCTION__, __LINE__, "sss_write failed");
		ret = 5;
	} else if (waitResponse(30) != 0) {
#line 3692
		wms_log(dev, 2, __FUNCTION__, __LINE__, "timeout waiting for response");
		ret = 6;
	} else {
		if (GCFStruct_GetIdentifier(pRespGcfStruct, "result", &result) != 0) {
#line 3699
			wms_log(dev, 2, __FUNCTION__, __LINE__, "GCFStruct_GetIdentifier %s failed", "result");
			ret = 5;
		} else if ((ret = str2mediaResult(result)) != 3) {
#line 3704
			wms_log(dev, 2, __FUNCTION__, __LINE__, "set browsed player failed, result %s", result);
		} else if (GCFStruct_GetInteger(pRespGcfStruct, "num_items", &num_items) != 0) {
#line 3708
			wms_log(dev, 2, __FUNCTION__, __LINE__, "GCFStruct_GetIdentifier %s failed", "num_items");
			ret = 5;
		} else if (GCFStruct_GetInteger(pRespGcfStruct, "uid_counter", &uid_counter) != 0) {
#line 3713
			wms_log(dev, 2, __FUNCTION__, __LINE__, "GCFStruct_GetIdentifier %s failed", "uid_counter");
			ret = 5;
		} else if (GCFStruct_GetNextFV4Name(pRespGcfStruct->params, "folder_list", &list) != 0) {
#line 3719
			wms_log(dev, 2, __FUNCTION__, __LINE__, "GCFStruct_GetNextFV4Name %s failed", "folder_list");
			ret = 5;
		} else if (list == 0 || list->type != 5) {
#line 3724
			wms_log(dev, 2, __FUNCTION__, __LINE__, "GCFStruct_GetNextFV4Name %s failed", "folder_list");
			ret = 5;
		} else {
			dev->uid_counter = *uid_counter;
			dev->nitems = *num_items;
			n = 0;
			for (item = list->value; item != 0; item = item->next)
				n++;
			dev->depth = n;
			dev->bt->browsed = dev->player_num;
		}
		sem_post(&gSemaParseRespReady);
	}
	return ret;
}
