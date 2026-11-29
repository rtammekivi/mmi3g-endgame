#line 1 "subsystem\\WICOME\\tools\\iofsmediabt\\src\\gcfstub.c"
#include "mediabt.h"

int processMediaCtrl_GetMediaPlayerSettings(struct gcf_msg *msg, struct mediabt_dev *dev)
{
	int ret = 0;
	char *result = 0;
	int *value = 0;
	struct player_setting *setting = devctlData;

	if (setting != 0) {
		if (GCFStruct_GetIdentifier(msg, "result", &result) != 0) {
#line 1166
			wms_log(dev, 2, __FUNCTION__, __LINE__, "processMediaCtrl_GetMediaPlayerSettings(), invalid parameter \"result\". ");
			ret = 1;
		} else {
			setting->result = str2mediaResult(result);
		}
		if (GCFStruct_GetInteger(msg, "value", &value) != 0) {
#line 1176
			wms_log(dev, 2, __FUNCTION__, __LINE__, "processMediaCtrl_GetMediaPlayerSettings(), invalid parameter \"value\". ");
			ret = 1;
		} else {
			setting->value = *value;
		}
	} else {
		ret = 6;
	}
	return ret;
}

int processMediaCtrl_GetRole(struct gcf_msg *msg, struct mediabt_dev *dev)
{
	int ret = 0;
	char *result = 0;
	char *value = 0;
	struct media_role *role = devctlData;

	if (role != 0) {
		if (GCFStruct_GetIdentifier(msg, "result", &result) != 0) {
#line 1201
			wms_log(dev, 2, __FUNCTION__, __LINE__, "processMediaCtrl_GetRole(), invalid parameter \"result\". ");
			ret = 1;
		} else {
			role->result = str2mediaResult(result);
		}
		if (GCFStruct_GetIdentifier(msg, "role", &value) != 0) {
#line 1210
			wms_log(dev, 2, __FUNCTION__, __LINE__, "processMediaCtrl_GetRole(), invalid parameter \"role\". ");
			ret = 1;
		} else {
			role->role = str2MediaRole(value);
			if (role->role == 1)
				dev->bt->connected = 1;
		}
	} else {
		ret = 6;
	}
	return ret;
}
