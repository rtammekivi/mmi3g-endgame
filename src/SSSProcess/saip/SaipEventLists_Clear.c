/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

int SaipEventLists_Clear(struct SaipEventLists *lists, unsigned int no)
{
    int ret = 1;
    struct SaipEvent *event = 0;

    if (lists == 0)
        ret = 4;
    else if (no > 1)
        ret = 4;
    else {
        while (lists->lists[no] != 0) {
            event = lists->lists[no];
            lists->lists[no] = event->next;
            if (SaipEvent_DeInit(&event) != 1)
                ret = 3;
        }
    }
    return ret;
}
