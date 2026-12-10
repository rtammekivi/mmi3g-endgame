#include "vgi.h"

extern void vgiParamSeti(float *a, int fl, int count, int i, int v);
extern void vgiParamSetf(float *a, int fl, int count, int i, float v);

typedef struct VGIStop {
    float offset;
    float r;
    float g;
    float b;
    float a;
} VGIStop;

typedef struct VGIPaintInfo {
    int unk00[5];
    float linear[4];
    float radial[4];
    int type;
    float color[4];
    int spread;
    VGIStop *stops;
    int premultiplied;
    int unk54;
    int numStops;
    int unk5c;
    float radialRadius;
    int tiling;
} VGIPaintInfo;

void vgiPaintParamGet(VGIContext *ctx, VGIPaintInfo *p, unsigned type, int count, float *a, int fl)
{
    int i;
    int k;

    switch (type) {
    case 0x1a00:
        if (count > 1)
            vgiSetError(ctx, 0x1001);
        else
            vgiParamSeti(a, fl, count, 0, p->type);
        break;
    case 0x1a01:
        if (count > 4)
            vgiSetError(ctx, 0x1001);
        else {
            vgiParamSetf(a, fl, count, 0, p->color[0]);
            vgiParamSetf(a, fl, count, 1, p->color[1]);
            vgiParamSetf(a, fl, count, 2, p->color[2]);
            vgiParamSetf(a, fl, count, 3, p->color[3]);
        }
        break;
    case 0x1a02:
        if (count > 1)
            vgiSetError(ctx, 0x1001);
        else
            vgiParamSeti(a, fl, count, 0, p->spread);
        break;
    case 0x1a03:
        i = 0;
        if (count > p->numStops * 5)
            vgiSetError(ctx, 0x1001);
        else {
            for (k = 0; k < p->numStops; k++) {
                vgiParamSetf(a, fl, count, i++, p->stops[k].offset);
                vgiParamSetf(a, fl, count, i++, p->stops[k].r);
                vgiParamSetf(a, fl, count, i++, p->stops[k].g);
                vgiParamSetf(a, fl, count, i++, p->stops[k].b);
                vgiParamSetf(a, fl, count, i++, p->stops[k].a);
            }
        }
        break;
    case 0x1a07:
        if (count > 1)
            vgiSetError(ctx, 0x1001);
        else
            vgiParamSeti(a, fl, count, 0, p->premultiplied);
        break;
    case 0x1a04:
        if (count > 4)
            vgiSetError(ctx, 0x1001);
        else {
            vgiParamSetf(a, fl, count, 0, p->linear[0]);
            vgiParamSetf(a, fl, count, 1, p->linear[1]);
            vgiParamSetf(a, fl, count, 2, p->linear[2]);
            vgiParamSetf(a, fl, count, 3, p->linear[3]);
        }
        break;
    case 0x1a05:
        if (count > 5)
            vgiSetError(ctx, 0x1001);
        else {
            vgiParamSetf(a, fl, count, 0, p->radial[0]);
            vgiParamSetf(a, fl, count, 1, p->radial[1]);
            vgiParamSetf(a, fl, count, 2, p->radial[2]);
            vgiParamSetf(a, fl, count, 3, p->radial[3]);
            vgiParamSetf(a, fl, count, 4, p->radialRadius);
        }
        break;
    case 0x1a06:
        if (count > 1)
            vgiSetError(ctx, 0x1001);
        else
            vgiParamSeti(a, fl, count, 0, p->tiling);
        break;
    default:
        vgiSetError(ctx, 0x1001);
        break;
    }
}
