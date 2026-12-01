/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
typedef unsigned char nv_blk8[8];
void predc_plane(void *c, const unsigned char *s, int stride, nv_blk8 *d) __asm__("FUN_08286fc0");

void predc_plane(void *c, const unsigned char *s, int stride, nv_blk8 *d)
{
    int v = 0, h = 0, a, b, cc, i, x, y;
    for (i = 0; i < 4; i++) {
        h += (i + 1) * (s[4 + i - stride] - s[2 - i - stride]);
        v += (i + 1) * (s[(4 + i) * stride - 1] - s[(2 - i) * stride - 1]);
    }
    a = 16 * (s[7 * stride - 1] + s[7 - stride]);
    b = (17 * h + 16) >> 5;
    cc = (17 * v + 16) >> 5;
    for (y = 0; y < 8; y++)
        for (x = 0; x < 8; x++) {
            int p = (a + b * (x - 3) + cc * (y - 3) + 16) >> 5;
            d[y][x] = p < 0 ? 0 : p > 255 ? 255 : p;
        }
}
