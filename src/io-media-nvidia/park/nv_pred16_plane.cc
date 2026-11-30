/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
typedef unsigned char nv_blk16[16];
void pred16_plane(void *c, const unsigned char *s, int stride, nv_blk16 *d) __asm__("FUN_08288760");

static inline int nv_clamp(int v, int lo, int hi)
{
    return v < lo ? lo : v > hi ? hi : v;
}

void pred16_plane(void *c, const unsigned char *s, int stride, nv_blk16 *d)
{
    int v = 0, h = 0, a, b, cc, i, x, y;
    for (i = 0; i < 8; i++) {
        h += (i + 1) * (s[8 + i - stride] - s[6 - i - stride]);
        v += (i + 1) * (s[(8 + i) * stride - 1] - s[(6 - i) * stride - 1]);
    }
    a = 16 * (s[15 * stride - 1] + s[15 - stride]);
    b = (5 * h + 32) >> 6;
    cc = (5 * v + 32) >> 6;
    for (y = 0; y < 16; y++)
        for (x = 0; x < 16; x++) {
            int p = (a + b * (x - 7) + cc * (y - 7) + 16) >> 5;
            d[y][x] = nv_clamp(p, 0, 255);

        }
}
