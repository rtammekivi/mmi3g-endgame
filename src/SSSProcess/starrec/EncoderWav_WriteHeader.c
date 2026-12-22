/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "codecs.h"

extern const unsigned char wav_header[] __asm__("d_0818069c");

static inline int WriteWavHeader(struct EncoderWav *codec)
{
    int ret = 0;
    unsigned int written = 0;

    if (StarRec_IoWrite(codec->output, wav_header, 44, &written) != 0)
        ret = 8;
    else
        codec->headerWritten = 1;
    return ret;
}

int EncoderWav_WriteHeader(struct EncoderWav *codec)
{
    int ret = 0;

    if (codec == 0)
        ret = 1;
    else if (codec->threaded != 1)
        ret = 8;
    else if (StarRec_PAL_MutexWait(codec->mutex) != 0)
        ret = 8;
    else {
        if (codec->state != CODEC_STARTED) {
            ret = 2;
            StarRec_PAL_MutexSignal(codec->mutex);
        } else {
            ret = WriteWavHeader(codec);
            if (StarRec_PAL_MutexSignal(codec->mutex) != 0)
                ret = 8;
        }
    }
    return ret;
}
