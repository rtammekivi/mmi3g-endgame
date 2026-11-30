/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
unsigned char qpel_hv(void *c, int a, int b, int d, int e, int f, int g, int *h, int *v) __asm__("FUN_0828ad60");
unsigned char qpel_avg_h(void *c, int a, int b, int d, int e, int f, int g) __asm__("FUN_0828a240");
unsigned char qpel_hv_only(void *c, int a, int b, int d, int e, int f, int g) __asm__("FUN_0828a2a0");
unsigned char qpel_avg_v(void *c, int a, int b, int d, int e, int f, int g) __asm__("FUN_0828a2e0");

static inline int nv_clamp(int v, int lo, int hi)
{
    return v < lo ? lo : v > hi ? hi : v;
}

unsigned char qpel_avg_h(void *c, int a, int b, int d, int e, int f, int g)
{
    int h, v;
    unsigned r = qpel_hv(c, a, b, d, e, f, g, &h, &v);
    int t = (h + 16) >> 5;
    return (nv_clamp(t, 0, 255) + r + 1) >> 1;
}

unsigned char qpel_hv_only(void *c, int a, int b, int d, int e, int f, int g)
{
    int h, v;
    return qpel_hv(c, a, b, d, e, f, g, &h, &v);
}

unsigned char qpel_avg_v(void *c, int a, int b, int d, int e, int f, int g)
{
    int h, v;
    unsigned r = qpel_hv(c, a, b, d, e, f, g, &h, &v);
    int t = (v + 16) >> 5;
    return (r + nv_clamp(t, 0, 255) + 1) >> 1;
}
