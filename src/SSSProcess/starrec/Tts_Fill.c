/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lists.h"

void *Tts_Fill(void *dst, int value, int size)
{
    char *p = dst;

    while (size-- > 0)
        p[size] = value;
    return p;
}

