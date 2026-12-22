/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "codecs.h"

struct DecoderWavInstance {
    void *queue;
    int f4[6];
    int mode;
    int f32[2];
    void *thread;
    void *mutex;
    void *ready;
    int f52;
    int running;
    int f60;
    void *done;
    int f68;
    void *output;
    void *format;
};

int MsgQueue_SendMsg(void *queue, void *msg, int prio);
int MsgQueue_DeInit(void **queue);
int StarRec_PAL_SemaSignal(void *sema);
int StarRec_PAL_SemaDeInit(void **sema);
int StarRec_PAL_MutexDeInit(void **mutex);
int StarRec_PAL_ThreadWait(void *thread, int *status);
int StarRec_PAL_ThreadDeInit(void **thread);
int DecoderWav_Destroy(struct DecoderWavInstance **handle) __asm__("FUN_0809ff1c");

int DecoderWav_Destroy(struct DecoderWavInstance **handle)
{
    int ret = 0;
    int status = 0;
    struct DecoderWavInstance *codec;

    if (handle == 0 || *handle == 0)
        ret = 1;
    else {
        codec = *handle;
        if (StarRec_PAL_MutexWait(codec->mutex) != 0)
            ret = 10;
        else if (codec->running != 0) {
            ret = 2;
            StarRec_PAL_MutexSignal(codec->mutex);
        } else {
            codec->running = 5;
            if (codec->mode == 1) {
                if (MsgQueue_SendMsg(codec->queue, 0, 0) != 0 || StarRec_PAL_SemaSignal(codec->ready) != 0)
                    ret = 10;
            }
            if (StarRec_PAL_MutexSignal(codec->mutex) != 0)
                ret = 10;
        }
        if (ret == 0) {
            if (StarRec_PAL_ThreadWait(codec->thread, &status) != 0
                || StarRec_PAL_ThreadDeInit(&codec->thread) != 0
                || MsgQueue_DeInit(&codec->queue) != 0
                || StarRec_PAL_SemaDeInit(&codec->ready) != 0
                || StarRec_PAL_MutexDeInit(&codec->mutex) != 0)
                ret = 10;
            else {
                if (codec->done != 0)
                    StarRec_PAL_SemaDeInit(&codec->done);
                if (codec->output != 0) {
                    internStarRec_PAL_free(codec->output);
                    codec->output = 0;
                }
                if (codec->format != 0) {
                    internStarRec_PAL_free(codec->format);
                    codec->format = 0;
                }
                internStarRec_PAL_free(codec);
                *handle = 0;
            }
        }
    }
    return ret;
}
