/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sap.h"

int sap_io_disconnect(struct sap *self)
{
    struct sap_msg msg;

    msg.type = 2;
    return _io_write(self->io, &msg, 0) >= 0;
}
