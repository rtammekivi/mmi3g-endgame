/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
unsigned char qpel_avg_v3(void *c, int w, int h, int x, int y, const unsigned char *s, int stride) __asm__("FUN_0828a340");

static inline int nv_clamp(int v, int lo, int hi)
{
    return v < lo ? lo : v > hi ? hi : v;
}

unsigned char qpel_avg_v3(void *c, int w, int h, int x, int y, const unsigned char *s, int stride)
{
    unsigned a, b, p, d, e, f;
    if (x >= 0 && y > 1 && x < w && y < h - 4) {
        int o = stride * (y - 2) + x;
        a = s[o];
        o += stride;
        b = s[o];
        o += stride;
        p = s[o];
        o += stride;
        d = s[o];
        o += stride;
        e = s[o];
        o += stride;
        f = s[o];
    } else {
        int k = nv_clamp(x, 0, w - 1);
        int hm = h - 1;
        a = s[stride * nv_clamp(y - 2, 0, hm) + k];
        b = s[stride * nv_clamp(y - 1, 0, hm) + k];
        p = s[stride * nv_clamp(y, 0, hm) + k];
        d = s[stride * nv_clamp(y + 1, 0, hm) + k];
        e = s[stride * nv_clamp(y + 2, 0, hm) + k];
        f = s[stride * nv_clamp(y + 3, 0, hm) + k];
    }
    int t = (int)(20 * (p + d) + (a - 5 * b) - 5 * e + f + 16) >> 5;
    return (d + nv_clamp(t, 0, 255) + 1) >> 1;
}
