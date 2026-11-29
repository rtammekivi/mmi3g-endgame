#line 1 "subsystem\\WICOME\\tools\\iofsmediabt\\src\\gcfstub.c"
#include "mediabt.h"

int processMediaCtrl_GetDeviceInfo(struct gcf_msg *msg, struct mediabt_dev *dev)
{
	char *result = 0;
	char *name = 0;
	char *address = 0;
	int *version = 0;
	int ret = 2;
	struct device_info *info = devctlData;

	if (info != 0) {
	if (GCFStruct_GetIdentifier(msg, "result", &result) != 0) {
#line 1004
		wms_log(dev, 2, __FUNCTION__, __LINE__, "processMediaCtrl_GetDeviceInfo(), invalid parameter \"result\". ");
		ret = 1;
	} else {
		info->result = str2mediaResult(result);
	}
	if (GCFStruct_GetString(msg, "name", &name) != 0) {
#line 1014
		wms_log(dev, 2, __FUNCTION__, __LINE__, "processMediaCtrl_GetDeviceInfo(), invalid parameter \"name\". ");
		ret = 1;
	} else {
		StarRec_PAL_strcpy(info->name, name);
	}
	if (GCFStruct_GetString(msg, "address", &address) != 0) {
#line 1024
		wms_log(dev, 2, __FUNCTION__, __LINE__, "processMediaCtrl_GetDeviceInfo(), invalid parameter \"address\". ");
		ret = 1;
	} else {
		StarRec_PAL_strcpy(info->address, address);
	}
	if (GCFStruct_GetInteger(msg, "version", &version) != 0) {
#line 1034
		wms_log(dev, 2, __FUNCTION__, __LINE__, "processMediaCtrl_GetDeviceInfo(), invalid parameter \"avrcp_version\". ");
		ret = 1;
	} else {
		info->version = *version;
	}
	} else {
		ret = 6;
	}
	return ret;
}
