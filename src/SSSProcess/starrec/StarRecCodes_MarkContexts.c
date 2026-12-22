/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lexfind.h"

void StarRecCodes_MarkContexts(unsigned char *marks, int count, const short *right, const short *mid, const short *left)
{
    int l = left[0] * 3;
    int m = mid[0] * 5;
    int r = right[1] * 7;
    int i;

    for (i = 1; i < count - 1; i++) {
        marks[(unsigned char)(m + r)] |= 0x20;
        marks[(unsigned char)(r + l)] |= 0x10;
        m = mid[i] * 5;
        marks[(unsigned char)(m + l)] |= 8;
        r = right[i + 1] * 7;
        marks[(unsigned char)(r + m + l)] |= 0x40;
        l = left[i] * 3;
    }
    marks[(unsigned char)(m + r)] |= 0x20;
    marks[(unsigned char)(r + l)] |= 0x10;
}
