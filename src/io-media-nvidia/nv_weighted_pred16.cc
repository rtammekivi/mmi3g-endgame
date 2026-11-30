/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
void wpred(void *c, unsigned char *d, const unsigned char *s, int logwd, int w, int o, int x0, int y0, int wd,
           int ht) __asm__("FUN_0828b060");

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
