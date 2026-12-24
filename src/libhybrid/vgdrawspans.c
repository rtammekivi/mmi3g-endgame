#include "vgi.h"

typedef struct VGIColorPair {
    int w[2];
} VGIColorPair;

typedef struct VGISpanImage {
    int unk00[3];
    VGIFormat format;
    int unk14;
    int width;
    int unk1c[2];
    int stride;
    int unk28;
    int unk2c[4];
    int unk3c;
    int unk40[51];
    char *data;
} VGISpanImage;

typedef struct VGISpanTexture {
    int unk00;
    VGISpanImage *image;
} VGISpanTexture;

typedef struct VGISpanPaint {
    int unk00[3];
    VGIColorPair color;
    float p0[2];
    float p1[2];
    float center[2];
    float focus[2];
    int type;
    int unk38[2];
    struct {
        int unk00[2];
        int mode;
        int unk0c[5];
        float radius;
        int unk24;
        VGISpanTexture *texture;
        VGIColor16 *ramp;
    } s;
} VGISpanPaint;

typedef struct VGISpanState VGISpanState;

typedef struct VGISpanOps {
    void *unk00[11];
    void (*draw)(VGISpanState *st, const unsigned *spans, int count, int y);
} VGISpanOps;

typedef struct VGISampler {
    int unk00[7];
    int perspective;
    int unk20[3];
} VGISampler;

typedef struct VGISpanKey {
    VGISpanOps *ops;
    int unk08;
    int solid;
    int clear;
    int masked;
    int flat;
    int painted;
    int imageMode;
    int colorFlags;
    int blurred;
    int blendMode;
    int layout;
    int format[2];
    int loadFlags;
} VGISpanKey;

struct VGISpanState {
    int program;
    VGISpanKey key;
    struct {
        int storeFlags;
        int unk04;
        int unk08;
        int unk0c[3];
        VGIColor16 *colors;
        int unk1c;
        unsigned char *mask;
        int maskStride;
        int unk28[10];
        unsigned packed;
    } s;
    int linearProgram;
    int linear[12];
    int radialProgram;
    int radial[8];
    int unk0ec;
    int sampler[11];
    int span[26];
    int imageProgram;
    int image[11];
    int imageSpan[26];
    float matrix[9];
    float inverse[9];
    float paintMap[8];
    float imageMap[8];
    int unk2a4[4];
    VGIColorPair color;
    struct {
        VGIColorPair color;
        void *cache;
        VGISpanImage *target;
        VGISpanImage *image;
        VGISpanPaint *paint;
        int unk18[2];
        int ready;
        int opaque;
        int type;
        int paintFlags;
        int imageFlags;
        float dx, dy, offset;
    } t;
    VGISpanOps *ops;
    void *programs[5];
};

extern void vgiPixelRead(char *base, const VGIFormat *f, int x, int y, int stride, int xoff, unsigned short *c);
extern void vgiPixelWrite(char *base, const VGIFormat *f, int x, int y, int stride, int xoff, const unsigned short *c);
extern void vgiPixelFill(char *base, int order, int x, int y, int count, int stride, int xoff, unsigned value);

static __inline__ int vgiSpanCover(unsigned w)
{
    unsigned c = (unsigned char)w;

    c = c | c << 8;
    c = (c + 2) >> 2;
    return (unsigned short)c;
}

static __inline__ unsigned short vgiMul14(unsigned short a, unsigned short b)
{
    return ((unsigned)a * b + 0x2000) >> 14;
}

static __inline__ void vgiImageRead(VGISpanImage *img, int x, int y, unsigned short *c)
{
    vgiPixelRead(img->data, &img->format, x, y, img->stride, img->unk28, c);
}

static __inline__ void vgiImageWrite(VGISpanImage *img, int x, int y, const unsigned short *c)
{
    vgiPixelWrite(img->data, &img->format, x, y, img->stride, img->unk28, c);
    img->unk3c = 0;
}

static __inline__ void vgiColorClear(VGIColor16 *c)
{
    c->c[0] = 0;
    c->c[1] = 0;
    c->c[2] = 0;
    c->c[3] = 0;
}

