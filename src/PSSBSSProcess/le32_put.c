/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "byteorder.h"

void le32_put(unsigned char *p, unsigned int v)
{
    p[3] = v >> 24;
    p[2] = v >> 16;
    p[1] = v >> 8;
    p[0] = v;
}
