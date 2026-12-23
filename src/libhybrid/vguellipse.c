#include "vg.h"

extern const unsigned char vguEllipseSegments[] __asm__("d_00049b3c") __attribute__((visibility("hidden")));
extern void vguAppend(VGPath path, int n, const unsigned char *segs, int coords, const float *data);

static __inline__ int vguNonPositive(float v)
{
    return v <= 0.0f;
}

int vguEllipse(VGPath path, float cx, float cy, float width, float height)
{
    float p[12];
    float rx, ry;
    int e;

    vgGetError();
    rx = width * 0.5f;
    ry = height * 0.5f;
    if (vguNonPositive(width) || vguNonPositive(height))
        return 0xf001;
    p[0] = cx + rx;
    p[1] = cy;
    p[2] = rx;
    p[3] = ry;
    p[4] = 0.0f;
    p[5] = cx - rx;
    p[6] = cy;
    p[7] = rx;
    p[8] = ry;
    p[9] = 0.0f;
    p[10] = cx + rx;
    p[11] = cy;
    vguAppend(path, 4, vguEllipseSegments, 12, p);
    e = vgGetError();
    if (e == 0x1000)
        return 0xf000;
    if (e == 0x1003)
        return 0xf003;
    return 0;
}
