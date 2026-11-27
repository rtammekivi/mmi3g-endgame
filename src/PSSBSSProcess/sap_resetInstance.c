/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sap.h"

extern const char msg_reset_failed[] __asm__("s_083838f4");

void sap_resetInstance(struct sap *self)
{
    unsigned i;

    if (self == 0)
        return;
    self->f60 = 1;
    self->state = 0;
    self->f12 = 0;
    self->io = 0;
    self->rcodec = 0;
    self->wcodec = 0;
    self->data = 0;
    self->buf = 0;
    internStarRec_PAL_free(self->buf);
    self->buf = 0;
    internStarRec_PAL_free(self->data);
    self->data = 0;
    for (i = 0; i < 5; i++) {
        if (self->pending[i] != 0)
            GCFStruct_FreeGCFStruct(self->pending[i]);
        self->pending[i] = 0;
    }
    sap_clearMsgQueue(self);
    if (MsgQueue_Reset(self->queue) != 0)
        sap_trace(3, self->module, msg_reset_failed);
}
