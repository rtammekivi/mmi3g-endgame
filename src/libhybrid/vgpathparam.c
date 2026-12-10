#include "vgi.h"

extern void vgiParamSeti(float *a, int fl, int count, int i, int v);
extern void vgiParamSetf(float *a, int fl, int count, int i, float v);

typedef struct VGIPathInfo {
    int unk00[3];
    int format;
    int datatype;
    float scale;
    float bias;
    int unk1c[2];
    int numSegments;
    int unk28[2];
    int size;
} VGIPathInfo;

void vgiPathParamGet(VGIContext *ctx, VGIPathInfo *p, unsigned type, int count, float *a, int fl)
{
    switch (type) {
    case 0x1600:
        if (count > 1)
            vgiSetError(ctx, 0x1001);
        else {
            int v = p->format;
            vgiParamSeti(a, fl, count, 0, v);
        }
        break;
    case 0x1601:
        if (count > 1)
            vgiSetError(ctx, 0x1001);
        else {
            int v = p->datatype;
            vgiParamSeti(a, fl, count, 0, v);
        }
        break;
    case 0x1602:
        if (count > 1)
            vgiSetError(ctx, 0x1001);
        else {
            float v = p->scale;
            vgiParamSetf(a, fl, count, 0, v);
        }
        break;
    case 0x1603:
        if (count > 1)
            vgiSetError(ctx, 0x1001);
        else {
            float v = p->bias;
            vgiParamSetf(a, fl, count, 0, v);
        }
        break;
    case 0x1604:
        if (count > 1)
            vgiSetError(ctx, 0x1001);
        else {
            int v = p->numSegments;
            vgiParamSeti(a, fl, count, 0, v);
        }
        break;
    case 0x1605:
        if (count > 1)
            vgiSetError(ctx, 0x1001);
        else {
            VGIPathInfo *q = p;
            int bytes = p->datatype == 0 ? 1 : p->datatype == 1 ? 2 : 4;
            int v = q->size / bytes;
            vgiParamSeti(a, fl, count, 0, v);
        }
        break;
    default:
        vgiSetError(ctx, 0x1001);
        break;
    }
}
