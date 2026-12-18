#include <string.h>
#include "vgi.h"

extern const int vgiConvertFlags[] __asm__("d_00049a4c") __attribute__((visibility("hidden")));
extern int vgiPaintRamp(VGIPaint *p) __asm__("FUN_0002f650");
extern int vgiImageReady(VGIImage *img) __asm__("FUN_0002cb60");

typedef struct VGIMatrix9 {
    float a, b, c, d, e, f, g, h, i;
} VGIMatrix9;

typedef struct VGIStateSetup {
    int unk00[4];
    int f10;
    int unk14[6];
    int f2c;
    int unk30[4];
    struct {
        int unk00[6];
        int f18;
        int unk1c;
        int f20;
        int f24;
    } s;
    char unk68[0x21c - 0x68];
    VGIMatrix9 matrix;
    char unk240[0x2ac - 0x240];
    unsigned short color[4];
    int unk2b4[2];
    struct {
        int unk00[2];
        int f08;
        int f0c;
        int unk10[1];
        VGIPaint *paint;
        int unk18;
        int mode;
    } t;
} VGIStateSetup;

typedef union {
    int i;
    float f;
} VGIFloatBits;

void vgiStateSetup(VGIStateSetup *st, int a, int b, int c, int d, int e, int f)
{
    if (st->t.paint != 0)
        vgiImageRelease((VGITableNode *)vgiPaintImage(st->t.paint), 2);
    memset(st, 0, 0x314);
    st->t.f08 = a;
    st->t.f0c = b;
    st->s.f20 = c;
    st->s.f24 = d;
    st->s.f18 = e;
    st->f2c = f;
    st->f10 = 0;
}

static __inline__ unsigned short vgiUnitToQ14(float x)
{
    float v = x * 16384.0f;
    VGIFloatBits u;
    if (0.0f > v)
        return 0;
    if (v > 16384.0f)
        return 0x4000;
    u.f = v + 0.5f;
    return vgiFtoi(u.i);
}

static __inline__ void vgiColorToQ14(unsigned short *c, float r, float g, float b, float a)
{
    c[0] = vgiUnitToQ14(r);
    c[1] = vgiUnitToQ14(g);
    c[2] = vgiUnitToQ14(b);
    c[3] = vgiUnitToQ14(a);
}

static __inline__ int vgiPaintMode(int m, int caps)
{
    m &= caps;
    return m & 4 ? 4 : (m & 2 ? 2 : 1);
}

int vgiStateSetPaint(VGIStateSetup *st, VGIPaint *p, int mode, const float *m, float r, float g, float b, float a)
{
    const VGIMatrix9 *sm = (const VGIMatrix9 *)m;
    VGIMatrix9 *dm = &st->matrix;
    VGIPaint *q;
    int f;
    dm->a = sm->a;
    dm->b = sm->b;
    dm->c = sm->c;
    dm->d = sm->d;
    dm->e = sm->e;
    dm->f = sm->f;
    dm->g = sm->g;
    dm->h = sm->h;
    dm->i = sm->i;
    if (st->t.paint != 0)
        vgiImageRelease((VGITableNode *)vgiPaintImage(st->t.paint), 2);
    st->t.paint = p;
    ++vgiPaintImage(p)->refs;
    q = st->t.paint;
    if ((unsigned)(*(int *)((char *)q + 52) - 0x1b01) <= 1) {
        if (vgiPaintRamp(q) == 0)
            return 0;
    }
    st->t.mode = mode;
    {
        VGIPaint *o = st->t.paint;
        if (*(int *)((char *)o + 52) == 0x1b03 && o->image != 0) {
            vgiColorToQ14(st->color, r, g, b, a);
            {
                int k = vgiConvertFlags[st->t.paint->image->target->format.flags | 6];
                vgiColorConvert(st->color, k);
            }
            f = vgiPaintMode(mode, st->t.paint->image->target->unk14);
            if (f == 4) {
                if (vgiImageReady(st->t.paint->image->target) == 0)
                    return 0;
            }
            st->t.mode = f;
        }
    }
    return 1;
}
