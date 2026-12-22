/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "scl.h"

int SCLList_Delete(struct SCLList *list, const char *name) __asm__("FUN_080842a8");

int SCLList_Delete(struct SCLList *list, const char *name)
{
    int err = 0;
    int res = 0;
    int ret = 1;
    struct SCL *prev;
    int deleted = 0;
    int r;
    struct SCL *scl = 0;

    if (list == 0 || name == 0 || (err = StarRec_PAL_MutexWait(list->mutex)) != 0) {
        ret = 0;
    } else {
        prev = scl = list->first;
        while (ret == 1 && scl != 0 && deleted == 0) {
            if (StarRec_PAL_strcmp(name, scl->name) == 0) {
                if ((r = StarRec_PAL_MutexTryWait(scl->mutex)) == 1 || r != 0) {
                    ret = 0;
                } else {
                    deleted = 1;
                    if (scl == prev) {
                        if (list->count == 1)
                            list->last = 0;
                        list->first = list->first->next;
                    } else if (scl == list->last) {
                        prev->next = 0;
                        list->last = prev;
                    } else {
                        prev->next = scl->next;
                    }
                    list->count--;
                    res = SCL_Free(&scl);
                    if (res == 0)
                        ret = 0;
                }
            } else {
                prev = scl;
                scl = prev->next;
            }
        }
        if (StarRec_PAL_MutexSignal(list->mutex) != 0)
            ret = 0;
    }
    if (ret == 0)
        return 0;
    return deleted;
}
