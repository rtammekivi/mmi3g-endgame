#include "vgi.h"

extern VGIColor16 vgiTexelWrap(const unsigned short *row, int off, int u, int n, int mode, int border);

VGIColor16 vgiTexelMip(const unsigned short *row, int u, int n, int level, unsigned short t, int mode, int border)
{
    VGIColor16 a;
    VGIColor16 b;
    int off = 0x200 - (1 << (9 - level));

    a = vgiTexelWrap(row, off, u, n, mode, border);
    off += n;
    u >>= 1;
    n >>= 1;
    b = vgiTexelWrap(row, off, u, n, mode, border);
    return vgiColorLerp((const unsigned short *)&a, (const unsigned short *)&b, t);
}
