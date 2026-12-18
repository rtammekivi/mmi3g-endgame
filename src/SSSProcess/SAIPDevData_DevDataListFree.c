/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saip.h"

int SAIPDevData_DevDataDeInit(struct SAIPDevData **pe, void *amx, const char *name) __asm__("FUN_080f857c");

int SAIPDevData_DevDataListFree(struct SAIPDevDataList **pl, void *amx) __asm__("FUN_080f8750");

int SAIPDevData_DevDataListFree(struct SAIPDevDataList **pl, void *amx)
{
    int ret = 1;
    struct SAIPDevData *e = 0;
    struct SAIPDevData *next;

    if (pl == 0 || *pl == 0)
        ret = 4;
    else {
        e = (*pl)->head;
        while (e != 0) {
            next = e->next;
            ret = SAIPDevData_DevDataDeInit(&e, amx, (*pl)->name);
            e = next;
            (*pl)->count--;
        }
        internStarRec_PAL_free(*pl);
        *pl = 0;
    }
    return ret;
}
