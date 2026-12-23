#include "vgi.h"

VGIColor16 vgiTexelWrap(const unsigned short *row, int off, int u, int n, int mode, int border)
{
    int o1 = off;
    int i0 = (u - 0x2000) >> 14;
    unsigned short f = (u - 0x2000) & 0x3fff;
    int i1 = i0 + 1;

    switch (mode) {
    case 0x1c00:
        if (border != 0) {
            if (i0 < 0) {
                off = 0;
                i0 = 0;
            } else if (i0 > n - 1) {
                off = 0;
                i0 = 0xff;
            }
            if (i1 < 0) {
                o1 = 0;
                i1 = 0;
            } else if (i1 > n - 1) {
                o1 = 0;
                i1 = 0xff;
            }
        } else {
            if (i0 < 0) {
                i0 = 0;
            } else if (i0 > n - 1) {
                off = 0;
                i0 = 0xff;
            }
            if (i1 < 0) {
                i1 = 0;
            } else if (i1 > n - 1) {
                o1 = 0;
                i1 = 0xff;
            }
        }
        break;
    case 0x1c02:
        i0 &= -(((border == 0) & (i0 < 0)) ^ 1);
        i0 &= 2 * n - 1;
        if (i0 >= n)
            i0 = 2 * n - i0 - 1;
        i1 &= 2 * n - 1;
        if (i1 >= n)
            i1 = 2 * n - i1 - 1;
        break;
    default:
        i0 &= -(((border == 0) & (i0 < 0)) ^ 1);
        i0 &= n - 1;
        i1 &= n - 1;
        break;
    }
    i0 += off;
    i1 += o1;
    return vgiColorLerp(row + (i0 << 2), row + (i1 << 2), f);
}
