/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

int sAmxInputChannel_MsgAlloc(struct AmxInChan *c, int type, AmxReleaseFn release, void *arg, char **body, unsigned int len) __asm__("FUN_080f42d8");

int AmxInChan_Alloc(struct AmxInChan *c, int type, AmxReleaseFn release, void *arg, char **body, unsigned int len) __asm__("FUN_080f4360");

int AmxInChan_Alloc(struct AmxInChan *c, int type, AmxReleaseFn release, void *arg, char **body, unsigned int len)
{
    int ret = 1;

    if (c != 0 && c->matrix != 0) {
        ret = 2;
        if (StarRec_PAL_MutexWait(c->matrix->mutex) == 0) {
            ret = sAmxInputChannel_MsgAlloc(c, type, release, arg, body, len);
            if (StarRec_PAL_MutexSignal(c->matrix->mutex) != 0)
                ret = 2;
        }
    }
    return ret;
}
