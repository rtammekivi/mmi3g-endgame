/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

void StarRecCodes_Swap(short *codes, int a, int b, int count)
{
    int i;
    short code;

    for (i = 0; i < count; i++) {
        code = codes[a + i];
        codes[a + i] = codes[b + i];
        codes[b + i] = code;
    }
}
