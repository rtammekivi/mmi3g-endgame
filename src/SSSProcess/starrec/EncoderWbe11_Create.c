/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "codecs.h"

void *StarRec_SRC_AddrOfMedFilterParamSet(void);
int StarRec_PAL_MutexInit(void **mutex);
int StarRec_PAL_MutexDeInit(void **mutex);
int StarRec_PAL_SemaInit(void **sema, int count);
int StarRec_PAL_SemaDeInit(void **sema);
int StarRec_PAL_SemaWait(void *sema);
int StarRec_PAL_ThreadInit(void **thread, const char *name, int prio);
int StarRec_PAL_ThreadDeInit(void **thread);
int StarRec_PAL_ThreadCreate(void *thread, void *(*fn)(void *arg), void *arg);
int MsgQueue_Init(void *queue, int size);
int MsgQueue_DeInit(void *queue);
void *EncoderWbe11_Thread(void *arg) __asm__("FUN_080a3d68");
int EncoderWbe11_Create(struct EncoderWbe11 **out, struct CodecConfig *config) __asm__("FUN_080a4244");

extern char s_0815e918[];

int EncoderWbe11_Create(struct EncoderWbe11 **out, struct CodecConfig *config)
{
    int ret = 0;
    struct EncoderWbe11 *codec = 0;
    struct CodecRates *rates;

    if (out == 0 || config == 0) {
        ret = 1;
    } else {
        codec = internStarRec_PAL_calloc(1, sizeof(*codec));
        if (codec == 0) {
            ret = 3;
        } else {
            codec->config = config;
            codec->state = CODEC_IDLE;
            codec->threaded = 0;
            codec->callback = 0;
            codec->callbackArg = 0;
            codec->output = 0;
            codec->src = 0;
            rates = internStarRec_PAL_calloc(1, sizeof(*rates));
            codec->rates = rates;
            if (rates == 0) {
                ret = 3;
            } else {
                rates->f0 = 0;
                rates->input = 22050;
                rates->output = 11025;
                rates->f16 = 0x400;
                rates->f20 = 0xf0;
                rates->f12 = 0x10000;
                rates->f24 = 2;
                rates->filter = StarRec_SRC_AddrOfMedFilterParamSet();
                codec->rates->f28 = -1;
                codec->buffer = internStarRec_PAL_calloc(0xf0, sizeof(short));
                if (codec->buffer == 0)
                    ret = 3;
                else if (StarRec_PAL_MutexInit(&codec->mutex) != 0)
                    ret = 8;
                else if (StarRec_PAL_SemaInit(&codec->sema, 0) != 0)
                    ret = 8;
                else if (StarRec_PAL_SemaInit(&codec->started, 0) != 0)
                    ret = 8;
                else if (MsgQueue_Init(codec, codec->config->queueSize) != 0)
                    ret = 8;
                else if (StarRec_PAL_ThreadInit(&codec->thread, s_0815e918, 3) != 0)
                    ret = 8;
                else if (StarRec_PAL_ThreadCreate(codec->thread, EncoderWbe11_Thread, codec) != 0)
                    ret = 8;
                else if (StarRec_PAL_SemaWait(codec->started) != 0)
                    ret = 8;
                else if (codec->threaded != 1)
                    ret = 8;
                else
                    *out = codec;
            }
        }
    }
    if (ret != 0) {
        if (codec != 0) {
            if (codec->rates != 0) {
                internStarRec_PAL_free(codec->rates);
                codec->rates = 0;
            }
            if (codec->buffer != 0) {
                internStarRec_PAL_free(codec->buffer);
                codec->buffer = 0;
            }
            if (codec->mutex != 0)
                StarRec_PAL_MutexDeInit(&codec->mutex);
            if (codec->sema != 0)
                StarRec_PAL_SemaDeInit(&codec->sema);
            if (codec->started != 0)
                StarRec_PAL_SemaDeInit(&codec->started);
            if (codec->queue != 0)
                MsgQueue_DeInit(codec);
            if (codec->thread != 0)
                StarRec_PAL_ThreadDeInit(&codec->thread);
            internStarRec_PAL_free(codec);
            if (out != 0)
                *out = 0;
        }
    }
    return ret;
}
