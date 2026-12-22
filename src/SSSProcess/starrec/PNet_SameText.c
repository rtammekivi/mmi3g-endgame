/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

int PNet_SameText(const char *a, const char *b, int max)
{
    int i;

    for (i = 0; i < max; i++) {
        if (a[i] != b[i])
            return 0;
        if (a[i] == 0)
            break;
    }
    return 1;
}
