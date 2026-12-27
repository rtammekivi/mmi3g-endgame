/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern const char s_0815a52c[];

int SAIP_SetDebugMode(struct Saip *saip, struct GCFStruct *gcf, int *mode)
{
    int ret = 1;
    unsigned int *channels = 0;
    unsigned int cnt = 0;
    unsigned int n = 0;
    struct GCFListFV *options = 0;
    int data = 0;

    if (saip == 0) {
        ret = 5;
    } else if (gcf == 0) {
        ret = 4;
    } else if (mode == 0) {
        ret = 4;
    } else {
        if (SAIPDbgData_GetRequest(gcf, mode, &options, &data) != 1) {
            SAIP_SendError(saip, s_0815a52c);
            ret = 3;
        }
        if (ret == 1) {
            switch (*mode) {
            case 8:
                SAIPDbgData_DeRegisterCallbacks(saip->dbgData, saip->sse);
                ret = SAIPDbgData_SetMode(saip->dbgData, 8, 0, 0, data);
                break;
            case 3:
                cnt = saip->f152[0] + saip->f152[1];
                SAIP_GetSSEChannels(saip, options, &channels, cnt);
                ret = SAIPDbgData_SetMode(saip->dbgData, 3, channels, cnt, data);
                break;
            case 6: {
                struct GCFListFV *e = options;
                if (e == 0) {
                    ret = 3;
                } else if ((e = e->elem) == 0) {
                    ret = 3;
                } else {
                    int id = (int)e->elem;
                    if ((e = e->next) != 0) {
                        int sseType = (int)e->elem;
                        ret = SAIPDbgData_SetSSECallback(saip->dbgData, id, sseType, saip->sse, data, 0);
                    } else {
                        ret = 3;
                    }
                    if (ret == 1)
                        ret = SAIPDbgData_SetMode(saip->dbgData, *mode, channels, cnt, data);
                }
                break;
            }
            case 7: {
                struct GCFListFV *e = options;
                if (e == 0) {
                    ret = 3;
                } else {
                    if ((e = e->elem) != 0) {
                        int id = (int)e->elem;
                        ret = SAIPDbgData_SetSSECallback(saip->dbgData, id, 0, saip->sse, data, 1);
                    } else {
                        ret = 3;
                    }
                    if (ret == 1)
                        ret = SAIPDbgData_SetMode(saip->dbgData, *mode, channels, cnt, data);
                }
                break;
            }
            case 1:
            case 2:
                cnt = saip->dataCnt + saip->refCnt + saip->recvCnt;
                ret = SAIP_GetSSEChannels(saip, options, &channels, cnt);
                if (ret == 1)
                    ret = SAIPDbgData_SetMode(saip->dbgData, *mode, channels, cnt, data);
                break;
            case 0:
                if (SAIPDevData_DevDataListGetElemCnt(saip->devDataList, &n) == 1) {
                    ret = SAIP_GetSSEChannels(saip, options, &channels, n);
                    if (ret == 1)
                        ret = SAIPDbgData_SetMode(saip->dbgData, 0, channels, n, data);
                }
                break;
            case 4:
            case 5:
                ret = SAIPDbgData_SetMode(saip->dbgData, *mode, 0, 0, data);
                break;
            default:
                break;
            }
        }
    }
    if (channels != 0) {
        internStarRec_PAL_free(channels);
        channels = 0;
    }
    return ret;
}