static __inline__ void vgiColorScale(VGIColor16 *c, unsigned short k)
{
    c->c[0] = vgiMul14(c->c[0], k);
    c->c[1] = vgiMul14(c->c[1], k);
    c->c[2] = vgiMul14(c->c[2], k);
    c->c[3] = vgiMul14(c->c[3], k);
}

static __inline__ void vgiColorMul(VGIColor16 *c, const VGIColor16 *k)
{
    c->c[0] = vgiMul14(c->c[0], k->c[0]);
    c->c[1] = vgiMul14(c->c[1], k->c[1]);
    c->c[2] = vgiMul14(c->c[2], k->c[2]);
    c->c[3] = vgiMul14(c->c[3], k->c[3]);
}

static __inline__ char *vgiRow(char *base, int stride, int y)
{
    return base + y * stride;
}

static __inline__ void vgiColorCopy(VGIColorPair *d, const VGIColorPair *s)
{
    *d = *s;
}

static __inline__ int vgiMin(int a, int b)
{
    if (b > a)
        b = a;
    return b;
}

static __inline__ int vgiMax(int a, int b)
{
    if (b < a)
        b = a;
    return b;
}

static __inline__ unsigned short vgiDarken(unsigned short s, unsigned short d, unsigned short sk, unsigned short dk)
{
    return vgiMin(s + vgiMul14(d, sk), d + vgiMul14(s, dk));
}

static __inline__ unsigned short vgiLighten(unsigned short s, unsigned short d, unsigned short sk, unsigned short dk)
{
    return vgiMax(s + vgiMul14(d, sk), d + vgiMul14(s, dk));
}

static __inline__ void vgiColorSplat(VGIColor16 *c, unsigned short v)
{
    c->c[0] = v;
    c->c[1] = v;
    c->c[2] = v;
    c->c[3] = v;
}

static __inline__ void vgiBlendSrc(VGIColor16 *s, const VGIColor16 *d, unsigned short cover)
{
    unsigned short k = 0x4000 - cover;

    s->c[0] += vgiMul14(d->c[0], k);
    s->c[1] += vgiMul14(d->c[1], k);
    s->c[2] += vgiMul14(d->c[2], k);
    s->c[3] += vgiMul14(d->c[3], k);
}

static __inline__ void vgiBlendDstOver(VGIColor16 *s, const VGIColor16 *d)
{
    unsigned short k = 0x4000 - d->c[3];

    s->c[0] = vgiMul14(s->c[0], k) + d->c[0];
    s->c[1] = vgiMul14(s->c[1], k) + d->c[1];
    s->c[2] = vgiMul14(s->c[2], k) + d->c[2];
    s->c[3] = vgiMul14(s->c[3], k) + d->c[3];
}

static __inline__ void vgiBlendSrcIn(VGIColor16 *s, const VGIColor16 *d, unsigned short cover)
{
    unsigned short k = 0x4000 - cover;

    s->c[0] = vgiMul14(s->c[0], d->c[3]) + vgiMul14(d->c[0], k);
    s->c[1] = vgiMul14(s->c[1], d->c[3]) + vgiMul14(d->c[1], k);
    s->c[2] = vgiMul14(s->c[2], d->c[3]) + vgiMul14(d->c[2], k);
    s->c[3] = vgiMul14(s->c[3], d->c[3]) + vgiMul14(d->c[3], k);
}

static __inline__ void vgiBlendScreen(VGIColor16 *s, const VGIColor16 *d)
{
    unsigned short k = 0x4000 - s->c[3];

    s->c[0] = vgiMul14(s->c[0], 0x4000 - d->c[0]) + d->c[0];
    s->c[1] = vgiMul14(s->c[1], 0x4000 - d->c[1]) + d->c[1];
    s->c[2] = vgiMul14(s->c[2], 0x4000 - d->c[2]) + d->c[2];
    s->c[3] += vgiMul14(d->c[3], k);
}

