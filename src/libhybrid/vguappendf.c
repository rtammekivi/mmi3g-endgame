#include "vg.h"

extern int vgiFtoi(int bits) __asm__("FUN_00042490");
extern float vgGetParameterf(VGHandle h, int type);

static __inline__ int vgiBitsX(float f)
{
    union {
        float f;
        int i;
    } u;
    u.f = f;
    return u.i;
}

void vguAppend(VGPath path, int n, const unsigned char *segs, int count, const float *data)
{
    unsigned int kind = vgGetParameteri(path, 0x1601);
    float scale = vgGetParameterf(path, 0x1602);
    float bias = vgGetParameterf(path, 0x1603);
    unsigned char b[26];
    short s[26];
    int i32[26];
    float f[26];

    switch (kind) {
    case 0: {
        int i;
        for (i = 0; i < count; i++)
            b[i] = vgiFtoi(vgiBitsX((data[i] - bias) / scale + 0.5f));
        vgAppendPathData(path, n, segs, b);
        break;
    }
    case 1: {
        int i;
        for (i = 0; i < count; i++)
            s[i] = vgiFtoi(vgiBitsX((data[i] - bias) / scale + 0.5f));
        vgAppendPathData(path, n, segs, s);
        break;
    }
    case 2: {
        int i;
        for (i = 0; i < count; i++)
            i32[i] = vgiFtoi(vgiBitsX((data[i] - bias) / scale + 0.5f));
        vgAppendPathData(path, n, segs, i32);
        break;
    }
    default: {
        int i;
        for (i = 0; i < count; i++)
            f[i] = (data[i] - bias) / scale;
        vgAppendPathData(path, n, segs, f);
        break;
    }
    }
}
