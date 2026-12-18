/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saip.h"

int SAIPDevData_DevDataListFind(struct SAIPDevDataList *l, int type, const char *id, struct SAIPDevData **out) __asm__("FUN_080f8368");

int SAIPDevData_DevDataListFind(struct SAIPDevDataList *l, int type, const char *id, struct SAIPDevData **out)
{
    int ret = 1;
    int found = 0;
    int t = 1;
    struct SAIPDevData *e = 0;
    const char *eid = 0;

    if (l == 0 || id == 0 || out == 0)
        ret = 4;
    else if (l->count != 0) {
        if (l->head == 0)
            ret = 3;
        else {
            e = l->head;
            do {
                if (SAIPDevCBData_GetDevType(e->cb, &t) != 1)
                    ret = 3;
                else if (type == t) {
                    if (SAIPDevCBData_GetDevId(e->cb, &eid) != 1)
                        ret = 3;
                    else if (eid == 0)
                        ret = 3;
                    else if (StarRec_PAL_strcmp(id, eid) == 0)
                        found = 1;
                }
                if (!found)
                    e = e->next;
            } while (e != 0 && !found);
            *out = e;
        }
    }
    return ret;
}
