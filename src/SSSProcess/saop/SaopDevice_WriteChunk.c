/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

void *StarRec_PAL_memmove(void *d, const void *s, unsigned int n);
int StarRec_PAL_AudioOut_Write(void *out, void *samples, unsigned int count, void *callback, void *arg);

extern char s_08156bb4[], s_08156bc0[];

static inline int SaopDevice_NeedsFade(struct SaopDevice *dev, short *samples, unsigned int count)
{
    unsigned int found = 0;
    unsigned int i;

    if ((dev != 0 || samples != 0 || count != 0) && dev->f36 != 0 && dev->f44 != 0) {
        if (dev->f40 != 0)
            found = 1;
        else {
            for (i = 0; i < count && !found; ) {
                if (samples[i] != 0)
                    found = 1;
                else
                    i++;
            }
        }
    }
    return found;
}

static inline void SaopDevice_FadeChannel(struct SaopDevice *dev, short *samples, unsigned int count)
{
    unsigned int left;
    unsigned int gain;
    unsigned int step;
    unsigned int i = 0;

    if (dev != 0 || samples != 0 || count != 0) {
        left = dev->f36;
        gain = dev->f40;
        step = dev->f44;
        while (left != 0 && i < count) {
            *samples = *samples * (gain >> 16) >> 16;
            samples++;
            gain += step;
            left--;
            i++;
        }
    }
}

int SaopDevice_WriteChunk(struct SaopDevice *dev)
{
    int ret = 0;
    unsigned int max = 0;
    unsigned int frames = 0;
    short *samples = 0;
    unsigned int *sizes = 0;
    unsigned int i;
    unsigned int k;
    int err;

    if (dev == 0)
        ret = 3;
    else if (dev->format == 0 || dev->audioOut == 0 || dev->q.chunks == 0 || dev->q.chunks[dev->q.index] == 0)
        ret = 7;
    else if (SaopFormat_Get(dev->format, 0, 0, 0, &frames, 0, 0) != 0)
        ret = 7;
    else if (SaopChunk_Queue(dev->q.chunks[dev->q.index], &samples, &sizes) != 0)
        ret = 7;
    else {
        for (i = 0; i < dev->channels; i++) {
            if (max < sizes[i])
                max = sizes[i];
        }
        if (max == 0)
            ret = 7;
        else {
            if (SaopDevice_NeedsFade(dev, samples, frames * dev->channels) == 1) {
                for (i = 0; i < dev->channels; i++)
                    SaopDevice_FadeChannel(dev, samples + i * frames, max);
                dev->f40 += dev->f44 * max;
                dev->f36 = dev->f36 < max ? 0 : dev->f36 - max;
            }
            if (frames > max) {

                for (i = 1; i < dev->channels; i++)
                    StarRec_PAL_memmove(samples + i * max, samples + frames * i, max * 2);
            }
            for (k = 0; k < dev->channels; k++) {
                if (dev->ids[k] != 0)
                    SaopDbgInfo_Trace(dev->dbg, 5, s_08156bb4, dev->ids[k], max * 2, samples + k * max);
            }
            err = StarRec_PAL_AudioOut_Write(dev->audioOut, samples, max * dev->channels, SaopChunk_PlayedCallBack,
                                             dev->q.chunks[dev->q.index]);
            for (k = 0; k < dev->channels; k++) {
                if (dev->ids[k] != 0)
                    SaopDbgInfo_Trace(dev->dbg, 5, s_08156bc0, dev->ids[k], 0, 0);
            }
            if (err != 0)
                ret = 7;
            else if (dev->q.index < dev->q.count - 1)
                dev->q.index++;
            else
                dev->q.index = 0;
        }
    }
    return ret;
}
