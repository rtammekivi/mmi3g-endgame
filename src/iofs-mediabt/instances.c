#line 1 "subsystem\\WICOME\\tools\\iofsmediabt\\src\\gcfstub.c"
#include <string.h>
#include "mediabt.h"

int processMediaCtrl_SetMediaPlayerSettings(struct gcf_msg *msg, struct mediabt_dev *dev)
{
	int ret = 0;
	char *result = 0;
	struct player_setting *setting = devctlData;

	if (setting != 0) {
		if (GCFStruct_GetIdentifier(msg, "result", &result) != 0) {
#line 1287
			wms_log(dev, 2, __FUNCTION__, __LINE__, "processMediaCtrl_SetMediaPlayerSettings(), invalid parameter \"result\". ");
			ret = 1;
		} else {
			setting->result = str2mediaResult(result);
		}
	} else {
		ret = 6;
	}
	return ret;
}

int processMediaCtrl_GetMediaInstances(struct gcf_msg *msg, struct mediabt_dev *dev)
{
	int ret = 0;
	char *result = 0;
	struct gcf_fv *list = 0;

	if (GCFStruct_GetIdentifier(msg, "result", &result) != 0) {
#line 1307
		wms_log(dev, 2, __FUNCTION__, __LINE__, "processMediaCtrl_GetMediaInstances(), invalid parameter \"result\". ");
		ret = 1;
	} else if (GCFStruct_GetNextFV4Name(msg->params, "media_name", &list) != 0) {
#line 1313
		wms_log(dev, 2, __FUNCTION__, __LINE__, "processMediaCtrl_GetMediaInstances(), invalid parameter \"media_name\". ");
		ret = 1;
	} else if (list->value != 0) {
		StarRec_PAL_strcpy(dev->bt->instance, ((struct gcf_fv *)list->value)->value);
	} else {
#line 1323
		wms_log(dev, 2, __FUNCTION__, __LINE__, "processMediaCtrl_GetMediaInstances(), list \"media_name\" is empty. ");
		ret = 1;
	}
#line 1327
	wms_log(dev, 5, __FUNCTION__, __LINE__, "instance name: %s", dev->bt->instance);
	return ret;
}

#define RESP_IS(suffix) \
	(StarRec_PAL_strcpy(buf, dev->bt->instance), StarRec_PAL_strcat(buf, suffix), StarRec_PAL_strcmp(buf, name) == 0)

int processMsgRESP(struct gcf_msg *msg, struct mediabt_dev *dev)
{
	char *result = 0;
	char buf[150] = "\0";
	char *name = *msg->src;
	int handled = 0;

	if (StarRec_PAL_strcmp("MediaCtrl_GetMediaInstances", name) == 0) {
		processMediaCtrl_GetMediaInstances(msg, dev);
		handled = 1;
	}
	if (RESP_IS("_GetStreamInfo")) {
		processMediaCtrl_GetStreamInfo(msg, dev);
		handled = 1;
	}
	if (RESP_IS("_GetConnectionState")) {
		processMediaCtrl_GetConnectionState(msg, dev);
		handled = 1;
	}
	if (RESP_IS("_GetMediaState")) {
		processMediaCtrl_GetMediaState(msg, dev);
		handled = 1;
	}
	if (RESP_IS("_GetStreamChannelInfo")) {
		processMediaCtrl_GetStreamChannelInfo(msg, dev);
		handled = 1;
	}
	if (RESP_IS("_GetStreamChannelInfo")) {
		processMediaCtrl_ListPlayerSettingAttributes(msg, dev);
		handled = 1;
	}
	if (RESP_IS("_GetListPlayerSettingValues")) {
		processMediaCtrl_ListPlayerSettingValues(msg, dev);
		handled = 1;
	}
	if (RESP_IS("_SendCommand")) {
		processMediaCtrl_SendCommand(msg, dev);
		handled = 1;
	}
	if (RESP_IS("_GetMediaPlayers")) {
		processMediaCtrl_GetMediaPlayers(msg, dev);
		handled = 1;
	}
	if (RESP_IS("_GetDeviceInfo")) {
		processMediaCtrl_GetDeviceInfo(msg, dev);
		handled = 1;
	}
	if (RESP_IS("_GetItemAttributes")) {
		processMediaCtrl_GetItemAttributesInfo(msg, dev);
		handled = 1;
	}
	if (RESP_IS("_SetMediaPlayerSettings")) {
		processMediaCtrl_SetMediaPlayerSettings(msg, dev);
		handled = 1;
	}
	if (RESP_IS("_GetMediaPlayerSettings")) {
		processMediaCtrl_GetMediaPlayerSettings(msg, dev);
		handled = 1;
	}
	if (RESP_IS("_GetRole")) {
		processMediaCtrl_GetRole(msg, dev);
		handled = 1;
	}
	if (RESP_IS("_SendCommand")) {
		GCFStruct_GetIdentifier(msg, "result", &result);
		handle_SendCmd_RESP(str2mediaResult(result));
		handled = 1;
	}
	if (RESP_IS("_SetEventDestination")) {
		GCFStruct_GetIdentifier(msg, "result", &result);
		handled = 1;
	}
	if (handled) {
		sem_post(&gSemaResponse);
	} else {
		sem_post(&gSemaResponse);
		sem_wait(&gSemaParseRespReady);
	}
	return 0;
}

int str2MediaSState(const char *s)
{
	int state = 0;

	if (strcmp("MEDIA_STREAMING_STATE_ACTIVE", s) == 0)
		state = 1;
	return state;
}

int str2Command(const char *s)
{
	int cmd = 0;

	if (strcmp("MEDIA_COMMAND_STOP", s) == 0)
		cmd = 1;
	else if (strcmp("MEDIA_COMMAND_START", s) == 0)
		cmd = 2;
	else if (strcmp("MEDIA_COMMAND_PAUSE", s) == 0)
		cmd = 3;
	else if (strcmp("MEDIA_COMMAND_RESUME", s) == 0)
		cmd = 4;
	else if (strcmp("MEDIA_COMMAND_NEXT", s) == 0)
		cmd = 5;
	if (strcmp("MEDIA_COMMAND_PREVIOUS", s) == 0)
		cmd = 6;
	else if (strcmp("MEDIA_COMMAND_FASTFORWARD", s) == 0)
		cmd = 7;
	else if (strcmp("MEDIA_COMMAND_REWIND", s) == 0)
		cmd = 8;
	else if (strcmp("MEDIA_COMMAND_VOLUME_UP", s) == 0)
		cmd = 9;
	else if (strcmp("MEDIA_COMMAND_VOLUME_DOWN", s) == 0)
		cmd = 10;
	else if (strcmp("MEDIA_COMMAND_NEXT_GROUP", s) == 0)
		cmd = 11;
	else if (strcmp("MEDIA_COMMAND_PREVIOUS_GROUP", s) == 0)
		cmd = 12;
	return cmd;
}

int processMsgCTRL(struct gcf_msg *msg, struct mediabt_dev *dev)
{
	return 0;
}

int processMsgABRT(struct gcf_msg *msg, struct mediabt_dev *dev)
{
	return 0;
}
