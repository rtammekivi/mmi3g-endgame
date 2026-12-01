/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
typedef unsigned char nv_blk8[8];
void pred8(void *c, int mode, const unsigned char *s, int stride, nv_blk8 *d, int a, int b) __asm__("FUN_082870c0");
void pred8_filter(void *c, const unsigned char *e, unsigned char *o, int topleft) __asm__("FUN_082873a0");
void pred8_vertical(void *c, const unsigned char *e, nv_blk8 *d) __asm__("FUN_08287460");
void pred8_horizontal(void *c, const unsigned char *e, nv_blk8 *d) __asm__("FUN_082874a0");
void pred8_dc128(void *c, const unsigned char *e, nv_blk8 *d) __asm__("FUN_082874e0");
void pred8_dc_left(void *c, const unsigned char *e, nv_blk8 *d) __asm__("FUN_08287500");
void pred8_dc_top(void *c, const unsigned char *e, nv_blk8 *d) __asm__("FUN_08287540");
void pred8_dc(void *c, const unsigned char *e, nv_blk8 *d) __asm__("FUN_08287580");
void pred8_diag_down_left(void *c, const unsigned char *e, nv_blk8 *d) __asm__("FUN_082875e0");
void pred8_diag_down_right(void *c, const unsigned char *e, nv_blk8 *d) __asm__("FUN_08287680");
void pred8_vertical_right(void *c, const unsigned char *e, nv_blk8 *d) __asm__("FUN_082876c0");
void pred8_horizontal_down(void *c, const unsigned char *e, nv_blk8 *d) __asm__("FUN_082877c0");
void pred8_vertical_left(void *c, const unsigned char *e, nv_blk8 *d) __asm__("FUN_08287880");
void pred8_horizontal_up(void *c, const unsigned char *e, nv_blk8 *d) __asm__("FUN_08287920");

void pred8(void *c, int mode, const unsigned char *s, int stride, nv_blk8 *d, int a, int b)
{
    unsigned char e[25], f[25];
    int i;
    if (a) {
        if (b) {
            for (i = 0; i < 7; i++)
                e[i] = s[(7 - i) * stride - 1];
        } else {
            for (i = 0; i < 8; i++)
                e[i] = s[(7 - i) * stride - 1];
        }
    } else {
        for (i = 0; i < 9; i++)
            e[i] = s[(7 - i) * stride - 1];
        if (mode & 32) {
            for (i = 0; i < 16; i++)
                e[9 + i] = s[i - stride];
        } else {
            for (i = 0; i < 8; i++)
                e[9 + i] = s[i - stride];
            for (i = 0; i < 8; i++)
                e[17 + i] = s[7 - stride];
        }
    }
    pred8_filter(c, e, f, mode & 16);
    switch (mode & ~0x30) {
    case 0:
        pred8_vertical(c, f, d);
        break;
    case 1:
        pred8_horizontal(c, f, d);
        break;
    case 2:
        pred8_dc(c, f, d);
        break;
    case 3:
        pred8_diag_down_left(c, f, d);
        break;
    case 4:
        pred8_diag_down_right(c, f, d);
        break;
    case 5:
        pred8_vertical_right(c, f, d);
        break;
    case 6:
        pred8_horizontal_down(c, f, d);
        break;
    case 7:
        pred8_vertical_left(c, f, d);
        break;
    case 8:
        pred8_horizontal_up(c, f, d);
        break;
    case 9:
        pred8_dc128(c, f, d);
        break;
    case 10:
        pred8_dc_left(c, f, d);
        break;
    case 11:
        pred8_dc_top(c, f, d);
        break;
    }
}

void pred8_filter(void *c, const unsigned char *e, unsigned char *o, int topleft)
{
    int i;
    o[0] = (3 * e[0] + e[1] + 2) >> 2;
    for (i = 1; i < 24; i++)
        o[i] = (e[i - 1] + 2 * e[i] + e[i + 1] + 2) >> 2;
    o[24] = (e[23] + 3 * e[24] + 2) >> 2;
    if (!topleft) {
        o[7] = (e[6] + 3 * e[7] + 2) >> 2;
        o[9] = (3 * e[9] + e[10] + 2) >> 2;
    }
}

void pred8_vertical(void *c, const unsigned char *e, nv_blk8 *d)
{
    int x, y, v;
    for (x = 0; x < 8; x++) {
        v = e[9 + x];
        for (y = 0; y < 8; y++)
            d[y][x] = v;
    }
}

void pred8_horizontal(void *c, const unsigned char *e, nv_blk8 *d)
{
    int x, y, v;
    for (y = 0; y < 8; y++) {
        v = e[7 - y];
        for (x = 0; x < 8; x++)
            d[y][x] = v;
    }
}

void pred8_dc128(void *c, const unsigned char *e, nv_blk8 *d)
{
    int x, y, v = 128;
    for (y = 0; y < 8; y++) {
        for (x = 0; x < 8; x++)
            d[y][x] = v;
    }
}

