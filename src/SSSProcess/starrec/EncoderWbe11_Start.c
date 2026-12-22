/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "codecs.h"

int EncoderWbe11_Start(struct EncoderWbe11 *codec, void *output, void *callback, void *callbackArg)
{
    int ret = 0;

    if (codec == 0 || output == 0 || callback == 0 || callbackArg == 0)
        ret = 1;
    else if (codec->threaded != 1)
        ret = 8;
    else if (StarRec_PAL_MutexWait(codec->mutex) != 0)
        ret = 8;
    else {
        if (codec->state != CODEC_IDLE) {
            ret = 2;
            StarRec_PAL_MutexSignal(codec->mutex);
        } else {
            codec->output = output;
            codec->callback = callback;
            codec->callbackArg = callbackArg;
            codec->state = CODEC_STARTED;
            if (StarRec_PAL_MutexSignal(codec->mutex) != 0)
                ret = 8;
        }
    }
    return ret;
}
