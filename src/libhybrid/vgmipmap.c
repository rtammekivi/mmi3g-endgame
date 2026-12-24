#include "vgi.h"

extern int vgiLevelAlloc(VGILevel *l, const VGIFormat *f, int w, int h, const char *tag);
extern void vgiImageFreeLevels(VGIImage *img);
extern void vgiPixelRead(char *base, const VGIFormat *f, int x, int y, int stride, int xoff, unsigned short *c);
extern void vgiPixelWrite(char *base, const VGIFormat *f, int x, int y, int stride, int xoff,
    const unsigned short *c);
extern int vgiFtoiCeil(int bits);
extern const int vgiFormatConversions[16] __asm__("d_00048e38") __attribute__((visibility("hidden")));

typedef union VGIBits {
    float f;
    int i;
} VGIBits;

static __inline__ int vgiConversion(int from, int to)
{
    int i = (from << 2) | to;

    return vgiFormatConversions[i];
}

static __inline__ float hgDiv(float a, float b)
{
    return a / b;
}

static __inline__ int vgiFloor(float x)
{
    VGIBits u;
    int r;

    u.f = x;
    r = vgiFtoi(u.i);
    return r;
}

static __inline__ int vgiCeil(float x)
{
    VGIBits u;

    u.f = x;
    return vgiFtoiCeil(u.i);
}

static __inline__ unsigned short vgiUnitToFixed(float x)
{
    float v = x * 16384.0f;

    if (v < 0.0f)
        return 0;
    if (v > 16384.0f)
        return 16384;
    return vgiFloor(v + 0.5f);
}

static __inline__ void vgiColorSetUnit(unsigned short *c, float r, float g, float b, float a, float k)
{
    g *= k;
    b *= k;
    a *= k;
    c[0] = vgiUnitToFixed(r * k);
    c[1] = vgiUnitToFixed(g);
    c[2] = vgiUnitToFixed(b);
    c[3] = vgiUnitToFixed(a);
}

int vgiImageReady(VGIImage *img)
{
    const VGIFormat *f = &img->format;
    int flags = f->flags;
    int linear = flags | 2;
    int decode, encode;
    int alloc;
    VGILevel *l, *n;
    int y, x;

    if (img->unk3c)
        return 1;
    decode = vgiConversion(flags, linear);
    encode = vgiConversion(linear, flags);
    alloc = 1;
    img->levels[0].data = img->data;
    img->levels[0].stride = img->stride;
    img->levels[0].width = img->width;
    img->levels[0].height = img->height;
    if (img->numLevels == 0 || (img->width != img->levels[0].width && img->height != img->levels[0].height))
        vgiImageFreeLevels(img);
    else
        alloc = 0;
    l = &img->levels[0];
    img->numLevels = 1;
    while (l->width > 1 || l->height > 1) {
        int w = vgiCeil(l->width * 0.5f);
        int h = vgiCeil(l->height * 0.5f);

        n = (VGILevel *)img + img->numLevels;
        n = ((VGIImage *)n)->levels;
        if (alloc && !vgiLevelAlloc(n, f, w, h, "Mipmap:data")) {
            vgiImageFreeLevels(img);
            return 0;
        }
        img->numLevels++;
        for (y = 0; y < n->height; y++) {
            for (x = 0; x < n->width; x++) {
                VGIColor16 c, out;
                float u0 = (float)x / (float)n->width;
                float u1 = (float)(x + 1) / (float)n->width;
                float v0 = (float)y / (float)n->height;
                float v1 = (float)(y + 1) / (float)n->height;
                int x0, x1, y0, y1;
                int i, j;
                int count;
                float g, b, a, r, k;

                u1 *= l->width;
                v0 *= l->height;
                v1 *= l->height;
                x0 = vgiFloor(u0 * l->width);
                x1 = vgiCeil(u1);
                y0 = vgiFloor(v0);
                y1 = vgiCeil(v1);
                r = 0.0f;
                g = 0.0f;
                b = 0.0f;
                a = 0.0f;
                for (j = y0; j < y1; j++) {
                    for (i = x0; i < x1; i++) {
                        vgiPixelRead(l->data, f, i, j, l->stride, 0, c.c);
                        vgiColorConvert(c.c, decode);
                        r += hgDiv(c.c[0], 16384.0f);
                        g += hgDiv(c.c[1], 16384.0f);
                        b += hgDiv(c.c[2], 16384.0f);
                        a += hgDiv(c.c[3], 16384.0f);
                    }
                }
                count = (y1 - y0) * (x1 - x0);
                k = 1.0f / count;
                vgiColorSetUnit(out.c, r, g, b, a, k);
                vgiColorConvert(out.c, encode);
                vgiPixelWrite(n->data, f, x, y, n->stride, 0, out.c);
            }
        }
        l = n;
    }
    img->unk3c = 1;
    return 1;
}
