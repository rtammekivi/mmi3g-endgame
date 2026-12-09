#include "vgi.h"

typedef struct VGIRecip {
    int m;
    int r;
    int e;
} VGIRecip;

extern const int vgiRecipTable[][3] __asm__("d_00049678") __attribute__((visibility("hidden")));

VGIRecip vgiRecip(unsigned x)
{
    VGIRecip o, t;
    unsigned v = x;
    int n = 0;
    int s, m, r;
    unsigned u;

    if (v <= 0xffff)
        n = 16;
    else
        v >>= 16;
    if (v <= 0xff)
        n += 8;
    else
        v >>= 8;
    if (v <= 15)
        n += 4;
    else
        v >>= 4;
    if (v <= 3)
        n += 2;
    else
        v >>= 2;
    n += 2 >> v;
    s = n - 17;
    u = x << (~(s >> 31) & s);
    m = (int)u >> (-s & ~(-s >> 31));
    if ((int)x <= 0) {
        t.m = 0;
        t.r = 0;
        t.e = 0;
        o = t;
        return o;
    } else {
        const int *k = vgiRecipTable[(m - 0x4000) >> 11];
        r = k[0];
        r = (r * m + k[1]) >> 14;
        r = (r * m + k[2]) >> 14;
        t.m = m;
        t.r = r;
        t.e = s;
        o = t;
    }
    return o;
}
