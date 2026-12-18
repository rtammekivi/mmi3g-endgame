#include "hgegli.h"

static __inline__ int hgeglAbove(int h, int r)
{
    return (r != -1) & (r > h);
}

static __inline__ int hgeglDiffers(int h, int r)
{
    return (r != -1) & (h != r);
}

static __inline__ int hgeglMaskMissing(int m, int r)
{
    return (r != -1) & (m != r);
}

#define HGEGL_HAVE(i) ((const int *)((const char *)config + 64))[i]
#define HGEGL_WANT(i) ((const int *)((const char *)wanted + 64))[i]

int hgeglIsBoolean(unsigned v)
{
    return v <= 1;
}

int hgeglConfigMatches(const int *config, const int *wanted)
{
    if (hgeglAbove(config[0], wanted[0]))
        return 0;
    if (hgeglAbove(config[4], wanted[4]) || hgeglAbove(config[3], wanted[3]) || hgeglAbove(config[2], wanted[2]) || hgeglAbove(config[1], wanted[1]))
        return 0;
    if (hgeglAbove(config[7], wanted[7]) || hgeglAbove(config[14], wanted[14]))
        return 0;
    if (hgeglDiffers(config[5], wanted[5]))
        return 0;
    if (hgeglDiffers(config[6], wanted[6]))
        return 0;
    if (config[8] != wanted[8])
        return 0;
    if (hgeglDiffers(config[9], wanted[9]) || hgeglDiffers(config[10], wanted[10]) || hgeglDiffers(config[11], wanted[11]))
        return 0;
    if (hgeglAbove(config[12], wanted[12]) || hgeglAbove(config[13], wanted[13]))
        return 0;
    if (hgeglMaskMissing(config[15] & wanted[15], wanted[15]))
        return 0;
    if (hgeglDiffers(HGEGL_HAVE(0), HGEGL_WANT(0)))
        return 0;
    if (hgeglDiffers(HGEGL_HAVE(4), HGEGL_WANT(4)))
        return 0;
    if (hgeglDiffers(HGEGL_HAVE(5), HGEGL_WANT(5)))
        return 0;
    if (hgeglDiffers(HGEGL_HAVE(6), HGEGL_WANT(6)))
        return 0;
    if (hgeglDiffers(HGEGL_HAVE(7), HGEGL_WANT(7)))
        return 0;
    if (hgeglAbove(HGEGL_HAVE(8), HGEGL_WANT(8)))
        return 0;
    if ((unsigned)(HGEGL_WANT(9) - 0x308e) <= 1 && (HGEGL_HAVE(9) & HGEGL_WANT(9)) == 0)
        return 0;
    if (hgeglMaskMissing(HGEGL_HAVE(10) & HGEGL_WANT(10), HGEGL_WANT(10)))
        return 0;
    if (hgeglAbove(HGEGL_HAVE(11), HGEGL_WANT(11)))
        return 0;
    if (hgeglMaskMissing(HGEGL_HAVE(12) & HGEGL_WANT(12), HGEGL_WANT(12)))
        return 0;
    return 1;
}
