/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lists.h"

int Tts_Compare(const u8 *a, const u8 *b, int size)
{
    while (size > 0) {
        if (*a != *b)
            return *a - *b;
        size--;
        a++;
        b++;
    }
    return 0;
}

