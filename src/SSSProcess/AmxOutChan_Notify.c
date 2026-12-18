/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

int sAmx_FindLinkedInput(struct AmxMatrix *m, void *out, struct AmxInChan **in) __asm__("FUN_080f5420");

int AmxOutChan_Notify(struct AmxOutChan *c, unsigned int a, int b) __asm__("FUN_080f5cb0");

int AmxOutChan_Notify(struct AmxOutChan *c, unsigned int a, int b)
{
    int ret = 0;
    struct AmxInChan *in = 0;

    if (c == 0)
        ret = 1;
    else if (a > 4)
        ret = 1;
    else if (StarRec_PAL_MutexWait(c->matrix->mutex) != 0)
        ret = 2;
    else {
        ret = sAmx_FindLinkedInput(c->matrix, c, &in);
        if (ret == 0 && in != 0 && in->fn != 0)
            ret = in->fn(in, in->arg, a, b);
        if (StarRec_PAL_MutexSignal(c->matrix->mutex) != 0)
            ret = 2;
    }
    return ret;
}
