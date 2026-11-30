/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
unsigned char qpel_h2(void *c, int a, int b, int d, int e, int f, int g, int *h, int *v) __asm__("FUN_0828aa60");
unsigned char qpel_avg_v2(void *c, int a, int b, int d, int e, int f, int g) __asm__("FUN_0828a740");

static inline int nv_clamp(int v, int lo, int hi)
{
    return v < lo ? lo : v > hi ? hi : v;
}

unsigned char qpel_avg_v2(void *c, int a, int b, int d, int e, int f, int g)
{
    int h, v;
    unsigned r = qpel_h2(c, a, b, d, e, f, g, &h, &v);
    int t = (v + 16) >> 5;
    return (r + nv_clamp(t, 0, 255) + 1) >> 1;
}
