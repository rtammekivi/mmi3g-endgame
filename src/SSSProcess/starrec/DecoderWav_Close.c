/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "codecs.h"

struct QueueStatus {
    int count;
    int f4[2];
};

struct WavFormat {
    int f0;
    int rate;
};

struct DecoderWavInstance {
    struct DecoderWav codec;
    int f60[2];
    void *converter;
    struct WavFormat *format;
};

int StarRec_SRC_Write_open(void **converter, struct WavFormat *format);
int StarRec_SRC_Write_close(void **converter);
int StarRec_PAL_SemaTryWait(void *sema);
int MsgQueue_GetStatus(void *queue, struct QueueStatus *status);
int MsgQueue_ReceiveMsg(void *queue, void **msg);
void *memset(void *p, int c, unsigned int size);
int DecoderWav_FireCallback(struct DecoderWav *codec, void **msg, int event) __asm__("FUN_0809ef98");

int DecoderWav_Close(struct DecoderWav *codec)
{
    int ret = 0;
    int event = 0;
    int last = 2;
    struct QueueStatus status;
    void *msg = 0;
    int i;
    int rate;
    struct DecoderWavInstance *instance;

    memset(&status, 0, sizeof(status));
    if (codec == 0)
        ret = 1;
    else if (codec->state != 3 && codec->state != 4)
        ret = 2;
    else if (MsgQueue_GetStatus(codec->queue, &status) != 0)
        ret = 10;
    else {
        if (codec->state == 4) {
            event = 3;
            last = 4;
        }
        if (status.count != 0) {
            for (i = 0; i < status.count && ret == 0; i++) {
                if (MsgQueue_ReceiveMsg(codec->queue, &msg) != 0)
                    ret = 10;
                else if (msg != 0)
                    ret = DecoderWav_FireCallback(codec, &msg, event);
            }
        }
        if (ret == 0) {
            ret = DecoderWav_FireCallback(codec, &codec->output, last);
            if (ret == 0) {
                codec->output = 0;
                codec->callback = 0;
                codec->callbackArg = 0;
                codec->readHeader = 0;
                codec->header = (void *)1;
                codec->state = 0;
                codec->f8[0] = 0;
                codec->f8[1] = 0;
                while (StarRec_PAL_SemaTryWait(codec->sema) != 1)
                    ;
                instance = (struct DecoderWavInstance *)codec;
                if (instance->converter != 0) {
                    rate = instance->format->rate;
                    if (rate != 11025) {
                        instance->format->rate = 11025;
                        if (StarRec_SRC_Write_close(&instance->converter) != 0)
                            ret = 10;
                        else if (StarRec_SRC_Write_open(&instance->converter, instance->format) != 0) {
                            ret = 10;
                            instance->format->rate = rate;
                            StarRec_SRC_Write_open(&instance->converter, instance->format);
                        }
                    }
                }
            }
        }
    }
    return ret;
}
