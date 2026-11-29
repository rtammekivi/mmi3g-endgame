#line 1 "subsystem\\WICOME\\tools\\iofsmediabt\\src\\gcfstub.c"
#include "mediabt.h"

int processMediaCtrl_GetMediaPlayers(struct gcf_msg *msg, struct mediabt_dev *dev)
{
	if (msg->callId == callIDs) {
		if (GCFStruct_GetNextFV4Name(msg->params, "media_name", &devNameList) == 0 &&
		    GCFStruct_GetNextFV4Name(msg->params, "media_type", &devTypeList) == 0) {
			currNameItem = devNameList->value;
			currTypeItem = devTypeList->value;
			while (currNameItem != 0) {
				currNameValue = currNameItem->value;
				currTypeValue = currTypeItem->value;
				addDevice(currNameValue, str2MediaType(currTypeValue));
				currNameItem = currNameItem->next;
				currTypeItem = currTypeItem->next;
			}
			timeOutFlalg = 1;
		} else {
#line 705
			wms_log(dev, 2, __FUNCTION__, __LINE__, "Missing 'result' parameter during getDeviceNames");
		}
	}
	return 0;
}

int processMediaCtrl_SendCommand(struct gcf_msg *msg, struct mediabt_dev *dev)
{
	char *result = 0;

	return GCFStruct_GetIdentifier(msg, "result", &result);
}

int processMediaCtrl_GetConnectionState(struct gcf_msg *msg, struct mediabt_dev *dev)
{
	char *result = 0;
	char *value = 0;
	int ret = 2;
	int state;

	if (GCFStruct_GetIdentifier(msg, "result", &result) != 0) {
#line 730
		wms_log(dev, 2, __FUNCTION__, __LINE__, "processMediaCtrl_GetConnectionState(), invalid parameter \"result\". ");
		ret = 1;
	} else if (GCFStruct_GetIdentifier(msg, "connection_state", &value) != 0) {
#line 736
		wms_log(dev, 2, __FUNCTION__, __LINE__, "processMediaCtrl_GetConnectionState(), invalid parameter \"connection_state\". ");
		ret = 1;
	} else {
		state = str2ConnState(value);
#line 743
		wms_log(dev, 5, __FUNCTION__, __LINE__, "Connection State= %d ", state);
		*(int *)devctlData = state;
		if (state == 0) {
			dev->bt->connected = 0;
			dev->bt->browsed = -1;
		} else {
			dev->bt->connected = 1;
		}
	}
	return ret;
}

int processMediaCtrl_GetMediaState(struct gcf_msg *msg, struct mediabt_dev *dev)
{
	char *result = 0;
	char *value = 0;
	int ret = 2;
	int state;

	if (GCFStruct_GetIdentifier(msg, "result", &result) != 0) {
#line 768
		wms_log(dev, 2, __FUNCTION__, __LINE__, "processMediaCtrl_GetMediaState(), invalid parameter \"result\". ");
		ret = 1;
	} else if (GCFStruct_GetIdentifier(msg, "media_state", &value) != 0) {
#line 774
		wms_log(dev, 2, __FUNCTION__, __LINE__, "processMediaCtrl_GetConnectionState(), invalid parameter \"media_state\". ");
		ret = 1;
	} else {
		state = str2MediaState(value);
#line 781
		wms_log(dev, 5, __FUNCTION__, __LINE__, "Media State= %d ", state);
		*(int *)devctlData = state;
	}
	return ret;
}
