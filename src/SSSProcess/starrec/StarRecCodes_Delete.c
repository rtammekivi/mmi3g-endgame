/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lexfind.h"

void StarRecCodes_Delete(short *a, short *b, short *c, int len, int count, int pos)
{
    int i;

    if (count > 0) {
        for (i = pos; i < len; i++) {
            a[i] = a[i + count];
            b[i] = b[i + count];
            c[i] = c[i + count];
        }
    }
}
