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

int SCLList_ReadF16(struct SCLList *list, int *count) __asm__("FUN_08083ff8");
int SCLList_ReadF12(struct SCLList *list, int *max) __asm__("FUN_08083fd4");
int SCLList_Append(struct SCLList *list, struct SCL *scl) __asm__("FUN_0808401c");

int SCLList_Append(struct SCLList *list, struct SCL *scl)
{
    int max = 0;
    int count = 0;
    int ret = 1;

    if (list == 0 || scl == 0 || StarRec_PAL_MutexWait(list->mutex) != 0) {
        ret = 0;
    } else {
        if (SCLList_ReadF16(list, &count) != 1 || SCLList_ReadF12(list, &max) != 1 || count == max) {
            ret = 0;
        } else {
            if (list->last == 0)
                list->first = scl;
            else
                list->last->next = scl;
            list->last = scl;
            list->count++;
        }
        if (StarRec_PAL_MutexSignal(list->mutex) != 0)
            ret = 0;
    }
    return ret;
}
