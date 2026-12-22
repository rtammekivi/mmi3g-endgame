/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lists.h"

int Tts_ReadInt(const u8 *p)
{
    const u8 *q = p;
    int value = *q++;

    p += 2;
    value |= *q << 8;
    value |= *p++ << 16;
    value |= *p << 24;
    return value;
}

