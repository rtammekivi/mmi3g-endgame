#line 1 "subsystem\\WICOME\\tools\\iofsmediabt\\src\\gcfstub.c"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mediabt.h"

static struct enum_name d_000189a8[4];

static inline char *uid_string(struct mediabt_dev *dev, const char *s)
{
	int len = strlen(s) + 1;
	struct uid_string *u;
	char *p;

	if (dev->uid_strings == 0 || dev->uid_strings->size < len) {
		u = malloc(5000);
		if (u == 0)
			return 0;
		u->size = 5000 - sizeof(*u);
		u->next = dev->uid_strings;
		dev->uid_strings = u;
	}
	p = (char *)dev->uid_strings + 5000 - dev->uid_strings->size;
	dev->uid_strings->size -= len;
	memcpy(p, s, len);
	return p;
}

int mediaBt_BrowseFolder(struct mediabt_dev *dev, struct mediabt_dirpos *pos, int scope, int offset, unsigned count,
	int *n, int *more)
{
	struct mediabt_dirent *ent = (struct mediabt_dirent *)pos;
	char *text = 0;
	char *result = 0;
	int *uid_counter = 0;
	struct gcf_fv *list = 0;
	struct gcf_fv *type = 0;
	int kind;
	int i = 0;
	struct gcf_fv *name = 0;
	struct gcf_fv *uid = 0;
	struct gcf_fv *item;
	char *tmp;
	int len;
	int ret;

	if (mediaBt_BrowseFolderCreateMsg(dev, scope, offset, count, &text) != 0) {
#line 3284
		wms_log(dev, 2, __FUNCTION__, __LINE__, "mediaBt_BrowseFolderCreateMsg failed");
		ret = 5;
	} else if (StarRec_PAL_strlen(text) != sss_write(fildes, text, StarRec_PAL_strlen(text))) {
#line 3289
		wms_log(dev, 2, __FUNCTION__, __LINE__, "sss_write failed");
		ret = 5;
	} else if (waitResponse(30) != 0) {
#line 3294
		wms_log(dev, 2, __FUNCTION__, __LINE__, "timeout waiting for response");
		ret = 6;
	} else {
		if (GCFStruct_GetIdentifier(pRespGcfStruct, "result", &result) != 0) {
#line 3304
			wms_log(dev, 2, __FUNCTION__, __LINE__, "GCFStruct_GetIdentifier %s failed", "result");
			ret = 5;
		} else if ((ret = str2mediaResult(result)) != 3) {
#line 3309
			wms_log(dev, 2, __FUNCTION__, __LINE__, "BrowseFolder failed, result %s", result);
		} else if (GCFStruct_GetInteger(pRespGcfStruct, "uid_counter", &uid_counter) != 0) {
#line 3313
			wms_log(dev, 2, __FUNCTION__, __LINE__, "GCFStruct_GetIdentifier %s failed", "uid_counter");
			ret = 5;
		} else if (GCFStruct_GetNextFV4Name(pRespGcfStruct->params, "item_list", &list) != 0) {
#line 3319
			wms_log(dev, 2, __FUNCTION__, __LINE__, "GCFStruct_GetNextFV4Name %s failed", "item_list");
			ret = 5;
		} else if (list == 0 || list->type != 5) {
#line 3324
			wms_log(dev, 2, __FUNCTION__, __LINE__, "GCFStruct_GetNextFV4Name %s failed", "item_list");
			ret = 5;
		} else {
			dev->uid_counter = *uid_counter;
			item = list->value;
			tmp = pTempFileNameBuffer;
			for (; item != 0; item = item->next, i++) {
				type = 0;
				name = 0;
				uid = 0;
				if (GCFStruct_GetNextFV4Name(item->value, "item_type", &type) != 0) {
#line 3342
					wms_log(dev, 2, __FUNCTION__, __LINE__, "GCFStruct_GetNextFV4Name %s failed", "item_type");
					ret = 5;
				} else if (type == 0 || type->type != 1) {
#line 3347
					wms_log(dev, 2, __FUNCTION__, __LINE__, "GCFStruct_GetNextFV4Name %s failed", "item_type");
					ret = 5;
				} else if (string2Enum(type->value, &kind, d_000189a8) != 3) {
#line 3352
					wms_log(dev, 2, __FUNCTION__, __LINE__, "string2Enum failed");
					ret = 5;
				} else if (GCFStruct_GetNextFV4Name(item->value, "item_name", &name) != 0) {
#line 3358
					wms_log(dev, 2, __FUNCTION__, __LINE__, "GCFStruct_GetNextFV4Name %s failed", "item_name");
					ret = 5;
				} else if (name == 0 || name->type != 2) {
#line 3363
					wms_log(dev, 2, __FUNCTION__, __LINE__, "GCFStruct_GetNextFV4Name %s failed", "item_name");
					ret = 5;
				} else if (GCFStruct_GetNextFV4Name(item->value, "uid", &uid) != 0) {
#line 3369
					wms_log(dev, 2, __FUNCTION__, __LINE__, "GCFStruct_GetNextFV4Name %s failed", "uid");
					ret = 5;
				} else if (uid == 0 || uid->type != 2) {
#line 3374
					wms_log(dev, 2, __FUNCTION__, __LINE__, "GCFStruct_GetNextFV4Name %s failed", "uid");
					ret = 5;
				} else {
					if (kind == 0)
						ent[i].mode = 0x416d;
					else
						ent[i].mode = 0x8124;
					ent[i].uid = uid_string(dev, uid->value);
					len = StarRec_PAL_strlen(name->value);
					if ((unsigned)(tmp + len) >= (unsigned)(pTempFileNameBuffer + 0x4000))
						break;
					StarRec_PAL_strcpy(tmp, name->value);
					ent[i].name = tmp;
					tmp += len + 1;
				}
			}
			*n = i;
		}
		sem_post(&gSemaParseRespReady);
	}
	return ret;
}
