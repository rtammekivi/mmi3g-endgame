/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "io.h"

int io_read(struct io_handle *h, void *buf, int n) __asm__("FUN_081d80e8");

int io_read(struct io_handle *h, void *buf, int n)
{
    if (h == 0 || h->ops == 0 || h->ops->read == 0)
        return -1;
    return h->ops->read(h, buf, n);
}
