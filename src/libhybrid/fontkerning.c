#include "hg.h"

typedef struct HGFontFace {
    void **manager;
    char pad[0x42c - 4];
    int *scaler;
} HGFontFace;

extern unsigned short *T2K_FindKernPairs(int *t, short *chars, int n, unsigned short left, int *count);
extern void T2K_TransformXFunits(int *t, int v, int *x, int *y);
extern void T2K_TransformYFunits(int *t, int v, int *x, int *y);
extern void tsi_DeAllocMem(int mem, void *p);
extern int hgHasError(void *ctx);
extern int hgFixedToBits(int v, int shift) __asm__("FUN_000420cc");

static __inline__ float hgFixedToFloat(int v, int shift)
{
    HGFloat u;

    u.i = hgFixedToBits(v, shift);
    return u.f;
}

int hgFontKerning(HGFontFace *f, short a, short b, float *kx, float *ky)
{
    int *s = f->scaler;
    int cnt = 0;
    int i = 0;
    int x, y;
    unsigned short *pairs;
    unsigned short *p;

    pairs = T2K_FindKernPairs(s, &b, 1, a, &cnt);
    if (cnt == 0 || hgHasError(*f->manager))
        return 0;
    p = pairs;
    for (; i < cnt; p += 4, i++) {
        if (p[0] == a && p[1] == b) {
            if (kx != 0) {
                short v = p[2];

                if (v != 0) {
                    T2K_TransformXFunits(s, v, &x, &y);
                    *kx = hgFixedToFloat(x, -16);
                } else {
                    *kx = 0.0f;
                }
            }
            if (ky != 0) {
                short v = p[3];

                if (v != 0) {
                    T2K_TransformYFunits(s, v, &x, &y);
                    *ky = hgFixedToFloat(y, -16);
                } else {
                    *ky = 0.0f;
                }
            }
            break;
        }
    }
    tsi_DeAllocMem(s[1], pairs);
    return cnt > i;
}