static __inline__ void vgiBlendAdditive(VGIColor16 *s, const VGIColor16 *d, unsigned short cover)
{
    unsigned short k = 0x4000 - cover;

    s->c[3] = vgiMin(s->c[3] + vgiMul14(cover, d->c[3]), cover);
    s->c[0] = vgiMin(s->c[0] + d->c[0], s->c[3] + vgiMul14(d->c[0], k));
    s->c[1] = vgiMin(s->c[1] + d->c[1], s->c[3] + vgiMul14(d->c[1], k));
    s->c[2] = vgiMin(s->c[2] + d->c[2], s->c[3] + vgiMul14(d->c[2], k));
    s->c[3] += vgiMul14(d->c[3], k);
}

static __inline__ void vgiBlendSrcOver(VGIColor16 *s, const VGIColor16 *d)
{
    unsigned short k = 0x4000 - s->c[3];

    s->c[0] += vgiMul14(d->c[0], k);
    s->c[1] += vgiMul14(d->c[1], k);
    s->c[2] += vgiMul14(d->c[2], k);
    s->c[3] += vgiMul14(d->c[3], k);
}

static __inline__ void vgiBlendDstIn(VGIColor16 *s, const VGIColor16 *d, unsigned short cover)
{
    unsigned short k = s->c[3] - cover + 0x4000;

    s->c[0] = vgiMul14(d->c[0], k);
    s->c[1] = vgiMul14(d->c[1], k);
    s->c[2] = vgiMul14(d->c[2], k);
    s->c[3] = vgiMul14(d->c[3], k);
}

static __inline__ void vgiBlendMultiply(VGIColor16 *s, const VGIColor16 *d)
{
    unsigned short kd = 0x4000 - d->c[3];
    unsigned short ks = 0x4000 - s->c[3];
    unsigned short t;

    t = kd + d->c[0];
    s->c[0] = vgiMul14(s->c[0], t) + vgiMul14(d->c[0], ks);
    t = kd + d->c[1];
    s->c[1] = vgiMul14(s->c[1], t) + vgiMul14(d->c[1], ks);
    t = kd + d->c[2];
    s->c[2] = vgiMul14(s->c[2], t) + vgiMul14(d->c[2], ks);
    s->c[3] += vgiMul14(d->c[3], ks);
}

static __inline__ void vgiBlendDarken(VGIColor16 *s, const VGIColor16 *d)
{
    unsigned short kd = 0x4000 - d->c[3];
    unsigned short ks = 0x4000 - s->c[3];

    s->c[0] = vgiDarken(s->c[0], d->c[0], ks, kd);
    s->c[1] = vgiDarken(s->c[1], d->c[1], ks, kd);
    s->c[2] = vgiDarken(s->c[2], d->c[2], ks, kd);
    s->c[3] += vgiMul14(d->c[3], ks);
}

static __inline__ void vgiBlendLighten(VGIColor16 *s, const VGIColor16 *d)
{
    unsigned short kd = 0x4000 - d->c[3];
    unsigned short ks = 0x4000 - s->c[3];

    s->c[0] = vgiLighten(s->c[0], d->c[0], ks, kd);
    s->c[1] = vgiLighten(s->c[1], d->c[1], ks, kd);
    s->c[2] = vgiLighten(s->c[2], d->c[2], ks, kd);
    s->c[3] += vgiMul14(d->c[3], ks);
}

static __inline__ void vgiMaskSrcOver(VGIColor16 *s, const VGIColor16 *a, const VGIColor16 *d)
{
    s->c[0] += vgiMul14(d->c[0], 0x4000 - a->c[0]);
    s->c[1] += vgiMul14(d->c[1], 0x4000 - a->c[1]);
    s->c[2] += vgiMul14(d->c[2], 0x4000 - a->c[2]);
    s->c[3] += vgiMul14(d->c[3], 0x4000 - a->c[3]);
}

