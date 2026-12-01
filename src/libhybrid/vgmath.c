#include "vgi.h"

extern const unsigned short vgiToGammaSlope[256] __asm__("d_00048e78") __attribute__((visibility("hidden")));
extern const unsigned short vgiToGammaBase[256] __asm__("d_00049078") __attribute__((visibility("hidden")));
extern const unsigned short vgiToLinearSlope[256] __asm__("d_00049278") __attribute__((visibility("hidden")));
extern const unsigned short vgiToLinearBase[256] __asm__("d_00049478") __attribute__((visibility("hidden")));

unsigned short vgiLinearToGamma(unsigned short x)
{
    unsigned short i;
    if ((x & 0x3fff) == 0)
        return x & 0x4000;
    i = x >> 6;
    return (((unsigned)(vgiToGammaSlope[i] * (x & 63)) >> 10) + vgiToGammaBase[i]) >> 2;
}

unsigned short vgiGammaToLinear(unsigned short x)
{
    unsigned short i;
    if ((x & 0x3fff) == 0)
        return x & 0x4000;
    i = x >> 6;
    return (((vgiToLinearSlope[i] * (x & 63)) >> 12) + vgiToLinearBase[i]) >> 2;
}

float vgiByteToFloat(unsigned char b)
{
    unsigned x = b | ((b << 24) | (b << 16) | (b << 8));
    unsigned v = x;
    int n = 0;
    int e;
    unsigned m;
    union {
        int i;
        float f;
    } u;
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

int vgiFloatToFixed(int frac, float v)
{
    union {
        float f;
        int i;
    } u;
    int e, n;
    u.f = v;
    e = -((u.i >> 23) & 0xff) - frac + 158;
    n = 31;
    if (n > e)
        n = e;
    return ((unsigned)((u.i | 0x800000) << 8) >> n) ^ (u.i >> 31);
}
