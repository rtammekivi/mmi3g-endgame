/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int SaopChain_Switch(struct SaopChain *from, struct SaopChain *to)
{
    int ret = 0;
    unsigned int i;

    if (from == 0 && to == 0)
        ret = 3;
    else {
        if (from != 0 && from->deviceCnt != 0) {
            if (SaopChain_Abort(from) != 0)
                ret = 7;
        }
        if (from != 0 && from->deviceCnt != 0) {
            for (i = 0; i < from->deviceCnt; i++) {
                if (SaopDevice_Close(from->devices[i]) != 0)
                    ret = 7;
            }
        }
        if (to != 0 && to->deviceCnt != 0) {
            for (i = 0; i < to->deviceCnt; i++) {
                if (SaopDevice_Open(to->devices[i]) != 0)
                    ret = 7;
            }
        }
    }
    return ret;
}
