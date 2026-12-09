#include "vg.h"

extern const unsigned char vguLineSegments[] __asm__("d_00049b24") __attribute__((visibility("hidden")));
extern int vguAppend(VGPath path, int n, const unsigned char *segs, int coords, const float *data)
    __asm__("FUN_0003df40");

int vguLine(VGPath path, float x0, float y0, float x1, float y1)
{
    float p[4];
    int e;

    vgGetError();
    p[0] = x0;
    p[1] = y0;
    p[2] = x1;
    p[3] = y1;
    vguAppend(path, 2, vguLineSegments, 4, p);
    e = vgGetError();
    if (e == 0x1000)
        return 0xf000;
    if (e == 0x1003)
        return 0xf003;
    return 0;
}
