/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

int IntSqrt(int value)
{
    int root = 0x40000000;
    int rest = value - root;
    int step = root >> 2;

    do {
        if (rest > 0) {
            rest -= root + step;
            root += step * 2;
        } else if (rest < 0) {
            rest += root - step;
            root -= step * 2;
        }
        step /= 4;
        root /= 2;
    } while (step > 0);
    if (root * (root + 1) < value)
        return root + 1;
    if (root * (root - 1) >= value)
        return root - 1;
    return root;
}
