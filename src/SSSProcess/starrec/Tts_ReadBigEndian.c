/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lists.h"

const u8 *Tts_ReadBigEndian(unsigned int *value, int size, const u8 *p)
{
    unsigned int v = *p++;
    int i;

    for (i = 1; i < size; i++)
        v = (v << 8) | *p++;
    *value = v;
    return p;
}
