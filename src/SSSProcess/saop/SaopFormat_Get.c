/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int SaopFormat_Get(struct SaopFormat *f, int *encoding, unsigned int *channels, int *layout, unsigned int *sampleRate,
                   unsigned int *outRate, unsigned int *frames)
{
    int ret = 0;

    if (f == 0)
        ret = 3;
    else {
        if (encoding != 0)
            *encoding = f->encoding;
        if (channels != 0)
            *channels = f->channels;
        if (layout != 0)
            *layout = f->layout;
        if (sampleRate != 0)
            *sampleRate = f->sampleRate;
        if (outRate != 0)
            *outRate = f->outRate;
        if (frames != 0)
            *frames = f->frames;
    }
    return ret;
}
