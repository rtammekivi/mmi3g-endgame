/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "scl.h"

int SCLList_Clear(struct SCLList *list) __asm__("FUN_08084a8c");

int SCLList_Clear(struct SCLList *list)
{
    int ok = 1;
    struct SCL *next = 0;
    struct SCL *scl = 0;

    if (list == 0 || StarRec_PAL_MutexWait(list->mutex) != 0)
        ok = 0;
    else {
        next = list->first;
        while (ok == 1 && next != 0) {
            scl = next;
            list->count--;
            list->first = scl->next;
            next = list->first;
            if (SCL_Free(&scl) == 0)
                ok = 0;
        }
        if (ok == 1)
            list->last = 0;
        if (StarRec_PAL_MutexSignal(list->mutex) != 0)
            ok = 0;
    }
    return ok;
}
