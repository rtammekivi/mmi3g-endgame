/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "io.h"

int h_read(struct io_handle *h, const char *buf, int n) __asm__("FUN_081d8160");

int h_read(struct io_handle *h, const char *buf, int n)
{
    printf("h_read %x %s  (%d) \n", h, buf, n);
    return n;
}
