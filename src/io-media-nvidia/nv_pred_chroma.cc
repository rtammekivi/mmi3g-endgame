/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
typedef unsigned char nv_blk8[8];
void predc(void *c, int mode, const unsigned char *s, int stride, nv_blk8 *d) __asm__("FUN_08286820");
void predc_dc128(void *c, const unsigned char *s, int stride, nv_blk8 *d) __asm__("FUN_08286a00");
void predc_dc_left0(void *c, const unsigned char *s, int stride, nv_blk8 *d) __asm__("FUN_08286a20");
void predc_dc_left1(void *c, const unsigned char *s, int stride, nv_blk8 *d) __asm__("FUN_08286aa0");
void predc_dc_left(void *c, const unsigned char *s, int stride, nv_blk8 *d) __asm__("FUN_08286b20");
void predc_dc_top(void *c, const unsigned char *s, int stride, nv_blk8 *d) __asm__("FUN_08286be0");
void predc_dc_left0_top(void *c, const unsigned char *s, int stride, nv_blk8 *d) __asm__("FUN_08286c60");
void predc_dc_left1_top(void *c, const unsigned char *s, int stride, nv_blk8 *d) __asm__("FUN_08286d20");
void predc_dc(void *c, const unsigned char *s, int stride, nv_blk8 *d) __asm__("FUN_08286e20");
void predc_horizontal(void *c, const unsigned char *s, int stride, nv_blk8 *d) __asm__("FUN_08286f60");
void predc_vertical(void *c, const unsigned char *s, int stride, nv_blk8 *d) __asm__("FUN_08286f80");
void predc_plane(void *c, const unsigned char *s, int stride, nv_blk8 *d) __asm__("FUN_08286fc0");

void predc(void *c, int mode, const unsigned char *s, int stride, nv_blk8 *d)
{
    switch (mode) {
    case 4:
        predc_dc128(c, s, stride, d);
        break;
    case 0:
        predc_dc(c, s, stride, d);
        break;
    case 1:
        predc_horizontal(c, s, stride, d);
        break;
    case 2:
        predc_vertical(c, s, stride, d);
        break;
    case 3:
        predc_plane(c, s, stride, d);
        break;
    case 5:
        predc_dc_left0(c, s, stride, d);
        break;
    case 6:
        predc_dc_left1(c, s, stride, d);
        break;
    case 7:
        predc_dc_left(c, s, stride, d);
        break;
    case 8:
        predc_dc_top(c, s, stride, d);
        break;
    case 9:
        predc_dc_left0_top(c, s, stride, d);
        break;
    case 10:
        predc_dc_left1_top(c, s, stride, d);
        break;
    }
}

void predc_dc128(void *c, const unsigned char *s, int stride, nv_blk8 *d)
{
    int x, y;
    for (y = 0; y < 8; y++)
        for (x = 0; x < 8; x++)
            d[y][x] = 128;
}

void predc_dc_left0(void *c, const unsigned char *s, int stride, nv_blk8 *d)
{
    int dc[2][2], x, y;
    dc[0][0] = dc[0][1] = (s[-1] + s[stride - 1] + s[2 * stride - 1] + s[3 * stride - 1] + 2) >> 2;
    dc[1][0] = dc[1][1] = 128;
    for (y = 0; y < 8; y++)
        for (x = 0; x < 8; x++)
            d[y][x] = dc[y >> 2][x >> 2];
}

void predc_dc_left1(void *c, const unsigned char *s, int stride, nv_blk8 *d)
{
    int dc[2][2], x, y;
    dc[0][0] = dc[0][1] = 128;
    dc[1][0] = dc[1][1] = (s[4 * stride - 1] + s[5 * stride - 1] + s[6 * stride - 1] + s[7 * stride - 1] + 2) >> 2;
    for (y = 0; y < 8; y++)
        for (x = 0; x < 8; x++)
            d[y][x] = dc[y >> 2][x >> 2];
}

