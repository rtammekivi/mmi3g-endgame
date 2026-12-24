#include "vgi.h"
#include "vg.h"

typedef struct VGIVec {
    float x, y;
} VGIVec;

typedef struct VGIStop {
    float offset;
    float r;
    float g;
    float b;
    float a;
} VGIStop;

typedef struct VGIPaintInfo {
    int unk00[3];
    unsigned short color14[4];
    VGIVec linear[2];
    VGIVec radial[2];
    int type;
    float color[4];
    int spread;
    VGIStop *stops;
    int premultiplied;
    int maxStops;
    int numStops;
    int rampDirty;
    float radialRadius;
    int tiling;
} VGIPaintInfo;

typedef union VGIBits {
    float f;
    unsigned i;
} VGIBits;

extern int vgiParamGeti(const void *values, int isFloat, int count, int i);
extern float vgiParamGetf(const void *values, int isFloat, int count, int i);

static __inline__ int vgiMin(int a, int b)
{
    if (b > a)
        b = a;
    return b;
}

static __inline__ void vgiVecSet(VGIVec *v, float x, float y)
{
    v->x = x;
    v->y = y;
}

static __inline__ int vgiRound(float v)
{
    VGIBits u;

    u.f = v;
    return vgiFtoi(u.i);
}

static __inline__ unsigned short vgiUnit14(float v)
{
    v *= 16384.0f;
    if (v < 0.0f)
        return 0;
    if (v > 16384.0f)
        return 16384;
    return vgiRound(v + 0.5f);
}

static __inline__ void vgiColorQuantize(unsigned short *c, float r, float g, float b, float a)
{
    c[0] = vgiUnit14(r);
    c[1] = vgiUnit14(g);
    c[2] = vgiUnit14(b);
    c[3] = vgiUnit14(a);
}

void vgiPaintParamSet(VGIContext *ctx, VGIPaintInfo *p, int type, int count, const void *values, int isFloat)
{
    int iv = vgiParamGeti(values, isFloat, count, 0);

    switch (type) {
    case VG_PAINT_TYPE:
        if (count != 1 || iv < 0x1b00 || iv > 0x1b03) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        p->type = iv;
        if (iv == 0x1b01 || iv == 0x1b02)
            p->rampDirty = 1;
        break;
    case 0x1a01: {
        float r, g, b, a;

        if (count != 4) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        p->color[0] = r = vgiParamGetf(values, isFloat, count, 0);
        p->color[1] = g = vgiParamGetf(values, isFloat, count, 1);
        p->color[2] = b = vgiParamGetf(values, isFloat, count, 2);
        p->color[3] = a = vgiParamGetf(values, isFloat, count, 3);
        vgiColorQuantize(p->color14, r, g, b, a);
        vgiColorPremultiply(p->color14);
        break;
    }
    case VG_PAINT_COLOR_RAMP_SPREAD_MODE:
        if (count != 1 || iv < 0x1c00 || iv > 0x1c02) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        p->spread = iv;
        break;
    case VG_PAINT_COLOR_RAMP_STOPS: {
        int i;
        int n = count / 5;

        if (count != n * 5) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        n = vgiMin(n, 32);
        if (p->stops == 0 || n > p->maxStops) {
            VGIStop *q = vgiReallocTagged(0xdefa110c, p->stops, n * sizeof(VGIStop));

            if (q == 0) {
                vgiSetError(ctx, VG_OUT_OF_MEMORY_ERROR);
                break;
            }
            p->stops = q;
            p->maxStops = n;
        }
        p->numStops = n;
        for (i = 0; i < n; i++) {
            p->stops[i].offset = vgiParamGetf(values, isFloat, count, i * 5);
            p->stops[i].r = vgiParamGetf(values, isFloat, count, i * 5 + 1);
            p->stops[i].g = vgiParamGetf(values, isFloat, count, i * 5 + 2);
            p->stops[i].b = vgiParamGetf(values, isFloat, count, i * 5 + 3);
            p->stops[i].a = vgiParamGetf(values, isFloat, count, i * 5 + 4);
        }
        p->rampDirty = 1;
        break;
    }
    case 0x1a07:
        if (count != 1) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        if (iv != p->premultiplied)
            p->rampDirty = 1;
        p->premultiplied = iv != 0;
        break;
    case VG_PAINT_LINEAR_GRADIENT:
        if (count != 4) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        vgiVecSet(&p->linear[0], vgiParamGetf(values, isFloat, count, 0), vgiParamGetf(values, isFloat, count, 1));
        vgiVecSet(&p->linear[1], vgiParamGetf(values, isFloat, count, 2), vgiParamGetf(values, isFloat, count, 3));
        break;
    case VG_PAINT_RADIAL_GRADIENT:
        if (count != 5) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        vgiVecSet(&p->radial[0], vgiParamGetf(values, isFloat, count, 0), vgiParamGetf(values, isFloat, count, 1));
        vgiVecSet(&p->radial[1], vgiParamGetf(values, isFloat, count, 2), vgiParamGetf(values, isFloat, count, 3));
        p->radialRadius = vgiParamGetf(values, isFloat, count, 4);
        break;
    case 0x1a06:
        if (count != 1 || iv < 0x1d00 || iv > 0x1d03) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
        p->tiling = iv;
        break;
    default:
        vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
        break;
    }
}
