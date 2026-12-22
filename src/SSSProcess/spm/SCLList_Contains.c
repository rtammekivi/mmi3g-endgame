/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spm.h"

int StarRec_PAL_MutexInit(void **mutex);
void *internStarRec_PAL_malloc(unsigned size);
struct SCL {
    void *f0;
    const char *name;
    int f8[13];
    struct SCL *next;
};

struct SCLList {
    void *mutex;
    struct SCL *first;
    struct SCL *last;
    int max;
    int count;
};

int SCLList_Contains(struct SCLList *list, const char *name) __asm__("FUN_08084210");

int SCLList_Contains(struct SCLList *list, const char *name)
{
    struct SCL *scl;
    int found = 0;
    int ret = 1;

    if (list == 0 || name == 0 || StarRec_PAL_MutexWait(list->mutex) != 0) {
        ret = 0;
    } else {
        scl = list->first;
        while (found == 0 && scl != 0) {
            if (StarRec_PAL_strcmp(name, scl->name) == 0)
                found = 1;
            scl = scl->next;
        }
        if (StarRec_PAL_MutexSignal(list->mutex) != 0)
            ret = 0;
    }
    if (ret == 0)
        return 0;
    return found;
}
