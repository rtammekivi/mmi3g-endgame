/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

int IntLog2(int value)
{
    int n = 0;

    if (value <= 1)
        return 0;
    while (value > 1) {
        value /= 2;
        n++;
    }
    return n;
}
