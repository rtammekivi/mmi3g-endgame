#include "vg.h"

extern void vguAppend(VGPath path, int n, const unsigned char *segs, int coords, const float *data);

int vguPolygon(VGPath path, const float *points, int count, int closed)
{
    float p[2];
    unsigned char seg[1];
    int i;
    int e;

    vgGetError();
    if (points == 0 || ((((unsigned int)points & 3) != 0) | (count <= 0)))
        return 0xf001;
    seg[0] = 2;
    for (i = 0; i < count; i++) {
        p[0] = points[i * 2];
        p[1] = points[i * 2 + 1];
        vguAppend(path, 1, seg, 2, p);
        seg[0] = 4;
    }
    if (closed) {
        seg[0] = 0;
        vguAppend(path, 1, seg, 0, p);
    }
    e = vgGetError();
    if (e == 0x1000)
        return 0xf000;
    if (e == 0x1003)
        return 0xf003;
    return 0;
}
