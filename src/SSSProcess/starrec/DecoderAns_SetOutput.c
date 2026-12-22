/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "codecs.h"

int DecoderAns_SetOutput(struct DecoderAns *codec, void *output)
{
    int ret = 0;

    if (codec == 0)
        ret = 1;
    else if (codec->mutex == 0)
        ret = 1;
    else if (output == 0)
        ret = 1;
    else if (codec->threaded != 1)
        ret = 10;
    else if (StarRec_PAL_MutexWait(codec->mutex) != 0)
        ret = 10;
    else {
        if (codec->state == CODEC_ABORTED)
            {
            if (StarRec_PAL_MutexSignal(codec->mutex) != 0)
                ret = 10;
            else
                ret = 9;
        }
        else if (codec->state != CODEC_RUNNING && codec->state != CODEC_FINISHING) {
            ret = 2;
            StarRec_PAL_MutexSignal(codec->mutex);
        } else {
            if (codec->output != 0) {
                StarRec_PAL_MutexSignal(codec->mutex);
                ret = 10;
            } else {
                codec->output = output;
                if (StarRec_PAL_SemaSignal(codec->sema) != 0)
                    ret = 10;
                if (StarRec_PAL_MutexSignal(codec->mutex) != 0)
                    ret = 10;
            }
        }
    }
    return ret;
}
