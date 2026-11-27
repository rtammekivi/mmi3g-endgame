/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "byteorder.h"

unsigned short le16_get(const unsigned char *p)
{
    return p[1] << 8 | p[0];
}
