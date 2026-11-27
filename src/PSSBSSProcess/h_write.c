/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "io.h"

int h_write(struct io_handle *h, const char *buf, int n) __asm__("FUN_081d8130");

int h_write(struct io_handle *h, const char *buf, int n)
{
    printf("h_write %x %s  (%d) \n", h, buf, n);
    return n;
}
