/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "scl.h"

int SCLList_Unlock(struct SCLList *list, const char *name) __asm__("FUN_08084174");

int SCLList_Unlock(struct SCLList *list, const char *name)
{
    struct SCL *p;
    int ret = 1;
    int found = 0;

    if (list == 0 || name == 0)
        return 0;
    if (StarRec_PAL_MutexWait(list->mutex) != 0) {
        ret = 0;
    } else {
        p = list->first;
        do {
            if (p == 0)
                break;
            if (StarRec_PAL_strcmp(name, p->name) == 0) {
                found = 1;
                if (StarRec_PAL_MutexSignal(p->mutex) != 0)
                    ret = 0;
            }
            p = p->next;
        } while (found == 0 && ret == 1);
        if (StarRec_PAL_MutexSignal(list->mutex) != 0)
            ret = 0;
    }
    return ret;
}
