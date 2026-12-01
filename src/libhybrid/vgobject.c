#include "vgi.h"

extern const int vgiSegmentCoords[] __asm__("d_00049918") __attribute__((visibility("hidden")));

VGIPaint *vgiPaintObject(VGPaint paint)
{
    return ((VGIPaintRef *)paint)->paint;
}

VGIImageRef *vgiPaintImage(void *p)
{
    return ((VGIPaint *)p)->unk08;
}

int vgiPathCoordCount(const char *segs, int n)
{
    int s = 0;
    int i;
    for (i = 0; i < n; i++)
        s += vgiSegmentCoords[(segs[i] & 0x1e) >> 1];
    return s;
}