void predc_dc_left(void *c, const unsigned char *s, int stride, nv_blk8 *d)
{
    int dc[2][2], x, y;
    dc[0][0] = dc[0][1] = (s[-1] + s[stride - 1] + s[2 * stride - 1] + s[3 * stride - 1] + 2) >> 2;
    dc[1][0] = dc[1][1] = (s[4 * stride - 1] + s[5 * stride - 1] + s[6 * stride - 1] + s[7 * stride - 1] + 2) >> 2;
    for (y = 0; y < 8; y++)
        for (x = 0; x < 8; x++)
            d[y][x] = dc[y >> 2][x >> 2];
}

void predc_dc_top(void *c, const unsigned char *s, int stride, nv_blk8 *d)
{
    const unsigned char *t = s - stride;
    int dc[2][2], x, y;
    dc[0][0] = dc[1][0] = (t[0] + t[1] + t[2] + t[3] + 2) >> 2;
    dc[0][1] = dc[1][1] = (t[4] + t[5] + t[6] + t[7] + 2) >> 2;
    for (y = 0; y < 8; y++)
        for (x = 0; x < 8; x++)
            d[y][x] = dc[y >> 2][x >> 2];
}

void predc_dc_left0_top(void *c, const unsigned char *s, int stride, nv_blk8 *d)
{
    int dc[2][2], x, y, sum;
    sum = s[-1] + s[stride - 1] + s[2 * stride - 1] + s[3 * stride - 1];
    const unsigned char *t = s - stride;
    sum = sum + t[0] + t[1] + t[2] + t[3];
    dc[0][0] = (sum + 4) >> 3;
    dc[1][0] = (t[0] + t[1] + t[2] + t[3] + 2) >> 2;
    dc[0][1] = dc[1][1] = (t[4] + t[5] + t[6] + t[7] + 2) >> 2;
    for (y = 0; y < 8; y++)
        for (x = 0; x < 8; x++)
            d[y][x] = dc[y >> 2][x >> 2];
}

void predc_dc_left1_top(void *c, const unsigned char *s, int stride, nv_blk8 *d)
{
    const unsigned char *t = s - stride;
    int dc[2][2], x, y;
    dc[0][0] = (t[0] + t[1] + t[2] + t[3] + 2) >> 2;
    dc[0][1] = (t[4] + t[5] + t[6] + t[7] + 2) >> 2;
    dc[1][0] = (s[4 * stride - 1] + s[5 * stride - 1] + s[6 * stride - 1] + s[7 * stride - 1] + 2) >> 2;
    dc[1][1] = (s[4 * stride - 1] + s[5 * stride - 1] + s[6 * stride - 1] + s[7 * stride - 1] + t[4] + t[5] + t[6] + t[7] + 4) >> 3;
    for (y = 0; y < 8; y++)
        for (x = 0; x < 8; x++)
            d[y][x] = dc[y >> 2][x >> 2];
}

void predc_dc(void *c, const unsigned char *s, int stride, nv_blk8 *d)
{
    int dc[2][2], x, y, sum;
    sum = s[-1] + s[stride - 1] + s[2 * stride - 1] + s[3 * stride - 1];
    const unsigned char *t = s - stride;
    sum = sum + t[0] + t[1] + t[2] + t[3];
    dc[0][0] = (sum + 4) >> 3;
    dc[0][1] = (t[4] + t[5] + t[6] + t[7] + 2) >> 2;
    dc[1][0] = (s[4 * stride - 1] + s[5 * stride - 1] + s[6 * stride - 1] + s[7 * stride - 1] + 2) >> 2;
    dc[1][1] = (s[4 * stride - 1] + s[5 * stride - 1] + s[6 * stride - 1] + s[7 * stride - 1] + t[4] + t[5] + t[6] + t[7] + 4) >> 3;
    for (y = 0; y < 8; y++)
        for (x = 0; x < 8; x++)
            d[y][x] = dc[y >> 2][x >> 2];
}

void predc_horizontal(void *c, const unsigned char *s, int stride, nv_blk8 *d)
{
    int x, y;
    for (y = 0; y < 8; y++)
        for (x = 0; x < 8; x++)
            d[y][x] = s[y * stride - 1];
}

void predc_vertical(void *c, const unsigned char *s, int stride, nv_blk8 *d)
{
    int x, y;
    for (y = 0; y < 8; y++)
        for (x = 0; x < 8; x++)
            d[y][x] = s[x - stride];
}
