#include <string.h>

typedef struct VGIVec3 {
    float a;
    float b;
    float c;
} VGIVec3;

typedef struct VGIScratch {
    VGIVec3 first;
    VGIVec3 second;
    int fixed;
    char unk1c[0x25c - 0x1c];
} VGIScratch;

extern VGIVec3 vgiVec3Make(float x) __asm__("FUN_00038a24");
extern int vgiFloatToFixed(int frac, float v);
extern void *vgiAllocTagged(unsigned tag, int size) __asm__("FUN_00024d8c");

VGIScratch *vgiScratchCreate(void)
{
    VGIScratch *p = vgiAllocTagged(0xdefa110cu, 0x25c);
    if (p == 0)
        return 0;
    memset(p, 0, 0x25c);
    p->first = vgiVec3Make(0.22f);
    p->second = vgiVec3Make(0.24f);
    p->fixed = vgiFloatToFixed(30, 6.103515625e-05f);
    return p;
}
