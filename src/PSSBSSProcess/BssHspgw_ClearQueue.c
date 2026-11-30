/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bsshspgw.h"

void BssHspgw_ClearQueue(struct BssHspgwConn *c)
{
    int status[3];
    struct BssHspgwQMsg *msg;

    if (c != 0 && c->queue != 0) {
        for (MsgQueue_GetStatus(c->queue, status); status[0] > 0; MsgQueue_GetStatus(c->queue, status)) {
            MsgQueue_ReceiveMsg(c->queue, &msg);
            internStarRec_PAL_free(msg->data);
            msg->data = 0;
            msg->len = 0;
            internStarRec_PAL_free(msg);
            msg = 0;
        }
        MsgQueue_Reset(c->queue);
    }
}
