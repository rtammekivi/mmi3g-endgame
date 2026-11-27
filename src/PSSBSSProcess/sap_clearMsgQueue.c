/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sap.h"

extern const char msg_reset_failed[] __asm__("s_083838a0");

void sap_clearMsgQueue(struct sap *self)
{
    int status[3];
    struct sap_qmsg *msg;

    if (self->queue == 0)
        return;
    for (MsgQueue_GetStatus(self->queue, status); status[0] > 0; MsgQueue_GetStatus(self->queue, status)) {
        MsgQueue_ReceiveMsg(self->queue, &msg);
        internStarRec_PAL_free(msg->data);
        msg->data = 0;
        msg->len = 0;
        internStarRec_PAL_free(msg);
        msg = 0;
    }
    if (MsgQueue_Reset(self->queue) != 0)
        sap_trace(3, self->module, msg_reset_failed);
}
