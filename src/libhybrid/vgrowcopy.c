#include <string.h>
#include "vgi.h"

extern const int vgiDither[16] __asm__("d_0004a784") __attribute__((visibility("hidden")));
extern void vgiPixelRead(char *base, const VGIFormat *f, int x, int y, int stride, int xoff, unsigned short *c);
extern void vgiPixelWrite(char *base, const VGIFormat *f, int x, int y, int stride, int xoff, const unsigned short *c);

static __inline__ unsigned vgiReduceBits(unsigned v, int bits, unsigned threshold)
{
    unsigned max = 1 << bits;
    unsigned x;
    unsigned q;
    int s;
    unsigned w;

    max--;
    x = (v * max << 4) + 0x3fff;
    x >>= 14;
    q = x >> 4;
    x -= q << 4;
    if (x > threshold) {
        q++;
        if (q > max)
            q = max;
    }
    w = q;
    for (s = bits; s <= 14; s += s)
        w |= w << s;
    w >>= s - 15;
    w++;
    w >>= 1;
    return w;
}
static __inline__ __attribute__((always_inline)) void vgiColorReduce(unsigned short *c, int r, int g, int b, int a, unsigned t)
{
    if (r)
        c[0] = vgiReduceBits(c[0], r, t);
    if (g)
        c[1] = vgiReduceBits(c[1], g, t);
    if (b)
        c[2] = vgiReduceBits(c[2], b, t);
    if (a)
        c[3] = vgiReduceBits(c[3], a, t);
}

static __inline__ void vgiImagePut(VGIImage *img, int x, int y, const unsigned short *c)
{
    vgiPixelWrite(img->data, &img->format, x, y, img->stride, img->unk28, c);
    img->unk3c = 0;
}

static __inline__ void vgiBytesCopy(char *to, const char *from, int n)
{
    memcpy(to, from, n);
}

static __inline__ char *vgiImageAt(const VGIImage *img, int x, int y, int size)
{
    int at = y * img->stride + x * size;

    return img->data + at;
}

void vgiRowCopy(void *ops, int cell, int row, VGIImage *dst, int dx, int dy, VGIImage *src, int sx, int sy,
    int step, int count, int flags, int dither)
{
    const VGIFormat *sf = &src->format;
    const VGIFormat *df = &dst->format;

    if (dither) {
        int r, g, b, a;
        int i;

        if (df->lBits) {
            r = g = b = df->lBits;
            a = 0;
        } else {
            r = df->rBits;
            g = df->gBits;
            b = df->bBits;
            a = df->aBits;
        }
        for (i = 0; i < count; i++, sx += step, dx += step) {
            unsigned short c[4];

            vgiPixelRead(src->data, &src->format, sx, sy, src->stride, src->unk28, c);
            vgiColorConvert(c, flags);
            vgiColorReduce(c, r, g, b, a, vgiDither[(dx & 3) + (dy & 3) * 4]);
            vgiImagePut(dst, dx, dy, c);
        }
    } else if (((df->order > 2) & (step != -1)) && vgiFormatEqual(sf, df)) {
        int size = 1 << (df->order - 3);

        vgiBytesCopy(vgiImageAt(dst, dx, dy, size), vgiImageAt(src, sx, sy, size), count * size);
    } else {
        int i;

        for (i = 0; i < count; i++, sx += step, dx += step) {
            unsigned short c[4];

            vgiPixelRead(src->data, &src->format, sx, sy, src->stride, src->unk28, c);
            vgiColorConvert(c, flags);
            vgiImagePut(dst, dx, dy, c);
        }
    }
}
