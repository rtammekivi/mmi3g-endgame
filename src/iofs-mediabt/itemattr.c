#line 1 "subsystem\\WICOME\\tools\\iofsmediabt\\src\\gcfstub.c"
#include <stdlib.h>
#include "mediabt.h"

int processMediaCtrl_GetItemAttributesInfo(struct gcf_msg *msg, struct mediabt_dev *dev)
{
	int ret = 0;
	char *result = 0;
	char *title = 0;
	char *artist = 0;
	char *album = 0;
	char *number = 0;
	char *duration = 0;
	char *genre = 0;
	struct item_attributes *info = devctlData;

	if (info == 0) {
		ret = 6;
	} else {
#line 1063
		wms_log(dev, 5, __FUNCTION__, __LINE__, "parsing attributes");
		if (GCFStruct_GetIdentifier(msg, "result", &result) != 0) {
#line 1067
			wms_log(dev, 2, __FUNCTION__, __LINE__,
			    "processMediaCtrl_GetItemAttributesInfo(), no parameter \"result\". ");
			ret = 1;
		} else {
			info->result = str2mediaResult(result);
		}
		if (GCFStruct_GetString(msg, "title", &title) != 0) {
#line 1077
			wms_log(dev, 5, __FUNCTION__, __LINE__,
			    "processMediaCtrl_GetItemAttributesInfo(), no parameter \"title\". ");
			ret = 1;
		} else {
			StarRec_PAL_strcpy(info->title, title);
		}
		if (GCFStruct_GetString(msg, "artist", &artist) != 0) {
#line 1087
			wms_log(dev, 5, __FUNCTION__, __LINE__,
			    "processMediaCtrl_GetItemAttributesInfo(), no parameter \"artist\". ");
			ret = 1;
		} else {
			StarRec_PAL_strcpy(info->artist, artist);
		}
		if (GCFStruct_GetString(msg, "album", &album) != 0) {
#line 1097
			wms_log(dev, 5, __FUNCTION__, __LINE__,
			    "processMediaCtrl_GetItemAttributesInfo(), no parameter \"album\". ");
			ret = 1;
		} else {
			StarRec_PAL_strcpy(info->album, album);
		}
		if (GCFStruct_GetString(msg, "track_number", &number) != 0) {
#line 1107
			wms_log(dev, 5, __FUNCTION__, __LINE__,
			    "processMediaCtrl_GetItemAttributesInfo(), no parameter \"number\". ");
			ret = 1;
		} else {
			StarRec_PAL_strcpy(info->track_number, number);
			dev->bt->track_number = atoi(number);
#line 1114
			wms_log(dev, 6, __FUNCTION__, __LINE__, "track number %d", dev->bt->track_number);
		}
		if (GCFStruct_GetString(msg, "total_number", &number) != 0) {
#line 1119
			wms_log(dev, 5, __FUNCTION__, __LINE__,
			    "processMediaCtrl_GetItemAttributesInfo(), no parameter \"total_number\". ");
			ret = 1;
		} else {
			StarRec_PAL_strcpy(info->total_number, number);
			dev->bt->total_number = atoi(number);
		}
		if (GCFStruct_GetString(msg, "duration", &duration) != 0) {
#line 1130
			wms_log(dev, 5, __FUNCTION__, __LINE__,
			    "processMediaCtrl_GetItemAttributesInfo(), no parameter \"duration\". ");
			ret = 1;
		} else {
			StarRec_PAL_strcpy(info->duration, duration);
		}
		if (GCFStruct_GetString(msg, "genre", &genre) != 0) {
#line 1140
			wms_log(dev, 5, __FUNCTION__, __LINE__,
			    "processMediaCtrl_GetItemAttributesInfo(), no parameter \"Genre\". ");
			ret = 1;
		} else {
			StarRec_PAL_strcpy(info->genre, genre);
		}
	}
	return ret;
}