static __inline__ void vgiMaskDstIn(VGIColor16 *s, const VGIColor16 *a, const VGIColor16 *d, unsigned short cover)
{
    unsigned short k = 0x4000 - cover;

    s->c[0] = vgiMul14(d->c[0], a->c[0] + k);
    s->c[1] = vgiMul14(d->c[1], a->c[1] + k);
    s->c[2] = vgiMul14(d->c[2], a->c[2] + k);
    s->c[3] = vgiMul14(d->c[3], a->c[3] + k);
}

static __inline__ void vgiMaskMultiply(VGIColor16 *s, const VGIColor16 *a, const VGIColor16 *d)
{
    unsigned short kd = 0x4000 - d->c[3];
    unsigned short t;

    t = kd + d->c[0];
    s->c[0] = vgiMul14(s->c[0], t) + vgiMul14(d->c[0], 0x4000 - a->c[0]);
    t = kd + d->c[1];
    s->c[1] = vgiMul14(s->c[1], t) + vgiMul14(d->c[1], 0x4000 - a->c[1]);
    t = kd + d->c[2];
    s->c[2] = vgiMul14(s->c[2], t) + vgiMul14(d->c[2], 0x4000 - a->c[2]);
    s->c[3] += vgiMul14(d->c[3], 0x4000 - a->c[3]);
}

static __inline__ void vgiMaskDarken(VGIColor16 *s, const VGIColor16 *a, const VGIColor16 *d)
{
    unsigned short kd = 0x4000 - d->c[3];

    s->c[0] = vgiDarken(s->c[0], d->c[0], 0x4000 - a->c[0], kd);
    s->c[1] = vgiDarken(s->c[1], d->c[1], 0x4000 - a->c[1], kd);
    s->c[2] = vgiDarken(s->c[2], d->c[2], 0x4000 - a->c[2], kd);
    s->c[3] += vgiMul14(d->c[3], 0x4000 - a->c[3]);
}

static __inline__ void vgiMaskLighten(VGIColor16 *s, const VGIColor16 *a, const VGIColor16 *d)
{
    unsigned short kd = 0x4000 - d->c[3];

    s->c[0] = vgiLighten(s->c[0], d->c[0], 0x4000 - a->c[0], kd);
    s->c[1] = vgiLighten(s->c[1], d->c[1], 0x4000 - a->c[1], kd);
    s->c[2] = vgiLighten(s->c[2], d->c[2], 0x4000 - a->c[2], kd);
    s->c[3] += vgiMul14(d->c[3], 0x4000 - a->c[3]);
}

