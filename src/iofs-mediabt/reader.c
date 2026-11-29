#line 1 "subsystem\\WICOME\\tools\\iofsmediabt\\src\\gcfstub.c"
#include "mediabt.h"

void *sGCF_ReaderThread(void *arg)
{
	struct mediabt_dev *dev = arg;
	void *parser;
	int n;

	if (GCFParse_Init(&parser) != 0) {
#line 2059
		wms_log(dev, 2, __FUNCTION__, __LINE__, "Error initializing parser");
	} else if (sem_post(&dev->bt->ready) != 0) {
#line 2063
		wms_log(dev, 2, __FUNCTION__, __LINE__, "Error signaling sema");
	} else {
	do {
		n = sss_read(fildes, pRespGcfString, 0x4000, &MsgLength);
		if (n != 0) {
			pRespGcfStruct = 0;
			if (GCFParse_Parse(parser, pRespGcfString, &pRespGcfStruct) == 0) {
				if (pRespGcfStruct->dest != 0) {
					if (StarRec_PAL_strcmp(*pRespGcfStruct->dest, "IOFSMediaBT") == 0) {
						pthread_mutex_lock(&dev->bt->reader);
						switch (pRespGcfStruct->type) {
						case 2:
							if (pRespGcfStruct->callId != currentCallId) {
#line 2088
								wms_log(dev, 2, __FUNCTION__, __LINE__, "received RESP with callID=%d, currentCallId=%d",
									pRespGcfStruct->callId, currentCallId);
							} else {
								processMsgRESP(pRespGcfStruct, dev);
							}
							break;
						case 4:
							processMsgEVNT(pRespGcfStruct, dev);
							break;
						default:
#line 2100
							wms_log(dev, 5, __FUNCTION__, __LINE__, "message type %d not handled", pRespGcfStruct->type);
							break;
						}
						pthread_mutex_unlock(&dev->bt->reader);
					}
				}
			}
			if (pRespGcfStruct != 0) {
				GCFParse_FreeGCFStruct(parser, pRespGcfStruct);
				pRespGcfStruct = 0;
			}
		}
	} while (n != 0);
#line 2118
	wms_log(0, 1, __FUNCTION__, __LINE__, "fatal: reader thread ends");
	}
	return 0;
}
