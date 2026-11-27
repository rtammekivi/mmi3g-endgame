/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "io.h"

int h_close(struct io_handle *h) __asm__("FUN_081d8110");

int h_close(struct io_handle *h)
{
    printf("h_close %x\n", h);
    return 0;
}
