/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "codecs.h"

int EncoderWav_SetOutput(struct EncoderWav *codec, void *output)
{
    int ret = 0;

    if (codec == 0)
        ret = 1;
    else if (codec->threaded != 1)
        ret = 8;
    else if (StarRec_PAL_MutexWait(codec->mutex) != 0)
        ret = 8;
    else {
        if (codec->state == CODEC_ABORTED)
            {
            if (StarRec_PAL_MutexSignal(codec->mutex) != 0)
                ret = 8;
            else
                ret = 7;
        }
        else if (codec->state != CODEC_STARTED && codec->state != CODEC_FINISHING) {
            ret = 2;
            StarRec_PAL_MutexSignal(codec->mutex);
        } else {
            if (codec->headerWritten == 1) {
                StarRec_PAL_MutexSignal(codec->mutex);
                ret = 8;
            } else {
                codec->output = output;
                if (StarRec_PAL_SemaSignal(codec->sema) != 0)
                    ret = 8;
                if (StarRec_PAL_MutexSignal(codec->mutex) != 0)
                    ret = 8;
            }
        }
    }
    return ret;
}
