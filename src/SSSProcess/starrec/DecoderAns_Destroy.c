/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "codecs.h"

struct DecoderAnsInstance {
    void *queue;
    int f4[3];
    int mode;
    int f20;
    void *thread;
    int f28;
    void *mutex;
    void *ready;
    int f40;
    int running;
    void *done;
    int f52;
    void *format;
    void *buffer;
};

int MsgQueue_SendMsg(void *queue, void *msg, int prio);
int MsgQueue_DeInit(void **queue);
int StarRec_PAL_SemaSignal(void *sema);
int StarRec_PAL_SemaDeInit(void **sema);
int StarRec_PAL_MutexDeInit(void **mutex);
int StarRec_PAL_ThreadWait(void *thread, int *status);
int StarRec_PAL_ThreadDeInit(void **thread);
int DecoderAns_Destroy(struct DecoderAnsInstance **handle) __asm__("FUN_080a1e68");

int DecoderAns_Destroy(struct DecoderAnsInstance **handle)
{
    int ret = 0;
    int status = 0;
    struct DecoderAnsInstance *codec;

    if (handle == 0 || *handle == 0 || (codec = *handle)->mutex == 0)
        ret = 1;
    else {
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
            if (StarRec_PAL_ThreadWait(codec->thread, &status) != 0 || StarRec_PAL_ThreadDeInit(&codec->thread) != 0)
                ret = 10;
            if (MsgQueue_DeInit(&codec->queue) != 0)
                ret = 10;
            if (StarRec_PAL_SemaDeInit(&codec->ready) != 0)
                ret = 10;
            if (StarRec_PAL_MutexDeInit(&codec->mutex) != 0)
                ret = 10;
            if (codec->done != 0)
                StarRec_PAL_SemaDeInit(&codec->done);
            if (codec->format != 0) {
                internStarRec_PAL_free(codec->format);
                codec->format = 0;
            }
            if (codec->buffer != 0) {
                internStarRec_PAL_free(codec->buffer);
                codec->buffer = 0;
            }
            internStarRec_PAL_free(codec);
        }
    }
    return ret;
}
