/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "scl.h"

int SCLList_Destroy(struct SCLList **list) __asm__("FUN_08083f14");

int SCLList_Destroy(struct SCLList **list)
{
    struct SCL *next;
    int ret = 1;
    struct SCL *p = 0;
    struct SCL *scl = 0;

    if (list == 0 || *list == 0 || StarRec_PAL_MutexWait((*list)->mutex) != 0) {
        ret = 0;
    } else {
        p = (*list)->first;
        while ((*list)->count != 0 && p != 0) {
            (*list)->count--;
            next = p->next;
            scl = p;
            if (SCL_Free(&scl) != 1)
                ret = 0;
            else
                p = next;
            if (ret != 1)
                break;
        }
        if (StarRec_PAL_MutexSignal((*list)->mutex) != 0)
            ret = 0;
        if (ret == 1) {
            if (StarRec_PAL_MutexDeInit(&(*list)->mutex) != 0) {
                ret = 0;
            } else {
                internStarRec_PAL_free(*list);
                *list = 0;
            }
        }
    }
    return ret;
}
