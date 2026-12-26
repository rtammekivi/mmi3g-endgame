/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saip.h"

struct PalAudioInParam {
    int mode;
    unsigned int channels;
    int sampleRate;
    int bufferSize;
    int frameSize;
    int f20;
    const char *id;
    int captureMode;
    void *cb;
    void *cbData;
};

int StarRec_PAL_AudioIn_Open_Device(void **dev, struct PalAudioInParam *p);

int SAIPDevCBData_OpenPAL(struct SAIPDevCBData *d, void *cb, void **out)
{
    int ret = 1;
    void *dev = 0;
    struct PalAudioInParam p;
    int err = 0;

    if (d == 0 || cb == 0 || out == 0)
        ret = 4;
    else {
        StarRec_PAL_memset(&p, 0, sizeof(p));
        if (d->flags == 0)
            p.mode = 0;
        else if (d->flags == 1)
            p.mode = 1;
        else
            ret = 6;
        p.channels = d->channelCnt;
        p.sampleRate = d->sampleRate;
        p.bufferSize = d->bufferSize;
        p.frameSize = d->frameSize;
        p.f20 = 0x10000;
        p.id = d->id;
        p.captureMode = d->captureMode;
        p.cb = cb;
        p.cbData = d;
        if (ret == 1) {
            err = StarRec_PAL_AudioIn_Open_Device(&dev, &p);
            if (err != 0) {
                dev = 0;
                ret = 7;
            }
        }
        *out = dev;
    }
    return ret;
}
