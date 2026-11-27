/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "oppclient.h"

int oppclient_io_disconnect(struct oppclient *self)
{
    struct oppclient_msg msg;

    msg.type = 6;
    _io_write(self->io, &msg, 0);
}
