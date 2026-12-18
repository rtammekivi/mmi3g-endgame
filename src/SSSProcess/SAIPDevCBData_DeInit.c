/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saip.h"

extern const char msg_paco[] __asm__("s_08176758");
extern const char msg_src[] __asm__("s_08176788");

unsigned int PaCo_DeInit(void **paco, void **msg);
int SAIPSrcData_DeInitList(void **list) __asm__("FUN_0809a9e4");

int SAIPDevCBData_DeInit(struct SAIPDevCBData **pd) __asm__("FUN_080f8df4");

int SAIPDevCBData_DeInit(struct SAIPDevCBData **pd)
{
    int ret = 1;
    unsigned int r = 0;
    void *msg = 0;

    if (pd == 0 || *pd == 0)
        ret = 5;
    else {
        if ((*pd)->id != 0) {
            internStarRec_PAL_free((void *)(*pd)->id);
            (*pd)->id = 0;
        }
        if ((*pd)->paco != 0) {
            do {
                r = PaCo_DeInit(&(*pd)->paco, &msg);
                if (r > 1) {
                    SAIP_TraceError((*pd)->trace, 0, (*pd)->instId, msg_paco);
                    ret = 3;
                }
            } while (r == 1 && ret == 1);
        }
        if ((*pd)->srcList != 0) {
            ret = SAIPSrcData_DeInitList(&(*pd)->srcList);
            if (ret != 1) {
                SAIP_TraceError((*pd)->trace, 0, (*pd)->instId, msg_src);
                ret = 3;
            }
        }
        if ((*pd)->demuxBuf != 0) {
            internStarRec_PAL_free((*pd)->demuxBuf);
            (*pd)->demuxBuf = 0;
        }
        internStarRec_PAL_free(*pd);
        *pd = 0;
    }
    return ret;
}
