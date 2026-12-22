/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "codecs.h"

struct QueueStatus {
    int count;
    int f4[2];
};

int MsgQueue_GetStatus(void *queue, struct QueueStatus *status);
int MsgQueue_ReceiveMsg(void *queue, void **msg);
void *memset(void *p, int c, unsigned int size);
int DecoderANS_FireCallback_2(struct EncoderAns *codec, void **msg, int event) __asm__("FUN_080a1f90");

int EncoderAns_Close(struct EncoderAns *codec)
{
    int ret = 0;
    int event = 0;
    int last = 2;
    struct QueueStatus status;
    void *msg = 0;
    int i;

    memset(&status, 0, sizeof(status));
    if (codec == 0 || codec->queue == 0)
        ret = 1;
    else {
        if (MsgQueue_GetStatus(codec->queue, &status) != 0)
            ret = 8;
        else {
            if (codec->state == 4) {
                event = 3;
                last = 4;
            }
            if (status.count != 0) {
                for (i = 0; i < status.count && ret == 0; i++) {
                    if (MsgQueue_ReceiveMsg(codec->queue, &msg) != 0)
                        ret = 8;
                    else if (msg != 0)
                        ret = DecoderANS_FireCallback_2(codec, &msg, event);
                }
            }
        }
        if (ret == 0) {
            ret = DecoderANS_FireCallback_2(codec, &codec->output, last);
            if (ret == 0) {
                codec->output = 0;
                codec->callback = 0;
                codec->callbackArg = 0;
                codec->state = 0;
                codec->headerWritten = 0;
                codec->outputSet = 0;
            }
        }
    }
    return ret;
}
