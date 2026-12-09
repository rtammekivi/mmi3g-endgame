#include "vgi.h"

extern void vgiPixelRead(char *base, const VGIFormat *f, int x, int y, int stride, int xoff, unsigned short *c);

VGIColor16 vgiPixelColor(char *base, const VGIFormat *f, int x, int y, int stride, int premul)
{
    VGIColor16 c;

    vgiPixelRead(base, f, x, y, stride, 0, c.c);
    if (premul != 0)
        vgiColorPremultiply(c.c);
    return c;
}
