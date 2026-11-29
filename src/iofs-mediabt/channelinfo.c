#line 1 "subsystem\\WICOME\\tools\\iofsmediabt\\src\\gcfstub.c"
#include "mediabt.h"

int processMediaCtrl_GetStreamChannelInfo(struct gcf_msg *msg, struct mediabt_dev *dev)
{
	int ret = 0;
	char *result = 0;
	char *uri = 0;
	char *oflag = 0;
	struct channel_info *info = devctlData;

	if (info != 0) {
	if (GCFStruct_GetIdentifier(msg, "result", &result) != 0) {
#line 1244
		wms_log(dev, 2, __FUNCTION__, __LINE__, "processMediaCtrl_GetStreamChannelInfo(), invalid parameter \"result\". ");
		ret = 1;
	} else {
		info->result = str2mediaResult(result);
	}
	if (GCFStruct_GetIdentifier(msg, "oflag", &oflag) != 0) {
#line 1253
		wms_log(dev, 2, __FUNCTION__, __LINE__, "processMediaCtrl_GetStreamChannelInfo(), invalid parameter \"oflag\". ");
		ret = 1;
	} else {
		info->oflag = str2Oflag(oflag);
	}
	if (GCFStruct_GetString(msg, "uri", &uri) != 0) {
#line 1262
		wms_log(dev, 2, __FUNCTION__, __LINE__, "processMediaCtrl_GetStreamChannelInfo(), invalid parameter \"uri\". ");
		ret = 1;
	} else {
		StarRec_PAL_strcpy(info->uri, uri);
	}
	} else {
		ret = 6;
	}
	return ret;
}
