/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lexfind.h"

int LexTab_ReadOffset(const unsigned char *table, int index)
{
    int value = 0;
    int i;

    table += index * 4;
    for (i = 0; i < 4; i++)
        value = (value << 8) + *table++;
    return value;
}
