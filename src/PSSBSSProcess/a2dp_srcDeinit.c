/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpdev.h"

int a2dp_srcItemFree(void *data) __asm__("FUN_082034cc");
int a2dp_srcStop(void) __asm__("FUN_08203d18");

int a2dp_srcDeinit(void) __asm__("FUN_081d823c");

int a2dp_srcDeinit(void)
{
    int ret = 0;
    struct a2dp_item *item = 0;
    unsigned i;
    int r;

    if (a2dp_srcActive == 1) {
        if (a2dp_srcList != 0) {
            if (a2dp_srcItems == 0)
                ret = 5;
            else
                goto run;
        } else if (a2dp_srcItems != 0)
            ret = 5;
    }
    return ret;
run:
    for (i = 0; i < a2dp_count[0]; i++)
        if (a2dp_srcStreams[i].active) {
            ret = 5;
            break;
        }
    if (ret == 0) {
        for (r = StarRec_LL_getFirst(a2dp_srcItems, &item); r == 0; r = StarRec_LL_getNext(a2dp_srcItems, &item)) {
            r = a2dp_srcItemFree(item->data);
            if (r != 0)
                ret = 5;
            else {
                internStarRec_PAL_free(item);
                item = (void *)r;
            }
        }
        if (StarRec_LL_deInit(&a2dp_srcList) != 0 || StarRec_LL_deInit(&a2dp_srcItems) != 0 || (r = a2dp_srcStop()) != 0)
            ret = 5;
        else {
            a2dp_srcActive = r;
            a2dp_srcStreams = (void *)r;
            a2dp_count[0] = -1;
        }
    }
    return ret;
}
