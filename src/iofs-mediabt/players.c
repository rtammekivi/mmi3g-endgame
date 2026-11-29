#line 1 "subsystem\\WICOME\\tools\\iofsmediabt\\src\\gcfstub.c"
#include <stdio.h>
#include <string.h>
#include "mediabt.h"

void iofsmediabt_completion_callback(void)
{
}

int mediaBt_GetPlayerListCreateMsg(struct mediabt_dev *dev, int start, int num, char **text)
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
		StarRec_PAL_strcat(dest, "_GetItemList");
		if (GCFStruct_AddGCFAddr(&msg->src, "IOFSMediaBT") != 0) {
#line 3185
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Can not add source in Struct");
			ret = -1;
		} else if (GCFStruct_AddGCFAddr(&msg->dest, dest) != 0) {
#line 3190
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Can not add Dest to Struct");
			ret = -1;
		} else if (GCFStruct_AppendIdentFV(msg, "scope", scope2GCF(2)) != 0) {
#line 3196
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Can not add Parameter");
			ret = -1;
		} else if (GCFStruct_AppendIntFV(msg, "start_item_num", start) != 0) {
#line 3201
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Can not add Parameter");
			ret = -1;
		} else if (GCFStruct_AppendIntFV(msg, "num_items", num) != 0) {
#line 3206
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Can not add Parameter");
			ret = -1;
		}
		if (GCFCreator_Create(msg, text) != 0) {
#line 3213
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

int mediaBt_GetPlayerList(struct mediabt_dev *dev)
{
	char *text = 0;
	char *result = 0;
	int *uid_counter = 0;
	struct gcf_fv *list = 0;
	struct gcf_fv *name = 0;
	struct gcf_fv *id = 0;
	struct gcf_fv *item;
	int ret;
	int i;
	int j;

	if (mediaBt_GetPlayerListCreateMsg(dev, 0, 4, &text) != 0) {
#line 3052
		wms_log(dev, 2, __FUNCTION__, __LINE__, "mediaBt_GetPlayerListCreateMsg failed");
		ret = 5;
	} else if (StarRec_PAL_strlen(text) != sss_write(fildes, text, StarRec_PAL_strlen(text))) {
#line 3057
		wms_log(dev, 2, __FUNCTION__, __LINE__, "sss_write failed");
		ret = 5;
	} else if (waitResponse(30) != 0) {
#line 3062
		wms_log(dev, 2, __FUNCTION__, __LINE__, "timeout waiting for response");
		ret = 6;
	} else {
		if (GCFStruct_GetIdentifier(pRespGcfStruct, "result", &result) != 0) {
#line 3073
			wms_log(dev, 2, __FUNCTION__, __LINE__, "GCFStruct_GetIdentifier %s failed", "result");
			ret = 5;
		} else if ((ret = str2mediaResult(result)) != 3) {
#line 3078
			wms_log(dev, 2, __FUNCTION__, __LINE__, "GetPlayerList failed, result %s", result);
		} else if (GCFStruct_GetInteger(pRespGcfStruct, "uid_counter", &uid_counter) != 0) {
#line 3082
			wms_log(dev, 2, __FUNCTION__, __LINE__, "GCFStruct_GetIdentifier %s failed", "uid_counter");
			ret = 5;
		} else if (GCFStruct_GetNextFV4Name(pRespGcfStruct->params, "player_list", &list) != 0) {
#line 3088
			wms_log(dev, 2, __FUNCTION__, __LINE__, "GCFStruct_GetNextFV4Name %s failed", "player_list");
			ret = 5;
		} else if (list == 0 || list->type != 5) {
#line 3093
			wms_log(dev, 2, __FUNCTION__, __LINE__, "GCFStruct_GetNextFV4Name %s failed", "player_list");
			ret = 5;
		} else {
			for (j = 0; j < 4; j++) {
				struct mediabt_dev *d = dev->bt->devs[j];

				d->player_name[0] = 0;
				d->player_id[0] = 0;
				d->present = 0;
			}
			for (item = list->value, i = 0; item != 0; item = item->next, i++) {
				name = 0;
				id = 0;
				if (i > 3) {
#line 3117
					wms_log(dev, 2, __FUNCTION__, __LINE__, "received more players than requested");
				} else if (GCFStruct_GetNextFV4Name(item->value, "player_name", &name) != 0) {
#line 3122
					wms_log(dev, 2, __FUNCTION__, __LINE__, "GCFStruct_GetNextFV4Name %s failed", "player_name");
					ret = 5;
				} else if (name == 0 || name->type != 2) {
#line 3127
					wms_log(dev, 2, __FUNCTION__, __LINE__, "GCFStruct_GetNextFV4Name %s failed", "player_name");
					ret = 5;
				} else if (GCFStruct_GetNextFV4Name(item->value, "player_id", &id) != 0) {
#line 3133
					wms_log(dev, 2, __FUNCTION__, __LINE__, "GCFStruct_GetNextFV4Name %s failed", "player_id");
					ret = 5;
				} else if (id == 0 || id->type != 2) {
#line 3138
					wms_log(dev, 2, __FUNCTION__, __LINE__, "GCFStruct_GetNextFV4Name %s failed", "player_id");
					ret = 5;
				} else {
					struct mediabt_dev *d = dev->bt->devs[i];

					strncpy(d->player_name, name->value, sizeof(d->player_name));
					strncpy(d->player_id, id->value, sizeof(d->player_id));
					d->present = 1;
				}
			}
		}
		sem_post(&gSemaParseRespReady);
	}
	return ret;
}

int mediaBt_BrowseFolderCreateMsg(struct mediabt_dev *dev, int scope, int start, int num, char **text)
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
		StarRec_PAL_strcat(dest, "_GetItemList");
		if (GCFStruct_AddGCFAddr(&msg->src, "IOFSMediaBT") != 0) {
#line 3438
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Can not add source in Struct");
			ret = -1;
		} else if (GCFStruct_AddGCFAddr(&msg->dest, dest) != 0) {
#line 3443
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Can not add Dest to Struct");
			ret = -1;
		} else if (GCFStruct_AppendIdentFV(msg, "scope", scope2GCF(scope)) != 0) {
#line 3449
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Can not add Parameter");
			ret = -1;
		} else if (GCFStruct_AppendIntFV(msg, "start_item_num", start) != 0) {
#line 3454
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Can not add Parameter");
			ret = -1;
		} else if (GCFStruct_AppendIntFV(msg, "num_items", num) != 0) {
#line 3459
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Can not add Parameter");
			ret = -1;
		} else if (GCFCreator_Create(msg, text) != 0) {
#line 3465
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
