#line 1 "subsystem\\WICOME\\tools\\iofsmediabt\\src\\gcfstub.c"
#include <string.h>
#include "mediabt.h"

int processMediaCtrl_ListPlayerSettingAttributes(struct gcf_msg *msg, struct mediabt_dev *dev)
{
	char *result = 0;
	int ret = 0;
	struct gcf_fv *list = 0;
	int count = 0;
	int values[4];
	int *data;
	struct gcf_fv *item;
	int i;

	values[0] = 0;
	values[1] = 0;
	values[2] = 0;
	values[3] = 0;
	data = devctlData;
	if (GCFStruct_GetIdentifier(msg, "result", &result) != 0) {
#line 814
		wms_log(dev, 2, __FUNCTION__, __LINE__, "processMediaCtrl_ListPlayerSettingAttributes(), invalid parameter \"result\". ");
		ret = 1;
	} else if (GCFStruct_GetNextFV4Name(msg->params, "playerAttribIdList", &list) != 0) {
#line 821
		wms_log(dev, 2, __FUNCTION__, __LINE__, "processMediaCtrl_ListPlayerSettingAttributes(), GCFStruct_GetNextFV4Name parameter \"playerAttribIdList\". ");
		ret = 1;
	} else if (GCFStruct_CountListElements(list, &count) != 0) {
#line 827
		wms_log(dev, 2, __FUNCTION__, __LINE__, "processMediaCtrl_ListPlayerSettingAttributes(), GCFStruct_CountListElements parameter \"GCFStruct_CountListElements\". ");
		ret = 1;
	} else {
		item = list->value;
		for (i = 0; i < count; i++) {
			values[i] = (int)item->value;
			item = item->next;
		}
		data[1] = values[0];
		data[2] = values[1];
		data[3] = values[2];
		data[4] = values[3];
	}
	return ret;
}

int processMediaCtrl_ListPlayerSettingValues(struct gcf_msg *msg, struct mediabt_dev *dev)
{
	char *result = 0;
	int ret = 0;
	struct gcf_fv *list = 0;
	int count = 0;
	int values[4];
	int *data;
	struct gcf_fv *item;
	int i;

	values[0] = 0;
	values[1] = 0;
	values[2] = 0;
	values[3] = 0;
	data = devctlData;
	if (GCFStruct_GetIdentifier(msg, "result", &result) != 0) {
#line 868
		wms_log(dev, 2, __FUNCTION__, __LINE__, "processMediaCtrl_ListPlayerSettingValues(), invalid parameter \"result\". ");
		ret = 1;
	} else if (GCFStruct_GetNextFV4Name(msg->params, "playerValueIdList", &list) != 0) {
#line 875
		wms_log(dev, 2, __FUNCTION__, __LINE__, "processMediaCtrl_ListPlayerSettingValues(), GCFStruct_GetNextFV4Name parameter \"playerValueIdList\". ");
		ret = 1;
	} else if (GCFStruct_CountListElements(list, &count) != 0) {
#line 881
		wms_log(dev, 2, __FUNCTION__, __LINE__, "processMediaCtrl_ListPlayerSettingValues(), GCFStruct_CountListElements parameter \"GCFStruct_CountListElements\". ");
		ret = 1;
	} else {
		item = list->value;
		for (i = 0; i < count; i++) {
			values[i] = (int)item->value;
			item = item->next;
		}
		data[1] = values[0];
		data[2] = values[1];
		data[3] = values[2];
		data[4] = values[3];
	}
	return ret;
}

int str2AInterface(const char *s)
{
	int interface = 0;

	if (strcmp("STREAM", s) == 0)
		interface = 0;
	else if (strcmp("DIRECT", s) == 0)
		interface = 1;
	return interface;
}

int processMediaCtrl_GetStreamInfo(struct gcf_msg *msg, struct mediabt_dev *dev)
{
	int ret = 0;
	char *result = 0;
	char *interface = 0;
	char *codec = 0;
	int *sample_rate = 0;
	int *num_channels = 0;
	struct stream_info *info = devctlData;

	if (info != 0) {
	if (GCFStruct_GetIdentifier(msg, "result", &result) != 0) {
#line 935
		wms_log(dev, 2, __FUNCTION__, __LINE__, "processMediaCtrl_GetStreamInfo(), invalid parameter \"result\". ");
		ret = 1;
	} else {
		info->result = str2mediaResult(result);
	}
	if (GCFStruct_GetIdentifier(msg, "audio_interface", &interface) != 0) {
#line 945
		wms_log(dev, 2, __FUNCTION__, __LINE__, "processMediaCtrl_GetStreamInfo(), invalid parameter \"audio_interface\". ");
		ret = 1;
	} else {
		info->interface = str2AInterface(interface);
	}
	if (GCFStruct_GetIdentifier(msg, "audio_codec", &codec) != 0) {
#line 955
		wms_log(dev, 2, __FUNCTION__, __LINE__, "processMediaCtrl_GetStreamInfo(), invalid parameter \"audio_codec\". ");
		ret = 1;
	} else {
		info->codec = str2AudioCodec(codec);
	}
	if (GCFStruct_GetInteger(msg, "num_channels", &num_channels) != 0) {
#line 965
		wms_log(dev, 2, __FUNCTION__, __LINE__, "processMediaCtrl_GetStreamInfo(), invalid parameter \"num_channels\". ");
		ret = 1;
	} else {
		info->num_channels = *num_channels;
	}
	if (GCFStruct_GetInteger(msg, "sample_rate", &sample_rate) != 0) {
#line 975
		wms_log(dev, 2, __FUNCTION__, __LINE__, "processMediaCtrl_GetStreamInfo(), invalid parameter \"sample_rate\". ");
		ret = 1;
	} else {
		info->sample_rate = *sample_rate;
	}
	} else {
		ret = 6;
	}
	return ret;
}
