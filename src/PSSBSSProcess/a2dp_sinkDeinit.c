/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpdev.h"

int a2dp_sinkStop(void) __asm__("FUN_08203938");

int a2dp_sinkDeinit(void) __asm__("FUN_081d8340");

int a2dp_sinkDeinit(void)
{
    int ret = 0;
    unsigned i;
    int r;

    if (a2dp_sinkActive == 1) {
        if (a2dp_sinkList != 0) {
            if (a2dp_sinkItems == 0)
                ret = 5;
            else
                goto run;
        } else if (a2dp_sinkItems != 0)
            ret = 5;
    }
    return ret;
run:
    for (i = 0; i < a2dp_count[1]; i++)
        if (a2dp_sinkStreams[i].active) {
            ret = 5;
            break;
        }
    if (ret != 5) {
        if (StarRec_LL_deInit(&a2dp_sinkList) != 0)
            ret = 5;
        else if ((r = StarRec_LL_deInit(&a2dp_sinkItems)) != 0)
            ret = 5;
        else {
            a2dp_sinkStop();
            a2dp_sinkActive = r;
            a2dp_sinkStreams = (void *)r;
            a2dp_count[1] = -1;
            ret = 0;
        }
    }
    if (ret == 0)
        a2dp_sinkActive = ret;
    return ret;
}
