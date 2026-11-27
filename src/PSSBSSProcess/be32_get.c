/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "byteorder.h"

unsigned int be32_get(const unsigned char *p)
{
    return (unsigned int)p[0] << 24 | (unsigned int)p[1] << 16 | (unsigned int)p[2] << 8 | p[3];
}
