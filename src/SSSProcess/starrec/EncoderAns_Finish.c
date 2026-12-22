/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "codecs.h"

int EncoderAns_Finish(struct EncoderAns *codec)
{
    int ret = 0;

    if (codec == 0)
        ret = 1;
    else if (codec->queue == 0)
        ret = 1;
    else if (codec->mutex == 0)
        ret = 1;
    else if (codec->threaded != 1)
        ret = 8;
    else if (StarRec_PAL_MutexWait(codec->mutex) != 0)
        ret = 8;
    else {
        if (codec->state != CODEC_RUNNING)
            ret = 2;
        else {
            codec->state = CODEC_FINISHING;
            if (MsgQueue_SendMsg(codec->queue, 0, 0) != 0)
                ret = 8;
        }
        if (StarRec_PAL_MutexSignal(codec->mutex) != 0)
            ret = 8;
    }
    return ret;
}