__attribute__((visibility("hidden"))) void vgiDrawSpans(VGISpanState *st, const unsigned *spans, int count, int y)
{
    int i;

    for (i = 0; i < count; i++) {
        unsigned w = spans[i];
        unsigned short cover = vgiSpanCover(w);
        int x = w >> 20;
        int n = (w >> 8 & 0xfff) + 1;

        if ((st->key.solid != 0) & (cover == 0x4000)) {
            char *base = st->t.target->data;
            int stride = st->t.target->stride;

            vgiPixelFill(base, st->t.target->format.order, x, y, n, stride, 0, st->s.packed);
        } else {
            VGIFormat *format = &st->t.target->format;
            char *p = vgiRow(st->t.target->data, st->t.target->stride, y);
            int j;
            int size;
            const unsigned char *mask = 0;
            const VGIColor16 *colors = st->s.colors + st->t.target->width;
            VGIColor16 a;

            if (format->order > 2) {
                p += x << (format->order - 3);
                size = 1 << (format->order - 3);
            } else {
                p += x >> (3 - format->order);
                size = 0;
            }
            vgiColorClear(&a);
            if (st->s.mask)
                mask = st->s.mask + y * st->s.maskStride + x;
            for (j = 0; j < n; j++) {
                unsigned short c = cover;
                VGIColor16 s, d;
                unsigned v;

                if (st->s.mask) {
                    c = vgiMul14(c, vgiSpanCover(mask[j]));
                    if (c == 0) {
                        p += size;
                        continue;
                    }
                }
                vgiColorClear(&s);
                if (st->key.painted) {
                    if (st->key.flat)
                        vgiColorCopy((VGIColorPair *)&s, &st->color);
                    else {
                        const VGIColor16 *paint = st->s.colors;

                        s = paint[x + j];
                    }
                }
                if (st->t.image) {
                    d = colors[x + j];
                    switch (st->key.imageMode) {
                    case 0x1f00:
                        s = d;
                        vgiColorConvert(s.c, st->key.colorFlags);
                        break;
                    case 0x1f01:
                        vgiColorMul(&d, &s);
                        s = d;
                        vgiColorConvert(s.c, st->key.colorFlags);
                        break;
                    default:
                        vgiColorConvert(s.c, st->key.colorFlags);
                        vgiColorSplat(&a, s.c[3]);
                        vgiColorMul(&s, &d);
                        vgiColorMul(&a, &d);
                        break;
                    }
                } else {
                    vgiColorConvert(s.c, st->key.colorFlags);
                }
                vgiColorClear(&d);
                if (size) {
                    unsigned q;

                    switch (size) {
                    case 1:
                        q = *(unsigned char *)p;
                        break;
                    case 2:
                        q = *(unsigned short *)p;
                        break;
                    default:
                        q = *(unsigned *)p;
                        break;
                    }
                    vgiColorSet(d.c, q, format);
                } else {
                    vgiImageRead(st->t.target, x + j, y, d.c);
                }
                vgiColorConvert(d.c, st->key.loadFlags);
                if (st->key.imageMode == 0x1f02) {
                    vgiColorScale(&s, c);
                    vgiColorScale(&a, c);
                    switch (st->key.blendMode) {
                    case 0x2000:
                        vgiBlendSrc(&s, &d, c);
                        break;
                    case 0x2001:
                        vgiMaskSrcOver(&s, &a, &d);
                        break;
                    case 0x2002:
                        vgiBlendDstOver(&s, &d);
                        break;
                    case 0x2003:
                        vgiBlendSrcIn(&s, &d, c);
                        break;
                    case 0x2004:
                        vgiMaskDstIn(&s, &a, &d, c);
                        break;
                    case 0x2005:
                        vgiMaskMultiply(&s, &a, &d);
                        break;
                    case 0x2006:
                        vgiBlendScreen(&s, &d);
                        break;
                    case 0x2007:
                        vgiMaskDarken(&s, &a, &d);
                        break;
                    case 0x2008:
                        vgiMaskLighten(&s, &a, &d);
                        break;
                    default:
                        vgiBlendAdditive(&s, &d, c);
                        break;
                    }
                } else {
                    vgiColorScale(&s, c);
                    switch (st->key.blendMode) {
                    case 0x2000:
                        vgiBlendSrc(&s, &d, c);
                        break;
                    case 0x2001:
                        vgiBlendSrcOver(&s, &d);
                        break;
                    case 0x2002:
                        vgiBlendDstOver(&s, &d);
                        break;
                    case 0x2003:
                        vgiBlendSrcIn(&s, &d, c);
                        break;
                    case 0x2004:
                        vgiBlendDstIn(&s, &d, c);
                        break;
                    case 0x2005:
                        vgiBlendMultiply(&s, &d);
                        break;
                    case 0x2006:
                        vgiBlendScreen(&s, &d);
                        break;
                    case 0x2007:
                        vgiBlendDarken(&s, &d);
                        break;
                    case 0x2008:
                        vgiBlendLighten(&s, &d);
                        break;
                    default:
                        vgiBlendAdditive(&s, &d, c);
                        break;
                    }
                }
                vgiColorConvert(s.c, st->s.storeFlags);
                v = vgiColorPack(s.c, format);
                switch (size) {
                case 0:
                    vgiImageWrite(st->t.target, x + j, y, s.c);
                    break;
                case 1:
                    *(unsigned char *)p = v;
                    p += 1;
                    break;
                case 2:
                    *(unsigned short *)p = v;
                    p += 2;
                    break;
                default:
                    *(unsigned *)p = v;
                    p += 4;
                    break;
                }
            }
        }
    }
}
