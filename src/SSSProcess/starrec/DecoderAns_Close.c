/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "codecs.h"

struct QueueStatus {
    int count;
    int f4[2];
};

int StarRec_PAL_SemaTryWait(void *sema);
int MsgQueue_GetStatus(void *queue, struct QueueStatus *status);
int MsgQueue_ReceiveMsg(void *queue, void **msg);
void *memset(void *p, int c, unsigned int size);
int DecoderANS_FireCallback(struct DecoderAns *codec, void **msg, int event) __asm__("FUN_080a1088");

int DecoderAns_Close(struct DecoderAns *codec)
{
    int ret = 0;
    int event = 0;
    int last = 2;
    struct QueueStatus status;
    void *msg = 0;
    int i;

    memset(&status, 0, sizeof(status));
    if (codec == 0 || codec->queue == 0 || codec->sema == 0)
        ret = 1;
    else {
        if (codec->state != 3 && codec->state != 4)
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
                        ret = DecoderANS_FireCallback(codec, &msg, event);
                }
            }
        }
        if (ret == 0) {
            ret = DecoderANS_FireCallback(codec, &codec->output, last);
            if (ret == 0) {
                codec->output = 0;
                codec->callback = 0;
                codec->callbackArg = 0;
                codec->state = 0;
                codec->readHeader = 0;
                while (StarRec_PAL_SemaTryWait(codec->sema) != 1)
                    ;
            }
        }
    }
    return ret;
}
