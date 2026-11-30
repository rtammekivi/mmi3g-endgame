/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
unsigned char qpel_avg_h(void *c, int w, int h, int x, int y, const unsigned char *s, int stride) __asm__("FUN_08289500");

static inline int nv_clamp(int v, int lo, int hi)
{
    return v < lo ? lo : v > hi ? hi : v;
}

unsigned char qpel_avg_h(void *c, int w, int h, int x, int y, const unsigned char *s, int stride)
{
    unsigned a, b, p, d, e, f;
    if (x > 1 && y >= 0 && x < w - 4 && y < h) {
        int o = y * stride + x;
        const unsigned char *q = s + o;
        a = q[-2];
        b = q[-1];
        p = q[0];
        d = q[1];
        e = q[2];
        f = q[3];
    } else {
        int r = nv_clamp(y, 0, h - 1);
        a = s[r * stride + nv_clamp(x - 2, 0, w - 1)];
        b = s[r * stride + nv_clamp(x - 1, 0, w - 1)];
        p = s[r * stride + nv_clamp(x, 0, w - 1)];
        d = s[r * stride + nv_clamp(x + 1, 0, w - 1)];
        e = s[r * stride + nv_clamp(x + 2, 0, w - 1)];
        f = s[r * stride + nv_clamp(x + 3, 0, w - 1)];
    }
    int t = (int)(a - 5 * b + 20 * (p + d) - 5 * e + f + 16) >> 5;
    return (nv_clamp(t, 0, 255) + p + 1) >> 1;
}
