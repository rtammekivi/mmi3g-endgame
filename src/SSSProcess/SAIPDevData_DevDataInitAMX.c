/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saip.h"

int SAIPDevData_DevDataInitAMX(struct SAIPDevData **out, struct SAIPDevCBData *cb, void *fn, void *amx, void *x) __asm__("FUN_080f7e5c");

int SAIPDevData_DevDataInitAMX(struct SAIPDevData **out, struct SAIPDevCBData *cb, void *fn, void *amx, void *x)
{
    int ret = 1;
    int type = 1;
    struct SAIPDevData *e;

    if (out == 0 || cb == 0 || fn == 0 || x == 0)
        ret = 4;
    else if (SAIPDevCBData_GetDevType(cb, &type) != 1)
        ret = 3;
    else {
        e = internStarRec_PAL_malloc(sizeof(*e));
        if (e == 0)
            ret = 2;
        else {
            StarRec_PAL_memset(&e->chan, 0, sizeof(e->chan));
            e->next = 0;
            e->cb = cb;
            if (type == 0) {
                if (SAIPDevCBData_InitPaCo(cb) != 1) {
                    internStarRec_PAL_free(e);
                    e = 0;
                    ret = 3;
                } else {
                    ret = SAIPDevCBData_AddAmxChannel(cb, fn, &e->chan, amx);
                    if (ret != 1) {
                        internStarRec_PAL_free(e);
                        e = 0;
                    }
                }
            } else {
                ret = 3;
                internStarRec_PAL_free(e);
                e = 0;
            }
        }
        *out = e;
    }
    return ret;
}
