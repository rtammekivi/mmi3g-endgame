/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
unsigned char qpel_hv_diag(void *c, int w, int h, int x, int y, const unsigned char *s, int stride) __asm__("FUN_0828a7a0");

static inline int nv_clamp(int v, int lo, int hi)
{
    return v < lo ? lo : v > hi ? hi : v;
}

unsigned char qpel_hv_diag(void *c, int w, int h, int x, int y, const unsigned char *s, int stride)
{
    unsigned va;
    unsigned a, b, p, d, e, f, vb, vc, vd, ve, vf;
    if (x > 1 && y > 1 && x < w - 4 && y < h - 4) {
        int o = stride * (y - 2) + x;
        va = s[o + 1];
        o += stride;
        vb = s[o + 1];
        o += stride;
        vc = s[o + 1];
        o += stride;
        const unsigned char *q = s + o;
        a = q[-2];
        b = q[-1];
        p = q[0];
        d = q[1];
        e = q[2];
        f = q[3];
        o += stride;
        ve = s[o + 1];
        o += stride;
        vf = s[o + 1];
    } else {
        int wm = w - 1;
        int k = nv_clamp(x + 1, 0, wm);
        int hm = h - 1;
        va = s[stride * nv_clamp(y - 2, 0, hm) + k];
        vb = s[stride * nv_clamp(y - 1, 0, hm) + k];
        vc = s[stride * nv_clamp(y, 0, hm) + k];
        d = s[stride * nv_clamp(y + 1, 0, hm) + k];
        ve = s[stride * nv_clamp(y + 2, 0, hm) + k];
        vf = s[stride * nv_clamp(y + 3, 0, hm) + k];
        int r = nv_clamp(y + 1, 0, hm);
        a = s[nv_clamp(x - 2, 0, wm) + stride * r];
        b = s[nv_clamp(x - 1, 0, wm) + stride * r];
        p = s[nv_clamp(x, 0, wm) + stride * r];
        e = s[nv_clamp(x + 2, 0, wm) + stride * r];
        f = s[nv_clamp(x + 3, 0, wm) + stride * r];
    }
    int u = nv_clamp((int)(20 * (d + vc) + (va - 5 * vb) - 5 * ve + vf + 16) >> 5, 0, 255);
    int t = nv_clamp((int)(20 * (p + d) + (a - 5 * b) - 5 * e + f + 16) >> 5, 0, 255);
    return (u + t + 1) >> 1;
}