void pred8_dc_left(void *c, const unsigned char *e, nv_blk8 *d)
{
    int x, y, s = 0;
    for (y = 0; y < 8; y++)
        s += e[7 - y];
    s = (s + 4) >> 3;
    for (y = 0; y < 8; y++) {
        for (x = 0; x < 8; x++)
            d[y][x] = s;
    }
}

void pred8_dc_top(void *c, const unsigned char *e, nv_blk8 *d)
{
    int x, y, s = 0;
    for (x = 0; x < 8; x++)
        s += e[9 + x];
    s = (s + 4) >> 3;
    for (y = 0; y < 8; y++) {
        for (x = 0; x < 8; x++)
            d[y][x] = s;
    }
}

void pred8_dc(void *c, const unsigned char *e, nv_blk8 *d)
{
    int x, y, s = 0;
    for (y = 0; y < 8; y++)
        s += e[7 - y];
    for (x = 0; x < 8; x++)
        s += e[9 + x];
    s = (s + 8) >> 4;
    for (y = 0; y < 8; y++) {
        for (x = 0; x < 8; x++)
            d[y][x] = s;
    }
}

void pred8_diag_down_left(void *c, const unsigned char *e, nv_blk8 *d)
{
    int x, y;
    for (y = 0; y < 8; y++)
        for (x = 0; x < 8; x++)
            if (x == 7 && y == 7)
                d[y][x] = (e[23] + 3 * e[24] + 2) >> 2;
            else
                d[y][x] = (e[x + y + 9] + 2 * e[x + y + 10] + e[x + y + 11] + 2) >> 2;
}

void pred8_diag_down_right(void *c, const unsigned char *e, nv_blk8 *d)
{
    int x, y;
    for (y = 0; y < 8; y++)
        for (x = 0; x < 8; x++)
            d[y][x] = (e[x - y + 7] + 2 * e[x - y + 8] + e[x - y + 9] + 2) >> 2;
}

void pred8_vertical_right(void *c, const unsigned char *e, nv_blk8 *d)
{
    int x, y, z;
    for (y = 0; y < 8; y++)
        for (x = 0; x < 8; x++) {
            z = 2 * x - y;
            if (z >= 0) {
                if ((z & 1) == 0)
                    d[y][x] = (e[x - (y >> 1) + 8] + e[x - (y >> 1) + 9] + 1) >> 1;
                else
                    d[y][x] = (e[x - (y >> 1) + 7] + 2 * e[x - (y >> 1) + 8] + e[x - (y >> 1) + 9] + 2) >> 2;
            } else
                d[y][x] = (e[z + 8] + 2 * e[z + 9] + e[z + 10] + 2) >> 2;
        }
}

void pred8_horizontal_down(void *c, const unsigned char *e, nv_blk8 *d)
{
    int x, y, z;
    for (y = 0; y < 8; y++)
        for (x = 0; x < 8; x++) {
            z = 2 * y - x;
            if (z >= 0) {
                if ((z & 1) == 0)
                    d[y][x] = (e[(x >> 1) - y + 8] + e[(x >> 1) - y + 7] + 1) >> 1;
                else
                    d[y][x] = (e[(x >> 1) - y + 9] + 2 * e[(x >> 1) - y + 8] + e[(x >> 1) - y + 7] + 2) >> 2;
            } else
                d[y][x] = (e[8 - z] + 2 * e[7 - z] + e[6 - z] + 2) >> 2;
        }
}

void pred8_vertical_left(void *c, const unsigned char *e, nv_blk8 *d)
{
    int x, y;
    for (y = 0; y < 8; y++)
        for (x = 0; x < 8; x++)
            if ((y & 1) == 0)
                d[y][x] = (e[x + (y >> 1) + 9] + e[x + (y >> 1) + 10] + 1) >> 1;
            else
                d[y][x] = (e[x + (y >> 1) + 9] + 2 * e[x + (y >> 1) + 10] + e[x + (y >> 1) + 11] + 2) >> 2;
}

void pred8_horizontal_up(void *c, const unsigned char *e, nv_blk8 *d)
{
    int x, y, z;
    for (y = 0; y < 8; y++)
        for (x = 0; x < 8; x++) {
            z = x + 2 * y;
            if (z < 13) {
                if ((z & 1) == 0)
                    d[y][x] = (e[7 - y - (x >> 1)] + e[6 - y - (x >> 1)] + 1) >> 1;
                else
                    d[y][x] = (e[7 - y - (x >> 1)] + 2 * e[6 - y - (x >> 1)] + e[5 - y - (x >> 1)] + 2) >> 2;
            } else if (z == 13)
                d[y][x] = (e[1] + 3 * e[0] + 2) >> 2;
            else
                d[y][x] = e[0];
        }
}
