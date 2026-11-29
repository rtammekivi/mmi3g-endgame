#line 1 "subsystem\\WICOME\\tools\\iofsmediabt\\src\\gcfstub.c"
#include "mediabt.h"

int create_GCFCommand_CALL(struct mediabt_dev *dev, int cmd)
{
	char *text = 0;
	struct gcf_msg *msg = 0;
	char dest[50] = "\0";
	int n;

	if (GCFStruct_Init(&msg) != 0) {
#line 2436
		wms_log(dev, 2, __FUNCTION__, __LINE__, "Cann not initialize GCF Call");
		return -1;
	}
	msg->type = 1;
	msg->callId = ++callIDs;
	currentCallId = msg->callId;
	if (GCFStruct_AddGCFAddr(&msg->src, "IOFSMediaBT") != 0) {
#line 2448
		wms_log(dev, 2, __FUNCTION__, __LINE__, "Cann not add source in Struct");
		return -1;
	}
	switch (cmd) {
	case 1:
	case 2:
	case 3:
	case 4:
	case 5:
	case 6:
	case 7:
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
		StarRec_PAL_strcpy(dest, dev->bt->instance);
		StarRec_PAL_strcat(dest, "_SendCommand");
		if (GCFStruct_AddGCFAddr(&msg->dest, dest) != 0) {
#line 2471
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Cann not add source in Struct");
			return -1;
		}
		if (GCFStruct_AppendIdentFV(msg, "media_command", getMEDIACOMMAND_GCFSTR(cmd)) != 0) {
#line 2476
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Can not Add scope parameter(media_command)");
			return -1;
		}
		break;
	case 14:
		StarRec_PAL_strcpy(dest, dev->bt->instance);
		StarRec_PAL_strcat(dest, "_GetConnectionState");
		if (GCFStruct_AddGCFAddr(&msg->dest, dest) != 0) {
#line 2485
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Cann not add Dest to Struct, MediaPlayer_SetMediaplayerSettings");
			return -1;
		}
		break;
	case 13:
		StarRec_PAL_strcpy(dest, dev->bt->instance);
		StarRec_PAL_strcat(dest, "_GetMediaState");
		if (GCFStruct_AddGCFAddr(&msg->dest, dest) != 0) {
#line 2494
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Cann not add Dest to Struct, MediaPlayer_GetMediaState");
			return -1;
		}
		break;
	case 18:
		StarRec_PAL_strcpy(dest, dev->bt->instance);
		StarRec_PAL_strcat(dest, "_GetStreamInfo");
		if (GCFStruct_AddGCFAddr(&msg->dest, dest) != 0) {
#line 2503
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Cann not add MediaPlayer_GetStreamInfo   to Struct");
			return -1;
		}
		break;
	case 19:
		StarRec_PAL_strcpy(dest, dev->bt->instance);
		StarRec_PAL_strcat(dest, "_GetStreamChannelInfo");
		if (GCFStruct_AddGCFAddr(&msg->dest, dest) != 0) {
#line 2512
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Cann not add MediaPlayer_GetStreamInfo   to Struct");
			return -1;
		}
		break;
	case 21: {
		struct player_setting *setting = devctlData;

		StarRec_PAL_strcpy(dest, dev->bt->instance);
		StarRec_PAL_strcat(dest, "_GetMediaPlayerSettings");
		if (GCFStruct_AddGCFAddr(&msg->dest, dest) != 0) {
#line 2523
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Cann not add Dest to Struct");
			return -1;
		}
		if (GCFStruct_AppendIntFV(msg, "attrib", setting->attrib) != 0) {
#line 2530
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Cann not add attrib Param");
			return -1;
		}
		break;
	}
	case 23: {
		struct player_setting *setting = devctlData;

		StarRec_PAL_strcpy(dest, dev->bt->instance);
		StarRec_PAL_strcat(dest, "_SetMediaPlayerSettings");
		if (GCFStruct_AddGCFAddr(&msg->dest, dest) != 0) {
#line 2542
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Cann not add Dest to Struct");
			return -1;
		}
		if (GCFStruct_AppendIntFV(msg, "attrib", setting->attrib) != 0) {
#line 2549
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Cann not add attrib Param");
			return -1;
		}
		if (GCFStruct_AppendIntFV(msg, "value", setting->value) != 0) {
#line 2554
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Cann not add value Param");
			return -1;
		}
		break;
	}
	case 22:
		StarRec_PAL_strcpy(dest, dev->bt->instance);
		StarRec_PAL_strcat(dest, "_GetRole");
		if (GCFStruct_AddGCFAddr(&msg->dest, dest) != 0) {
#line 2565
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Cann not add Dest to Struct");
			return -1;
		}
		break;
	case 15: {
		struct setting_list *list = devctlData;

		StarRec_PAL_strcpy(dest, dev->bt->instance);
		StarRec_PAL_strcat(dest, "_GetListPlayerSettingAttributes");
		if (GCFStruct_AddGCFAddr(&msg->dest, dest) != 0) {
#line 2576
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Cann not add Dest to Struct");
			return -1;
		}
		if (GCFStruct_AppendIntFV(msg, "handle", list->attrib) != 0) {
#line 2583
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Cann not add attrib Param 'handle'");
			return -1;
		}
		break;
	}
	case 16: {
		struct setting_list *list = devctlData;

		StarRec_PAL_strcpy(dest, dev->bt->instance);
		StarRec_PAL_strcat(dest, "_GetListPlayerSettingValues");
		if (GCFStruct_AddGCFAddr(&msg->dest, dest) != 0) {
#line 2595
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Cann not add Dest to Struct");
			return -1;
		}
		if (GCFStruct_AppendIntFV(msg, "handle", list->handle) != 0) {
#line 2602
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Cann not add attrib Param 'handle'");
			return -1;
		}
		if (GCFStruct_AppendIntFV(msg, "playerAttribId", list->attrib) != 0) {
#line 2607
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Cann not value UID Param");
			return -1;
		}
		break;
	}
	case 17: {
		struct item_ref *item = devctlData;

		StarRec_PAL_strcpy(dest, dev->bt->instance);
		StarRec_PAL_strcat(dest, "_GetItemAttributes");
		if (GCFStruct_AddGCFAddr(&msg->dest, dest) != 0) {
#line 2619
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Cann not add Dest to Struct");
			return -1;
		}
		if (GCFStruct_AppendIdentFV(msg, "scope", scope2GCF(item->scope)) != 0) {
#line 2626
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Cann not add scope Param");
			return -1;
		}
		if (GCFStruct_AppendStringFV(msg, "uid", item->uid) != 0) {
#line 2631
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Cann not add UID Param");
			return -1;
		}
		if (GCFStruct_AppendIntFV(msg, "uid_counter", dev->uid_counter) != 0) {
#line 2636
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Cann not add scope Param");
			return -1;
		}
		break;
	}
	case 20:
		StarRec_PAL_strcpy(dest, dev->bt->instance);
		StarRec_PAL_strcat(dest, "_GetDeviceInfo");
		if (GCFStruct_AddGCFAddr(&msg->dest, dest) != 0) {
#line 2646
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Cann not add MediaPlayer_GetDeviceName to Struct");
			return -1;
		}
		break;
	case 26:
		if (GCFStruct_AddGCFAddr(&msg->dest, "MediaCtrl_GetMediaInstances") != 0) {
#line 2653
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Cann not add MediaCtrl__GetMediaInstances to Struct");
			return -1;
		}
		break;
	case 27:
		StarRec_PAL_strcpy(dest, dev->bt->instance);
		StarRec_PAL_strcat(dest, "_SetEventDestination");
		if (GCFStruct_AddGCFAddr(&msg->dest, dest) != 0) {
#line 2663
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Cann not create Command:'SetEventDestination'");
			return -1;
		}
		if (GCFStruct_AppendStringFV(msg, "destination", "IOFSMediaBT") != 0) {
#line 2670
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Cann not add 'destination' Param in 'SetEventDestination'");
			return -1;
		}
		break;
	default:
#line 2676
		wms_log(dev, 2, __FUNCTION__, __LINE__, "Undefined Command Parameter. Can not send any Command");
		wms_log(dev, 5, __FUNCTION__, __LINE__, "Command:                %d ", cmd);
		wms_log(dev, 5, __FUNCTION__, __LINE__, "GetItemAttributeCommand:%d ", 17);
		break;
	}
	if (GCFCreator_Create(msg, &text) != 0) {
#line 2686
		wms_log(dev, 2, __FUNCTION__, __LINE__, "GCFCreate is NOT CREATE_OK?");
		return -1;
	}
	if (text != 0) {
		n = send_Msg(text);
		if (n == 0) {
#line 2694
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Could not send Message");
			return -1;
		}
	} else {
#line 2700
		wms_log(dev, 2, __FUNCTION__, __LINE__, "Could not send Message");
		return -1;
	}
	if (msg != 0)
		GCFStruct_FreeGCFStruct(msg);
	if (text != 0) {
		internStarRec_PAL_free(text);
		text = 0;
	}
	return n;
}
