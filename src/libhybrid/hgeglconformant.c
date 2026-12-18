#include "hgegli.h"

extern int hgeglCaveatBefore(int a, int b);

int hgeglConformantBefore(int a, int b)
{
    if (a == b)
        return 0;
    return b == 0x308e;
}

int hgeglConfigBefore(EGLConfig a, EGLConfig b, const int *wanted, HGEGLState *s)
{
    int x[29];
    int y[29];
    int sx, sy;
    int tx, ty;

    hgeglConfigGet(x, a, s);
    hgeglConfigGet(y, b, s);
    if (hgeglCaveatBefore(x[5], y[5]))
        return 1;
    if (hgeglCaveatBefore(y[5], x[5]))
        return 0;
    if (hgeglConformantBefore(x[25], y[25]))
        return 1;
    if (hgeglConformantBefore(y[25], x[25]))
        return 0;
    sx = 0;
    sy = 0;
    if (wanted[1] > 0) {
        sx += x[1];
        sy += y[1];
    }
    if (wanted[4] > 0) {
        sx += x[4];
        sy += y[4];
    }
    if (wanted[3] > 0) {
        sx += x[3];
        sy += y[3];
    }
    if (wanted[2] > 0) {
        sx += x[2];
        sy += y[2];
    }
    if (wanted[24] > 0) {
        sx += x[24];
        sy += y[24];
    }
    if (sy > sx)
        return 1;
    if (sx > sy)
        return 0;
    tx = x[1] + x[4] + x[3] + x[2] + x[24];
    ty = y[1] + y[4] + y[3] + y[2] + y[24];
    if (tx > ty)
        return 1;
    if (ty > tx)
        return 0;
    if (x[12] > y[12])
        return 1;
    if (x[12] < y[12])
        return 0;
    if (x[13] > y[13])
        return 1;
    if (x[13] < y[13])
        return 0;
    if (x[7] > y[7])
        return 1;
    if (x[7] < y[7])
        return 0;
    if (x[14] > y[14])
        return 1;
    if (x[14] < y[14])
        return 0;
    if (x[27] > y[27])
        return 1;
    if (x[27] < y[27])
        return 0;
    return x[6] > y[6];
}
