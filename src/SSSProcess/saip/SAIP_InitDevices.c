/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

int SAIP_InitDevices(struct Saip *saip)
{
    int ret = 1;
    unsigned int i = 0;
    int *channels = 0;
    unsigned int cnt;

    if (saip == 0)
        ret = 5;
    else {
        cnt = saip->dataCnt + saip->refCnt + saip->recvCnt;
        if (cnt != 0) {
            channels = internStarRec_PAL_calloc(cnt, sizeof(*channels));
            if (channels == 0)
                ret = 2;
        } else
            ret = 6;
        for (; i < saip->dataCnt && ret == 1; i++) {
            ret = SAIPConfData_SetDevice(saip->confData, i, 0);
            if (ret == 1)
                ret = SAIP_InitDevice(saip, i, saip->dataBufs, 0, channels);
        }
        for (i = 0; i < saip->refCnt && ret == 1; i++) {
            ret = SAIPConfData_SetDevice(saip->confData, i, 1);
            if (ret == 1)
                ret = SAIP_InitDevice(saip, i, saip->refBufs, 1, channels);
        }
        for (i = 0; i < saip->recvCnt && ret == 1; i++) {
            ret = SAIPConfData_SetDevice(saip->confData, i, 2);
            if (ret == 1)
                ret = SAIP_InitDevice(saip, i, saip->recvBufs, 2, channels);
        }
    }
    if (channels != 0)
        internStarRec_PAL_free(channels);
    return ret;
}
