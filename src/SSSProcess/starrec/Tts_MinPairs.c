/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lists.h"

void Tts_MinPairs(const int *pairs, int count, short *values, short *old)
{
    int i;
    short *p;
    short *q;

    for (i = 0; i < count; i++) {
        p = values + *pairs++;
        q = values + *pairs++;
        *old++ = *p;
        if ((u16)*p > (u16)*q)
            *p = *q;
    }
}

