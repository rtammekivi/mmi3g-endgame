/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int SttsOutput_Close(struct SttsOutput *out)
{
    int ret = 0;

    if (out == 0) {
        ret = 1;
    } else if (StarRec_PAL_MutexWait(out->mutex) != 0) {
        ret = 10;
    } else {
        if (out->text != 0) {
            if (out->stts != 0) {
                if (STTS_SetOptions(d_0817f9f0, out->stts, out->text) != 0)
                    ret = 10;
            } else {
                ret = 1;
            }
            internStarRec_PAL_free(out->text);
            out->text = 0;
            if (StarRec_PAL_SemaSignal(out->sema) != 0)
                ret = 10;
        } else if (out->pending == 1) {
            if (STTS_GetOptions(d_0817f9f0, out->stts, out->data, 512) != 0)
                ret = 10;
            out->pending = 0;
            if (StarRec_PAL_SemaSignal(out->sema) != 0)
                ret = 10;
        }
        if (StarRec_PAL_MutexSignal(out->mutex) != 0)
            ret = 10;
    }
    return ret;
}
