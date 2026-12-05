/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
typedef unsigned char nv_blk16[16];
void pred16_plane(void *c, const unsigned char *s, int stride, nv_blk16 *d) __asm__("FUN_08288760");

static inline int nv_clamp(int v, int lo, int hi)
{
    return v < lo ? lo : v > hi ? hi : v;
}

void pred16_plane(void *c, const unsigned char *s, int stride, nv_blk16 *d)
{
    int v = 0, h = 0, a, b, cc, x, y;
    for (x = 0; x < 8; x++) {
        h += (x + 1) * (s[8 + x - stride] - s[6 - x - stride]);
        v += (x + 1) * (s[(8 + x) * stride - 1] - s[(6 - x) * stride - 1]);
    }
    a = 16 * (s[15 * stride - 1] + s[15 - stride]);
    b = (5 * h + 32) >> 6;
    cc = (5 * v + 32) >> 6;
    for (y = 0; y < 16; y++)
        for (x = 0; x < 16; x++)
            d[y][x] = nv_clamp((a + b * (x - 7) + cc * (y - 7) + 16) >> 5, 0, 255);
}
