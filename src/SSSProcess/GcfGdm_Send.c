/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gcfgdm.h"

struct GdmChan {
    int f0;
    int f4;
    int f8;
    int f12;
    struct GdmData *ctx;
};

int GcfGdm_Dispatch(void *disp, char *msg, struct GdmChan *c, int flags) __asm__("FUN_0804dcb4");

int GcfGdm_Send(struct GdmChan *c, char *msg) __asm__("FUN_0804e340");

int GcfGdm_Send(struct GdmChan *c, char *msg)
{
    int ret = 0;
    struct GdmData *d;

    if (c == 0 || msg == 0) {
        ret = 1;
    } else {
        d = c->ctx;
        StarRec_PAL_MutexWait(d->mutex);
        if (d->f44 == 0)
            ret = 1;
        else
            ret = GcfGdm_Dispatch(d->f44, msg, c, 0);
        StarRec_PAL_MutexSignal(d->mutex);
    }
    return ret;
}
