/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

void *SaopDevice_ThreadMain(void *arg)
{
    int i = 0;
    struct SaopDevice *dev = 0;
    struct SaopChunkMsg *msg = 0;
    int status[3];
    int stop = 0;

    if (arg != 0) {
        dev = arg;
        do {
            if (MsgQueue_ReceiveMsg(dev->q.queue, &msg) == 0 && msg != 0) {
                switch (msg->type) {
                case 1:
                    msg->type = 0;
                    StarRec_PAL_msleep(5);
                    SaopChunk_Done(msg->chunk);
                    msg->chunk = 0;
                    break;
                case 2:
                    msg->type = 0;
                    if (MsgQueue_GetStatus(dev->q.queue, status) == 0) {
                        for (i = 0; i < status[0]; i++) {
                            msg = 0;
                            if (MsgQueue_ReceiveMsg(dev->q.queue, &msg) == 0 && msg != 0) {
                                SaopChunk_Done(msg->chunk);
                                msg->type = 0;
                                msg->chunk = 0;
                            }
                        }
                    }
                    StarRec_PAL_SemaSignal(dev->sema);
                    break;
                case 3:
                    msg->type = 0;
                    stop = 1;
                    break;
                default:
                    stop = 1;
                    break;
                }
                msg = 0;
            }
        } while (stop != 1);
    }
    return 0;
}
