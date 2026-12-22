/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int StarRec_PAL_SemaInit(void **sema, int count);
int StarRec_PAL_ThreadInit(void **thread, const char *name, int prio);
int StarRec_PAL_ThreadCreate(void *thread, void *(*fn)(void *arg), void *arg);
int MsgQueue_Init(void **queue, unsigned int size);
int SaopFormat_Create(struct SaopFormat **out) __asm__("FUN_08091e38");
int SaopEndCb_Create(struct SaopCb **out, void *owner) __asm__("FUN_080f7af8");

extern char s_08156ba4[];

int SaopDevice_Create(struct SaopDevice **out, struct SaopDbgInfo *dbg, int encoding, const char *name,
                      unsigned int channels, int layout, unsigned int sampleRate, unsigned int outRate,
                      unsigned int frames, int type, unsigned int latency, unsigned int fade)
{
    int ret = 0;
    struct SaopDevice *dev = 0;
    unsigned int i;

    if (out == 0 || *out != 0 || encoding == 2 || name == 0 || channels == 0 || channels > 100 || layout == 2 ||
        sampleRate == 0 || sampleRate > 96000 || outRate < 8000 || outRate > 96000 || frames < 3 || frames > 1024 ||
        type == SAOP_DEVICE_TYPE_INVALID || latency < 2 || latency > 100 || fade > 10000)
        ret = 1;
    else {
        dev = internStarRec_PAL_calloc(1, sizeof(*dev));
        if (dev == 0 || (dev->ids = internStarRec_PAL_calloc(channels, sizeof(*dev->ids))) == 0 ||
            (dev->dataCbs = internStarRec_PAL_calloc(channels, sizeof(*dev->dataCbs))) == 0 ||
            (dev->q.chunks = internStarRec_PAL_calloc(frames, sizeof(*dev->q.chunks))) == 0 ||
            (dev->q.msgs = internStarRec_PAL_calloc(frames, sizeof(*dev->q.msgs))) == 0)
            ret = 2;
        else if (StarRec_PAL_MutexInit(&dev->mutex) != 0)
            ret = 7;
        else if (StarRec_PAL_SemaInit(&dev->sema, 0) != 0)
            ret = 7;
        else if (SaopFormat_Create(&dev->format) != 0)
            ret = 7;
        else if (SaopFormat_Set(dev->format, encoding, channels, layout, sampleRate, outRate, frames) != 0)
            ret = 7;
        else if (dynstring_init(&dev->name) != 0)
            ret = 7;
        else if (dynstring_append(dev->name, name) != 0)
            ret = 7;
        else if (SaopEndCb_Create(&dev->endCb, dev) != 0)
            ret = 7;
        else if (MsgQueue_Init(&dev->q.queue, frames) != 0)
            ret = 7;
        else if (StarRec_PAL_ThreadInit(&dev->q.thread, s_08156ba4, 3) != 0)
            ret = 7;
        else if (StarRec_PAL_ThreadCreate(dev->q.thread, SaopDevice_ThreadMain, dev) != 0)
            ret = 7;
        else {
            dev->dbg = dbg;
            dev->audioOut = 0;
            dev->type = type;
            dev->latency = latency;
            dev->f32 = 0;
            dev->channels = channels;
            dev->f36 = 0;
            dev->f40 = 0;
            dev->f44 = 0;
            if (fade != 0) {
                dev->f32 = (unsigned int)(fade * (outRate / 1000.0)) + 1;
                dev->f44 = 0xffffffffU / dev->f32;
            }
            dev->q.running = 0;
            dev->q.index = 0;
            dev->q.count = frames;
            for (i = 0; i < frames && ret == 0; i++) {
                if (SaopChunk_Create(&dev->q.chunks[i], dev, channels, sampleRate) != 0)
                    ret = 7;
            }
            if (ret == 0) {
                *out = dev;
                dev = 0;
            }
        }
        if (dev != 0)
            SaopDevice_Free(&dev);
    }
    return ret;
}
