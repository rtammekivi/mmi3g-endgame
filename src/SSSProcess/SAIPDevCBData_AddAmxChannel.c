/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saip.h"

int AmxSvcComp_AddExOutputChannel(void *amx, const char *name, void *cb, void *cbData, void **chan) __asm__("FUN_0806fb24");

int SAIPDevCBData_AddAmxChannel(struct SAIPDevCBData *d, void *cb, void **out, void *amx) __asm__("FUN_080f91d8");

int SAIPDevCBData_AddAmxChannel(struct SAIPDevCBData *d, void *cb, void **out, void *amx)
{
    int ret = 1;
    void *c = 0;

    if (d == 0 || cb == 0 || out == 0 || amx == 0)
        ret = 4;
    else {
        if (AmxSvcComp_AddExOutputChannel(amx, d->id, cb, d, &c) != 0) {
            c = 0;
            ret = 7;
        }
        *out = c;
    }
    return ret;
}
