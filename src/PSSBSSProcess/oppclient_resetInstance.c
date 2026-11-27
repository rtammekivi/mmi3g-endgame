/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "oppclient.h"

void oppclient_resetInstance(struct oppclient *self)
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
    self->f48 = 0;
    self->buf = 0;
    internStarRec_PAL_free(self->buf);
    self->buf = 0;
    internStarRec_PAL_free(self->data);
    self->data = 0;
    for (i = 0; i < 4; i++) {
        if (self->pending[i] != 0)
            self->pending[i] = 0;
    }
    oppclient_clearMsgQueue(self);
}
