/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "scl.h"

int SCLList_Lock(struct SCLList *list, const char *name, struct SCL **scl) __asm__("FUN_080840c0");

int SCLList_Lock(struct SCLList *list, const char *name, struct SCL **scl)
{
    int ret = 1;
    int found = 0;
    int err = 0;
    struct SCL *p;

    if (list == 0 || name == 0) {
        ret = 0;
    } else if (scl == 0) {
        ret = 0;
    } else if (StarRec_PAL_MutexWait(list->mutex) != 0) {
        ret = 0;
    } else {
        *scl = 0;
        p = list->first;
        while (ret == 1 && p != 0 && found == 0) {
            if (StarRec_PAL_strcmp(name, p->name) == 0) {
                if (StarRec_PAL_MutexWait(p->mutex) != 0) {
                    ret = 0;
                } else {
                    found = 1;
                    *scl = p;
                }
            }
            p = p->next;
        }
        if (StarRec_PAL_MutexSignal(list->mutex) != 0)
            ret = 0;
    }
    return ret;
}
