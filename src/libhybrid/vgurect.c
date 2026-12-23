#include "vg.h"

extern const unsigned char vguRectSegments[] __asm__("d_00049b28") __attribute__((visibility("hidden")));
extern void vguAppend(VGPath path, int n, const unsigned char *segs, int coords, const float *data);

static __inline__ int vguNonPositive(float v)
{
    return v <= 0.0f;
}

int vguRect(VGPath path, float x, float y, float width, float height)
{
    float p[5];
    int e;

    vgGetError();
    p[0] = x;
    p[1] = y;
    p[2] = x + width;
    p[3] = y + height;
    p[4] = x;
    if (vguNonPositive(width) || vguNonPositive(height))
        return 0xf001;
    vguAppend(path, 5, vguRectSegments, 5, p);
    e = vgGetError();
    if (e == 0x1000)
        return 0xf000;
    if (e == 0x1003)
        return 0xf003;
    return 0;
}
