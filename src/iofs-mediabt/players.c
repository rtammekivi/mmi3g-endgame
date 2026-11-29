#line 1 "subsystem\\WICOME\\tools\\iofsmediabt\\src\\gcfstub.c"
#include <stdio.h>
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
