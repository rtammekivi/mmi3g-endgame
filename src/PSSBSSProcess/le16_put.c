/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "byteorder.h"

void le16_put(unsigned char *p, unsigned short v)
{
    p[1] = v >> 8;
    p[0] = v;
}
