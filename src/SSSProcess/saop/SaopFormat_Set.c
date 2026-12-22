/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int SaopFormat_Set(struct SaopFormat *f, int encoding, unsigned int channels, int layout, unsigned int sampleRate,
                   unsigned int outRate, unsigned int frames)
{
    int ret = 0;

    if (f == 0)
        ret = 3;
    else if (encoding == 2 || channels == 0 || channels > 100 || layout == 2 || sampleRate == 0 || sampleRate > 96000 || outRate < 8000 || outRate > 96000 || frames < 3 || frames > 1024)
        ret = 1;
    else {
        f->encoding = encoding;
        f->channels = channels;
        f->layout = layout;
        f->sampleRate = sampleRate;
        f->outRate = outRate;
        f->frames = frames;
    }
    return ret;
}
