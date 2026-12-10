#include <string.h>

typedef struct VGIPaintBody {
    int unk00[3];
    unsigned short color[4];
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    int type;
    float r;
    float g;
    float b;
    float a;
    int f48;
    int unk4c;
    int f50;
    int f54;
    int f58;
    int f5c;
    float f60;
    int f64;
    int f68;
    int f6c;
    int f70;
} VGIPaintBody;

extern void vgiColorPremultiply(unsigned short *c) __asm__("FUN_0002a3c8");

void vgiPaintInit(VGIPaintBody *p)
{
    int z;
    unsigned short *c;
    memset(p, 0, 116);
    p->type = 0x1b00;
    c = p->color;
    z = 0;
    c[0] = z;
    c[1] = z;
    c[2] = z;
    c[3] = 0x4000;
    vgiColorPremultiply(c);
    p->r = 0.0f;
    p->g = 0.0f;
    p->b = 0.0f;
    p->a = 1.0f;
    p->f48 = 0x1c00;
    p->f54 = z;
    p->f58 = z;
    p->f14 = 0.0f;
    p->f18 = 0.0f;
    p->f1c = 1.0f;
    p->f20 = 0.0f;
    p->f24 = 0.0f;
    p->f28 = 0.0f;
    p->f2c = 0.0f;
    p->f30 = 0.0f;
    p->f60 = 0.0f;
    p->f64 = 0x1d00;
    p->f68 = z;
    p->f6c = z;
    p->f5c = 1;
    p->f50 = 1;
    p->f70 = z;
}
