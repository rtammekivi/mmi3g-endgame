/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
void wpred(void *c, unsigned char *d, const unsigned char *s, int logwd, int w, int o, int x0, int y0, int wd,
           int ht) __asm__("FUN_0828b060");

void wpred_bi(void *c, unsigned char *d, const unsigned char *s0, const unsigned char *s1, int logwd, int w0, int w1,
              int o0, int o1, int x0, int y0, int wd, int ht) __asm__("FUN_0828b160");

static inline int nv_clamp(int v, int lo, int hi)
{
    return v < lo ? lo : v > hi ? hi : v;
}

void wpred(void *c, unsigned char *d, const unsigned char *s, int logwd, int w, int o, int x0, int y0, int wd,
           int ht)
{
    int x, y;
    d += y0 * 16;
    s += y0 * 16;
    if (logwd >= 1) {
        int r = 1 << (logwd - 1);
        for (y = y0; y < y0 + ht; y++) {
            for (x = x0; x < x0 + wd; x++) {
                int p = ((s[x] * w + r) >> logwd) + o;
                d[x] = nv_clamp(p, 0, 255);
            }
            d += 16;
            s += 16;
        }
    } else {
        for (y = y0; y < y0 + ht; y++) {
            for (x = x0; x < x0 + wd; x++) {
                int p = s[x] * w + o;
                d[x] = nv_clamp(p, 0, 255);
            }
            d += 16;
            s += 16;
        }
    }
}

void wpred_bi(void *c, unsigned char *d, const unsigned char *s0, const unsigned char *s1, int logwd, int w0, int w1,
              int o0, int o1, int x0, int y0, int wd, int ht)
{
    int x, y;
    d += y0 * 16;
    s0 += y0 * 16;
    s1 += y0 * 16;
    if (logwd < 0) {
        for (y = y0; y < y0 + ht; y++) {
            for (x = x0; x < x0 + wd; x++)
                d[x] = (s0[x] + s1[x] + 1) >> 1;
            d += 16;
            s0 += 16;
            s1 += 16;
        }
    } else {
        int r = 1 << logwd;
        for (y = y0; y < y0 + ht; y++) {
            for (x = x0; x < x0 + wd; x++) {
                int p = ((s0[x] * w0 + s1[x] * w1 + r) >> (logwd + 1)) + ((o0 + o1 + 1) >> 1);
                d[x] = nv_clamp(p, 0, 255);
            }
            d += 16;
            s0 += 16;
            s1 += 16;
        }
    }
}
