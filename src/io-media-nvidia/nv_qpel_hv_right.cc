/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
unsigned char qpel_hv_right(void *c, int w, int h, int x, int y, const unsigned char *s, int stride) __asm__("FUN_08289e20");

static inline int nv_clamp(int v, int lo, int hi)
{
    return v < lo ? lo : v > hi ? hi : v;
}

unsigned char qpel_hv_right(void *c, int w, int h, int x, int y, const unsigned char *s, int stride)
{
    unsigned va;
    unsigned a, b, p, d, e, f, vb, vc, vd, ve, vf;
    if (x > 1 && y > 1 && x < w - 4 && y < h - 4) {
        int o = stride * (y - 2) + x;
        va = s[o + 1];
        o += stride;
        vb = s[o + 1];
        o += stride;
        const unsigned char *q = s + o;
        a = q[-2];
        b = q[-1];
        p = q[0];
        d = q[1];
        e = q[2];
        f = q[3];
        o += stride;
        vd = s[o + 1];
        o += stride;
        ve = s[o + 1];
        o += stride;
        vf = s[o + 1];
    } else {
        int k = nv_clamp(x + 1, 0, w - 1);
        int hm = h - 1;
        va = s[stride * nv_clamp(y - 2, 0, hm) + k];
        vb = s[stride * nv_clamp(y - 1, 0, hm) + k];
        d = s[stride * nv_clamp(y, 0, hm) + k];
        vd = s[stride * nv_clamp(y + 1, 0, hm) + k];
        ve = s[stride * nv_clamp(y + 2, 0, hm) + k];
        vf = s[stride * nv_clamp(y + 3, 0, hm) + k];
        int r = nv_clamp(y, 0, hm);
        a = s[nv_clamp(x - 2, 0, w - 1) + stride * r];
        b = s[nv_clamp(x - 1, 0, w - 1) + stride * r];
        p = s[nv_clamp(x, 0, w - 1) + stride * r];
        e = s[nv_clamp(x + 2, 0, w - 1) + stride * r];
        f = s[nv_clamp(x + 3, 0, w - 1) + stride * r];
    }
    int t = nv_clamp((int)(20 * (p + d) + (a - 5 * b) - 5 * e + f + 16) >> 5, 0, 255);
    int u = nv_clamp((int)(20 * (d + vd) + (va - 5 * vb) - 5 * ve + vf + 16) >> 5, 0, 255);
    return (t + u + 1) >> 1;
}
