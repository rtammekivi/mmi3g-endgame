#line 1 "subsystem\\WICOME\\tools\\iofsmediabt\\src\\gcfstub.c"
#include "mediabt.h"

void parseReadDNames(void)
{
	void *parser;
	struct gcf_msg *msg = 0;
	int err;

	err = GCFParse_Init(&parser);
	if (sss_read(fildes, pRespGcfString, 0x4000, &MsgLength) == 0) {
#line 2775
		wms_log(0, 2, __FUNCTION__, __LINE__, "Can not Read Message from SAC\n");
	} else if (err == 0) {
		msg = 0;
		if (GCFParse_Parse(parser, pRespGcfString, &msg) == 0) {
			if (msg->type == 2) {
				if (msg->dest != 0) {
					if (StarRec_PAL_strcmp(*msg->dest, "IOFSMediaBT") == 0 &&
					    StarRec_PAL_strcmp(*msg->src, "MediaCtrl_GetMediaInstances") == 0) {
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
#line 2818
								wms_log(0, 2, __FUNCTION__, __LINE__, "Missing 'result' parameter during getDeviceNames");
							}
						} else {
#line 2824
							wms_log(0, 2, __FUNCTION__, __LINE__, "Destinated not for us");
						}
					}
				} else {
#line 2834
					wms_log(0, 2, __FUNCTION__, __LINE__, "Header hasd no Source");
				}
			}
		}
	}
	if (msg != 0)
		GCFParse_FreeGCFStruct(parser, msg);
	if (parser != 0)
		GCFParse_DeInit(&parser);
}
