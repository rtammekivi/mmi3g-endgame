/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int SaopDevice_Open(struct SaopDevice *dev)
{
    int ret = 0;
    int encoding = 2;
    unsigned int channels = 0;
    int layout = 2;
    unsigned int sampleRate = 0;
    unsigned int outRate = 0;
    unsigned int frames = 0;
    int mode;
    int interleaved = 1;
    struct SaopAudioOutConfig config;

    if (dev == 0)
        ret = 3;
    else if (dev->format == 0)
        ret = 7;
    else if (dev->audioOut == 0) {
        if (SaopFormat_Get(dev->format, &encoding, &channels, &layout, &sampleRate, &outRate, &frames) != 0)
            ret = 7;
        else if (encoding == 0)
            ret = 7;
        else if (encoding != 1)
            ret = 7;
        else {
            mode = dev->type == 1;
            switch (layout) {
            case 0:
                interleaved = 0;
                break;
            case 1:
                break;
            default:
                ret = 7;
                break;
            }
            if (ret == 0) {
                StarRec_PAL_memset(&config, 0, sizeof(config));
                config.mode = mode;
                config.channels = channels;
                config.sampleRate = outRate;
                config.frames = frames;
                config.encoding = sampleRate;
                config.bufferSize = 0x10000;
                config.name = *dev->name;
                config.blocking = interleaved;
                if (StarRec_PAL_AudioOut_Open_Device(&dev->audioOut, &config) != 0)
                    ret = 7;
            }
        }
    }
    return ret;
}
