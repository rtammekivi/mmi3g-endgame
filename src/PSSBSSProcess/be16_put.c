/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "byteorder.h"

void be16_put(unsigned char *p, unsigned short v)
{
    *p++ = v >> 8;
    *p = v;
}
