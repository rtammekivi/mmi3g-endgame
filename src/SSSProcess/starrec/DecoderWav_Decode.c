/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "codecs.h"

int DecoderWav_Decode(void *handle, void *data)
{
    int ret = 0;
    struct DecoderWav *codec = handle;

    if (handle == 0 || data == 0)
        ret = 1;
    else if (codec->threaded != 1)
        ret = 10;
    else {
        if (StarRec_PAL_MutexWait(codec->mutex) != 0)
            ret = 10;
        if (codec->state == CODEC_ABORTED)
            {
            if (StarRec_PAL_MutexSignal(codec->mutex) != 0)
                ret = 10;
            else
                ret = 9;
        }
        if (ret != 0)
            return ret;
        if (codec->state != CODEC_STARTED && codec->state != CODEC_RUNNING) {
            ret = 2;
            StarRec_PAL_MutexSignal(codec->mutex);
        } else {
            switch (MsgQueue_TrySendMsg(codec->queue, data, 0)) {
            case 0:
                if (codec->state != CODEC_RUNNING)
                    codec->state = CODEC_RUNNING;
                break;
            case 4:
                ret = 10;
                break;
            default:
                ret = 10;
                break;
            }
            if (StarRec_PAL_MutexSignal(codec->mutex) != 0)
                ret = 10;
        }
    }
    return ret;
}
