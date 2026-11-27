/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "io.h"

int io_close(struct io_handle *h) __asm__("FUN_081d8098");

int io_close(struct io_handle *h)
{
    if (h == 0 || h->ops == 0 || h->ops->close == 0)
        return -1;
    return h->ops->close(h);
}
