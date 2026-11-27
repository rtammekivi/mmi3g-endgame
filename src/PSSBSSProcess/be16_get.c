/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "byteorder.h"

unsigned short be16_get(const unsigned char *p)
{
    unsigned short hi = *p++;

    return hi << 8 | *p;
}
