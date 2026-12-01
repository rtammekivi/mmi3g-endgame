#include "hg.h"

float hgByteToFloat(int i)
{
    unsigned char b = i;
    unsigned x = b | ((b << 24) | (b << 16) | (b << 8));
    unsigned v = x;
    int n = 0;
    int e;
    unsigned m;
    HGFloat u;
    float f;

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
    e = 126 - n;
    x <<= n;
    m = x + 0x100;
    if (m < x) {
        e++;
        m = (m >> 1) | 0x80000000;
    }
    m >>= 8;
    if (b == 0)
        return 0.0f;
    u.i = (e << 23) | (m & 0x7fffff);
    f = u.f;
    return f;
}
