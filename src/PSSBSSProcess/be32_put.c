/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "byteorder.h"

void be32_put(unsigned char *p, unsigned int v)
{
    *p++ = v >> 24;
    *p++ = v >> 16;
    *p++ = v >> 8;
    *p = v;
}
