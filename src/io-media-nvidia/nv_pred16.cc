/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
typedef unsigned char nv_blk16[16];
void pred16(void *c, int mode, const unsigned char *s, int stride, nv_blk16 *d) __asm__("FUN_082884c0");
void pred16_vertical(void *c, const unsigned char *s, int stride, nv_blk16 *d) __asm__("FUN_082885e0");
void pred16_horizontal(void *c, const unsigned char *s, int stride, nv_blk16 *d) __asm__("FUN_08288620");
void pred16_dc128(void *c, const unsigned char *s, int stride, nv_blk16 *d) __asm__("FUN_08288660");
void pred16_dc_left(void *c, const unsigned char *s, int stride, nv_blk16 *d) __asm__("FUN_08288680");
void pred16_dc_top(void *c, const unsigned char *s, int stride, nv_blk16 *d) __asm__("FUN_082886c0");
void pred16_dc(void *c, const unsigned char *s, int stride, nv_blk16 *d) __asm__("FUN_08288700");
void pred16_plane(void *c, const unsigned char *s, int stride, nv_blk16 *d) __asm__("FUN_08288760");

void pred16(void *c, int mode, const unsigned char *s, int stride, nv_blk16 *d)
{
    switch (mode) {
    case 0:
        pred16_vertical(c, s, stride, d);
        break;
    case 1:
        pred16_horizontal(c, s, stride, d);
        break;
    case 2:
        pred16_dc(c, s, stride, d);
        break;
    case 3:
        pred16_plane(c, s, stride, d);
        break;
    case 4:
        pred16_dc128(c, s, stride, d);
        break;
    case 5:
        pred16_dc_left(c, s, stride, d);
        break;
    case 6:
        pred16_dc_top(c, s, stride, d);
        break;
    }
}

void pred16_vertical(void *c, const unsigned char *s, int stride, nv_blk16 *d)
{
    int x, y;
    for (x = 0; x < 16; x++) {
        int v = s[x - stride];
        for (y = 0; y < 16; y++)
            d[y][x] = v;
    }
}

void pred16_horizontal(void *c, const unsigned char *s, int stride, nv_blk16 *d)
{
    int x, y;
    for (y = 0; y < 16; y++) {
        int v = s[y * stride - 1];
        for (x = 0; x < 16; x++)
            d[y][x] = v;
    }
}

void pred16_dc128(void *c, const unsigned char *s, int stride, nv_blk16 *d)
{
    int x, y, dc = 128;
    for (y = 0; y < 16; y++)
        for (x = 0; x < 16; x++)
            d[y][x] = dc;
}

void pred16_dc_left(void *c, const unsigned char *s, int stride, nv_blk16 *d)
{
    int x, y, dc = 0;
    for (y = 0; y < 16; y++)
        dc += s[y * stride - 1];
    dc = (dc + 8) >> 4;
    for (y = 0; y < 16; y++)
        for (x = 0; x < 16; x++)
            d[y][x] = dc;
}

void pred16_dc_top(void *c, const unsigned char *s, int stride, nv_blk16 *d)
{
    int x, y, dc = 0;
    for (x = 0; x < 16; x++)
        dc += s[x - stride];
    dc = (dc + 8) >> 4;
    for (y = 0; y < 16; y++)
        for (x = 0; x < 16; x++)
            d[y][x] = dc;
}

void pred16_dc(void *c, const unsigned char *s, int stride, nv_blk16 *d)
{
    int x, y, dc = 0;
    for (x = 0; x < 16; x++)
        dc += s[x - stride];
    for (y = 0; y < 16; y++)
        dc += s[y * stride - 1];
    dc = (dc + 16) >> 5;
    for (y = 0; y < 16; y++)
        for (x = 0; x < 16; x++)
            d[y][x] = dc;
}
