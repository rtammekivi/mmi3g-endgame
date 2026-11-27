/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "oppserver.h"

int io_close(void *io) __asm__("FUN_081d8098");

int oppserver_closeIo(struct oppserver *self) __asm__("FUN_081e2b3c");

int oppserver_closeIo(struct oppserver *self)
{
    int ret = 0;

    do {
        SCP_CHECK_SELF(self, 536, return 0)
    } while (oppserver_busy);
    if (io_close(self->io) == 0) {
        self->io = 0;
        ret = 1;
    }
    return ret;
}
