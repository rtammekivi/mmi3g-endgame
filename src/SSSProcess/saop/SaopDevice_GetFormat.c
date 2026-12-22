/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int SaopDevice_GetFormat(struct SaopDevice *dev, int *encoding, unsigned int *channels, int *layout,
                         unsigned int *sampleRate, unsigned int *outRate, unsigned int *frames, int *latency)
{
    int ret = 0;

    if (dev == 0)
        ret = 3;
    else {
        if (latency != 0)
            *latency = dev->latency;
        if (SaopFormat_Get(dev->format, encoding, channels, layout, sampleRate, outRate, frames) != 0)
            ret = 7;
    }
    return ret;
}
