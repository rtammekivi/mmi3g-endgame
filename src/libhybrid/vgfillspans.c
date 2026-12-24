#include "vgi.h"

typedef struct VGIColorPair {
    int w[2];
} VGIColorPair;

typedef struct VGISpanImage {
    int unk00[3];
    VGIFormat format;
    int unk14;
    int width;
    int unk1c[8];
    int unk3c;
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
        void *mask;
        int unk24[11];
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

extern const int vgiConvertFlags[] __asm__("d_00049a4c") __attribute__((visibility("hidden")));
extern const int vgiConvertFlagsOpaque[] __asm__("d_00049a8c") __attribute__((visibility("hidden")));
extern int vgiPaintIsOpaque(VGISpanPaint *p);
extern int vgiStateIsOpaque(VGISpanState *st);
extern int vgiLinearSetup(VGISpanState *st, const float *p0, const float *p1, const VGIColor16 *ramp, int mode, const float *m);
extern void vgiInitFromState(VGISpanState *st);
extern void vgiSamplerSetup(VGISpanState *st, int *sampler, int *span, VGISpanImage *image, int second) __asm__("FUN_00035f30");
extern void *hgProgramRun(void *cache, int id, const void *key, int n, void *out, void *buf, int size);
extern void vgiRampTexelBase(VGISpanState *st, VGIColor16 *out, int x, int count, float dx, float dy, float offset, int y);
extern int vgiRadialSpan(VGISpanState *st, VGIColor16 *out, int x, int count, int y, const float *center, const float *focus,
    const VGIColor16 *ramp, const float *m, float radius) __asm__("FUN_00034f14");
extern void vgiTexelRepeatSetup(VGISpanState *st, void *program, int *sampler, int *span, VGIColor16 *out, int x, int count, int y,
    VGISpanImage *image, const float *m) __asm__("FUN_000346e0");
extern void vgiTexelSpanSetup(VGISpanState *st, void *program, int *sampler, int *span, VGIColor16 *out, int x, int count, int y,
    VGISpanImage *image);

static __inline__ int vgiNoAlpha(const VGIFormat *f)
{
    return f->aBits == 0;
}

static __inline__ void vgiColorCopy(VGIColorPair *d, const VGIColorPair *s)
{
    *d = *s;
}

static __inline__ void vgiColorApply(VGIColorPair *c, int flags)
{
    vgiColorConvert((unsigned short *)c, flags);
}

static __inline__ void vgiProgramLoad(void *cache, int id, const void *key, int n, void *out, void **slot, void *buf)
{
    if (*slot == 0)
        *slot = hgProgramRun(cache, id, key, n, out, buf, 0x2000);
}

static __inline__ __attribute__((always_inline)) void vgiStatePrepare(VGISpanState *st)
{
    VGIFormat *format;
    int k;

    st->t.ready = 1;
    format = &st->t.target->format;
    k = format->flags;
    st->key.solid = 0;
    if (st->key.clear) {
        vgiColorCopy(&st->t.color, &st->color);
        vgiColorApply(&st->t.color, vgiConvertFlags[k | 4]);
        st->s.packed = vgiColorPack((unsigned short *)&st->t.color, format);
        st->key.solid = 1;
    } else {
        int noAlpha = vgiNoAlpha(&st->t.target->format);
        int noMask = st->s.mask == 0;
        int from, to, flags;

        st->t.opaque = st->t.image == 0 ? vgiPaintIsOpaque(st->t.paint) : 0;
        if (noMask && vgiStateIsOpaque(st) && st->t.paint != 0 && st->t.paint->type == 0x1b00 && st->t.image == 0) {
            vgiColorCopy(&st->t.color, &st->t.paint->color);
            vgiColorApply(&st->t.color, vgiConvertFlags[k | 12]);
            st->s.packed = vgiColorPack((unsigned short *)&st->t.color, format);
            st->key.solid = 1;
        }
        st->key.flat = 0;
        st->key.painted = 1;
        flags = 3;
        if (st->t.paint != 0) {
            st->t.type = st->t.paint->type;
            switch ((unsigned)st->t.paint->type) {
            case 0x1b00:
                vgiColorCopy(&st->color, &st->t.paint->color);
                st->key.flat = 1;
                break;
            case 0x1b01:
                if (vgiLinearSetup(st, st->t.paint->p0, st->t.paint->p1, st->t.paint->s.ramp, st->t.paint->s.mode, st->matrix)) {
                    st->t.type = 0x1b00;
                    st->key.flat = 1;
                }
                break;
            case 0x1b02:
                vgiInitFromState(st);
                break;
            default:
                if (st->t.paint->s.texture != 0) {
                    VGISpanImage *image;
                    int f = st->t.paint->s.texture->image->format.flags;

                    flags = f | 2;
                    st->t.paintFlags = vgiConvertFlags[f << 2 | flags];
                    image = st->t.paint->s.texture->image;
                    vgiSamplerSetup(st, st->sampler, st->span, image, 0);
                } else {
                    st->t.type = 0x1b00;
                    vgiColorCopy(&st->color, &st->t.paint->color);
                    st->key.flat = 1;
                }
                break;
            }
        }
        from = flags;
        to = k | 2;
        if (st->t.image != 0) {
            int f = st->t.image->format.flags;
            int g = f | 2;

            st->t.imageFlags = vgiConvertFlags[f << 2 | g];
            switch (st->key.imageMode) {
            case 0x1f00:
                from = g;
                st->key.painted = 0;
                break;
            case 0x1f01:
                from = g;
                break;
            default:
                from = flags;
                break;
            }
            vgiSamplerSetup(st, st->image, st->imageSpan, st->t.image, 1);
        }
        if ((st->t.image == 0 || st->key.imageMode == 0x1f02) && st->key.flat != 0) {
            int m = vgiConvertFlags[from << 2 | to];

            vgiColorApply(&st->color, m);
            from = to;
        }
        if (noAlpha && (st->key.blendMode == 0x2001 || st->key.blendMode == 0x2002 || st->key.blendMode == 0x2005
            || st->key.blendMode == 0x2006 || st->key.blendMode == 0x2007 || st->key.blendMode == 0x2008
            || st->key.blendMode == 0x2009)) {
            int m = k << 2 | to;

            st->key.loadFlags = vgiConvertFlagsOpaque[m];
            st->s.storeFlags = vgiConvertFlagsOpaque[to << 2 | k];
        } else {
            int m = k << 2 | to;

            st->key.loadFlags = vgiConvertFlags[m];
            st->s.storeFlags = vgiConvertFlags[to << 2 | k];
        }
        st->key.colorFlags = vgiConvertFlags[from << 2 | to];
        st->t.target->unk3c = 0;
    }
    st->key.ops = st->ops;
    st->key.unk08 = 0;
    if (st->key.clear) {
        st->key.solid = 1;
        st->key.clear = 1;
        st->key.masked = 0;
        st->key.flat = 0;
        st->key.painted = 0;
        st->key.imageMode = 0;
        st->key.colorFlags = 0;
        st->key.blurred = 0;
        st->key.blendMode = 0;
        st->key.loadFlags = 0;
        st->s.storeFlags = 0;
    } else {
        st->key.masked = st->s.mask != 0;
        if (st->t.image == 0)
            st->key.imageMode = 0;
        st->key.blurred = st->t.image != 0 && st->key.imageMode == 0x1f02;
    }
    st->key.layout = st->t.target->format.unk0_24;
    st->key.format[0] = ((int *)&st->t.target->format)[0] & 0xffffff;
    st->key.format[1] = ((int *)&st->t.target->format)[1] & 0xc1ffffff;
    st->s.unk04 = 0;
    st->s.unk08 = 0;
}

static __inline__ int vgiSpanCover(unsigned w)
{
    unsigned c = (unsigned char)w;

    c = c | c << 8;
    c = (c + 2) >> 2;
    return (unsigned short)c;
}

void vgiFillSpans(int y, void *user, const unsigned *spans, int count)
{
    VGISpanState *st = user;
    VGIColor16 *colors;
    void *buf;
    int i;

    if ((st->key.blendMode == 0x2002 && st->t.target->format.aBits == 0) || (st->key.blendMode == 0x2004 && st->t.opaque))
        return;
    if (!st->t.ready)
        vgiStatePrepare(st);
    colors = st->s.colors;
    buf = colors + st->t.target->width * 2;
    if (st->key.painted) {
        switch (st->t.type) {
        case 0x1b00:
            break;
        case 0x1b01:
            vgiProgramLoad(st->t.cache, 2, st->linear, 16, &st->linearProgram, &st->programs[1], buf);
            break;
        case 0x1b02:
            vgiProgramLoad(st->t.cache, 3, st->radial, 16, &st->radialProgram, &st->programs[2], buf);
            break;
        default:
            vgiProgramLoad(st->t.cache, 1, st->sampler, 40, &st->unk0ec, &st->programs[3], buf);
            break;
        }
        for (i = 0; i < count; i++) {
            unsigned w = spans[i];
            int cover = vgiSpanCover(w);
            int x = w >> 20;
            int n = (w >> 8 & 0xfff) + 1;

            if ((st->key.solid == 0) | (cover != 0x4000)) {
                switch (st->t.type) {
                case 0x1b00:
                    break;
                case 0x1b01:
                    vgiRampTexelBase(st, colors + x, x, n, st->t.dx, st->t.dy, st->t.offset, y);
                    break;
                case 0x1b02:
                    vgiRadialSpan(st, colors + x, x, n, y, st->t.paint->center, st->t.paint->focus, st->t.paint->s.ramp,
                        st->matrix, st->t.paint->s.radius);
                    break;
                default: {
                    VGISpanImage *image = st->t.paint->s.texture->image;

                    vgiTexelRepeatSetup(st, st->programs[3], st->sampler, st->span, colors + x, x, n, y, image, st->paintMap);
                    break;
                }
                }
            }
        }
    }
    if (st->t.image != 0) {
        vgiProgramLoad(st->t.cache, 1, st->image, 40, &st->imageProgram, &st->programs[4], buf);
        for (i = 0; i < count; i++) {
            unsigned w = spans[i];
            int cover = vgiSpanCover(w);
            int x = w >> 20;
            int n = (w >> 8 & 0xfff) + 1;

            if ((st->key.solid == 0) | (cover != 0x4000)) {
                if (st->image[7]) {
                    VGIColor16 *out = colors + (st->t.target->width + x);

                    vgiTexelRepeatSetup(st, st->programs[4], st->image, st->imageSpan, out, x, n, y,
                        st->t.image, st->imageMap);
                } else {
                    VGIColor16 *out = colors + (st->t.target->width + x);

                    vgiTexelSpanSetup(st, st->programs[4], st->image, st->imageSpan, out, x, n, y,
                        st->t.image);
                }
            }
        }
    }
    vgiProgramLoad(st->t.cache, 4, &st->key, 72, &st->program, &st->programs[0], buf);
    st->ops->draw(st, spans, count, y);
}
