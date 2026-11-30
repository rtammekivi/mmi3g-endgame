/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
unsigned char qpel_pel(void *c, int w, int h, int x, int y, const unsigned char *s, int stride) __asm__("FUN_08289340");

static inline int nv_clamp(int v, int lo, int hi)
{
    return v < lo ? lo : v > hi ? hi : v;
}

unsigned char qpel_pel(void *c, int w, int h, int x, int y, const unsigned char *s, int stride)
{
    int k = nv_clamp(x, 0, w - 1);
    return s[stride * nv_clamp(y, 0, h - 1) + k];
}
