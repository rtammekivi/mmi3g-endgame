#include "vgi.h"

extern void vgiParamSeti(float *a, int fl, int count, int i, int v);

void vgiImageParamGet(VGIContext *ctx, VGIImage *img, unsigned type, int count, float *a, int fl)
{
    switch (type) {
    case 0x1e00:
        if (count > 1)
            vgiSetError(ctx, 0x1001);
        else {
            int v = ((unsigned char *)img)[15];
            vgiParamSeti(a, fl, count, 0, v);
        }
        break;
    case 0x1e01:
        if (count > 1)
            vgiSetError(ctx, 0x1001);
        else {
            int v = img->width;
            vgiParamSeti(a, fl, count, 0, v);
        }
        break;
    case 0x1e02:
        if (count > 1)
            vgiSetError(ctx, 0x1001);
        else {
            int v = img->height;
            vgiParamSeti(a, fl, count, 0, v);
        }
        break;
    default:
        vgiSetError(ctx, 0x1001);
        break;
    }
}
