/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int SaopChain_CallEndCbs(struct SaopChain *chain)
{
    int ret = 0;
    int latency = 0;
    unsigned int i;
    unsigned int k;

    if (chain == 0)
        ret = 3;
    else if (chain->devices == 0 || chain->cc == 0 || chain->inputs == 0)
        ret = 7;
    else {
        for (i = 0; i < chain->deviceCnt; i++) {
            if (SaopDevice_GetFormat(chain->devices[i], 0, 0, 0, 0, 0, 0, &latency) != 0)
                ret = 4;
            else {
                for (k = 0; k < latency; k++) {
                    if (SaopDevice_CallEndCb(chain->devices[i]) != 0)
                        ret = 4;
                }
            }
        }
    }
    return ret;
}
