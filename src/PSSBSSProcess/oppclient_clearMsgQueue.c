/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "oppclient.h"

void oppclient_clearMsgQueue(struct oppclient *self)
{
    int status[3];
    struct oppclient_qmsg *msg;

    if (self == 0 || self->queue == 0)
        return;
    for (MsgQueue_GetStatus(self->queue, status); status[0] > 0; MsgQueue_GetStatus(self->queue, status)) {
        MsgQueue_ReceiveMsg(self->queue, &msg);
        internStarRec_PAL_free(msg->data);
        msg->data = 0;
        msg->len = 0;
        internStarRec_PAL_free(msg);
        msg = 0;
    }
    MsgQueue_Reset(self->queue);
}
