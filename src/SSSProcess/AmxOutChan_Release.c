/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

int FUN_080f320c(struct AmxMatrix *m, char *body);

int AmxOutChan_Release(struct AmxOutChan *c, char *body) __asm__("FUN_080f5b0c");

int AmxOutChan_Release(struct AmxOutChan *c, char *body)
{
    int ret = 0;

    if (c == 0)
        ret = 1;
    else if (body == 0)
        ret = 1;
    else if (StarRec_PAL_MutexWait(c->matrix->mutex) != 0)
        ret = 2;
    else {
        ret = FUN_080f320c(c->matrix, body);
        if (StarRec_PAL_MutexSignal(c->matrix->mutex) != 0)
            ret = 2;
    }
    return ret;
}
