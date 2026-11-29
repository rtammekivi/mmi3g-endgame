#line 1 "subsystem\\WICOME\\tools\\iofsmediabt\\src\\gcfstub.c"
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
