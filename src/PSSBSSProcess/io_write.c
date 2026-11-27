/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "io.h"

int io_write(struct io_handle *h, void *msg, int flags) __asm__("FUN_081d80c0");

int io_write(struct io_handle *h, void *msg, int flags)
{
    if (h == 0 || h->ops == 0 || h->ops->write == 0)
        return -1;
    return h->ops->write(h, msg, flags);
}
