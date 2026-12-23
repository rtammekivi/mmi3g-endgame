#include "vg.h"

extern const unsigned char vguRoundRectSegments[] __asm__("d_00049b30") __attribute__((visibility("hidden")));
extern void vguAppend(VGPath path, int n, const unsigned char *segs, int coords, const float *data);

static __inline__ int vguNonPositive(float v)
{
    return v <= 0.0f;
}

static __inline__ float vguClamp(float v, float lo, float hi)
{
    if (v < lo)
        return lo;
    if (v > hi)
        return hi;
    return v;
}

int vguRoundRect(VGPath path, float x, float y, float width, float height, float arcWidth, float arcHeight)
{
    float p[26];
    float rx, ry;
    int e;

    vgGetError();
    if (vguNonPositive(width) || vguNonPositive(height))
        return 0xf001;
    rx = vguClamp(arcWidth, 0.0f, width) * 0.5f;
    ry = vguClamp(arcHeight, 0.0f, height) * 0.5f;
    p[0] = x + rx;
    p[1] = y;
    p[2] = x + width - rx;
    p[3] = rx;
    p[4] = ry;
    p[5] = 0.0f;
    p[6] = x + width;
    p[7] = y + ry;
    p[8] = y + height - ry;
    p[9] = rx;
    p[10] = ry;
    p[11] = 0.0f;
    p[12] = x + width - rx;
    p[13] = y + height;
    p[14] = x + rx;
    p[15] = rx;
    p[16] = ry;
    p[17] = 0.0f;
    p[18] = x;
    p[19] = y + height - ry;
    p[20] = y + ry;
    p[21] = rx;
    p[22] = ry;
    p[23] = 0.0f;
    p[24] = x + rx;
    p[25] = y;
    vguAppend(path, 10, vguRoundRectSegments, 26, p);
    e = vgGetError();
    if (e == 0x1000)
        return 0xf000;
    if (e == 0x1003)
        return 0xf003;
    return 0;
}
