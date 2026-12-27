/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern char s_0815b0b4[], s_0815b0cc[];

int SaipEventLists_Remove(struct SaipEventLists *self, const char *trigger, const char *destAddr)
{
    struct SaipEventLists *lists = self;
    int ret = 1;
    struct SaipEvent *event = 0;
    struct SaipEvent *prev = 0;
    struct SaipEvent *cur;
    int rc;

    if (lists == 0 || trigger == 0 || destAddr == 0)
        ret = 3;
    else if (StarRec_PAL_strcmp(trigger, s_0815b0b4) == 0) {
        cur = lists->lists[0];
        if (cur != 0) {
            event = cur;
            do {
                if (StarRec_PAL_strcmp(cur->destAddr, destAddr) == 0) {
                    if (prev != 0)
                        prev->next = event->next;
                    else
                        lists->lists[0] = event->next;
                    if (event != 0)
                        rc = SaipEvent_DeInit(&event);
                    else
                        rc = SaipEvent_DeInit(&event);
                    ret = rc;
                    if (prev != 0)
                        event = prev->next;
                    else
                        event = lists->lists[0];
                } else {
                    prev = event;
                    event = prev->next;
                }
                cur = event;
            } while (cur != 0 && ret == 1);
        }
    } else if (StarRec_PAL_strcmp(trigger, s_0815b0cc) == 0)
        ret = 10;
    else
        ret = 3;
    return ret;
}
