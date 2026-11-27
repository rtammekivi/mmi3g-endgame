/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dun.h"

extern const char msg_no_connection[] __asm__("s_083830c8");

int dun_ConnectFailed(void *timer, struct dun *self)
{
    void **owner = self->owner;
    struct dun_msg msg;
    int fail = 1;

    msg.type = 1;
    msg.data = (char *)self->ch.pad;
    if (_io_write(self->io, &msg, 0) < 0)
        dun_SendError(*owner, msg_no_connection);
    else
        fail = 0;
    if (fail && self != 0)
        dun_Disconnect(self);
    return -1;
}
