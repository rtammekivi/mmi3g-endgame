/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
extern "C" void *memset(void *, int, unsigned int);

typedef unsigned char nv_blk4[4];
void pred4_vertical(void *c, const unsigned char *s, int stride, nv_blk4 *d) __asm__("FUN_08287a20");
void pred4_horizontal(void *c, const unsigned char *s, int stride, nv_blk4 *d) __asm__("FUN_08287aa0");
void pred4_dc128(void *c, const unsigned char *s, int stride, nv_blk4 *d) __asm__("FUN_08287b20");
void pred4_dc_left(void *c, const unsigned char *s, int stride, nv_blk4 *d) __asm__("FUN_08287b40");
void pred4_dc_top(void *c, const unsigned char *s, int stride, nv_blk4 *d) __asm__("FUN_08287b80");
void pred4_dc(void *c, const unsigned char *s, int stride, nv_blk4 *d) __asm__("FUN_08287bc0");
void pred4_diag_down_left(void *c, const unsigned char *s, int stride, nv_blk4 *d) __asm__("FUN_08287c20");
void pred4_diag_down_left4(void *c, const unsigned char *s, int stride, nv_blk4 *d) __asm__("FUN_08287d20");
void pred4_diag_down_right(void *c, const unsigned char *s, int stride, nv_blk4 *d) __asm__("FUN_08287de0");
void pred4_vertical_right(void *c, const unsigned char *s, int stride, nv_blk4 *d) __asm__("FUN_08287f20");
void pred4_horizontal_down(void *c, const unsigned char *s, int stride, nv_blk4 *d) __asm__("FUN_08288080");
void pred4_vertical_left(void *c, const unsigned char *s, int stride, nv_blk4 *d) __asm__("FUN_082881c0");

void pred4_vertical(void *c, const unsigned char *s, int stride, nv_blk4 *d)
{
    int n = -stride;
    d[0][0] = d[1][0] = d[2][0] = d[3][0] = s[n];
    d[0][1] = d[1][1] = d[2][1] = d[3][1] = s[n + 1];
    d[0][2] = d[1][2] = d[2][2] = d[3][2] = s[n + 2];
    d[0][3] = d[1][3] = d[2][3] = d[3][3] = s[n + 3];
}

void pred4_horizontal(void *c, const unsigned char *s, int stride, nv_blk4 *d)
{
    int o = -1;
    d[0][0] = d[0][1] = d[0][2] = d[0][3] = s[o];
    o += stride;
    d[1][0] = d[1][1] = d[1][2] = d[1][3] = s[o];
    o += stride;
    d[2][0] = d[2][1] = d[2][2] = d[2][3] = s[o];
    o += stride;
    d[3][0] = d[3][1] = d[3][2] = d[3][3] = s[o];
}

void pred4_dc128(void *c, const unsigned char *s, int stride, nv_blk4 *d)
{
    memset(d, 128, 16);
}

void pred4_dc_left(void *c, const unsigned char *s, int stride, nv_blk4 *d)
{
    int o = -1, l0, l1, l2, l3;
    l0 = s[o];
    o += stride;
    l1 = s[o];
    o += stride;
    l2 = s[o];
    o += stride;
    l3 = s[o];
    memset(d, (l3 + l2 + l1 + l0 + 2) >> 2, 16);
}

void pred4_dc_top(void *c, const unsigned char *s, int stride, nv_blk4 *d)
{
    int n = -stride;
    memset(d, (s[n] + s[n + 1] + s[n + 2] + s[n + 3] + 2) >> 2, 16);
}

void pred4_dc(void *c, const unsigned char *s, int stride, nv_blk4 *d)
{
    int o = -1, l0, l1, l2, l3;
    l0 = s[o];
    o += stride;
    l1 = s[o];
    o += stride;
    l2 = s[o];
    o += stride;
    l3 = s[o];
    o = -stride;
    memset(d, (l3 + l2 + l1 + l0 + s[o] + s[o + 1] + s[o + 2] + s[o + 3] + 4) >> 3, 16);
}

void pred4_diag_down_left(void *c, const unsigned char *s, int stride, nv_blk4 *d)
{
    int n = -stride, t0, t1, t2, t3, t4, t5, t6, t7;
    t0 = s[n];
    t1 = s[n + 1];
    t2 = s[n + 2];
    t3 = s[n + 3];
    t4 = s[n + 4];
    t5 = s[n + 5];
    t6 = s[n + 6];
    t7 = s[n + 7];
    d[0][0] = (t0 + 2 * t1 + t2 + 2) >> 2;
    d[0][1] = d[1][0] = (t1 + 2 * t2 + t3 + 2) >> 2;
    d[0][2] = d[1][1] = d[2][0] = (t2 + 2 * t3 + t4 + 2) >> 2;
    d[0][3] = d[1][2] = d[2][1] = d[3][0] = (t3 + 2 * t4 + t5 + 2) >> 2;
    d[1][3] = d[2][2] = d[3][1] = (t4 + 2 * t5 + t6 + 2) >> 2;
    d[2][3] = d[3][2] = (t5 + 2 * t6 + t7 + 2) >> 2;
    d[3][3] = (t6 + 2 * t7 + t7 + 2) >> 2;
}

void pred4_diag_down_left4(void *c, const unsigned char *s, int stride, nv_blk4 *d)
{
    int n = -stride, t0, t1, t2, t3;
    t0 = s[n];
    t1 = s[n + 1];
    t2 = s[n + 2];
    t3 = s[n + 3];
    d[0][0] = (t0 + 2 * t1 + t2 + 2) >> 2;
    d[0][1] = d[1][0] = (t1 + 2 * t2 + t3 + 2) >> 2;
    d[0][2] = d[1][1] = d[2][0] = (t2 + 2 * t3 + t3 + 2) >> 2;
    d[0][3] = d[1][2] = d[2][1] = d[3][0] = d[1][3] = d[2][2] = d[3][1] = d[2][3] = d[3][2] = d[3][3] = t3;
}

void pred4_diag_down_right(void *c, const unsigned char *s, int stride, nv_blk4 *d)
{
    unsigned char e[9];
    e[0] = s[3 * stride - 1];
    e[1] = s[2 * stride - 1];
    e[2] = s[stride - 1];
    e[3] = s[-1];
    e[4] = s[-stride - 1];
    e[5] = s[-stride];
    e[6] = s[1 - stride];
    e[7] = s[2 - stride];
    e[8] = s[3 - stride];
    d[0][3] = (e[6] + 2 * e[7] + e[8] + 2) >> 2;
    d[0][2] = d[1][3] = (e[5] + 2 * e[6] + e[7] + 2) >> 2;
    d[0][1] = d[1][2] = d[2][3] = (e[4] + 2 * e[5] + e[6] + 2) >> 2;
    d[0][0] = d[1][1] = d[2][2] = d[3][3] = (e[3] + 2 * e[4] + e[5] + 2) >> 2;
    d[1][0] = d[2][1] = d[3][2] = (e[2] + 2 * e[3] + e[4] + 2) >> 2;
    d[2][0] = d[3][1] = (e[1] + 2 * e[2] + e[3] + 2) >> 2;
    d[3][0] = (e[0] + 2 * e[1] + e[2] + 2) >> 2;
}

void pred4_vertical_right(void *c, const unsigned char *s, int stride, nv_blk4 *d)
{
    unsigned char e[9];
    e[0] = s[3 * stride - 1];
    e[1] = s[2 * stride - 1];
    e[2] = s[stride - 1];
    e[3] = s[-1];
    e[4] = s[-stride - 1];
    e[5] = s[-stride];
    e[6] = s[1 - stride];
    e[7] = s[2 - stride];
    e[8] = s[3 - stride];
    d[0][3] = (e[8] + e[7] + 1) >> 1;
    d[1][3] = (e[8] + 2 * e[7] + e[6] + 2) >> 2;
    d[0][2] = d[2][3] = (e[7] + e[6] + 1) >> 1;
    d[1][2] = d[3][3] = (e[7] + 2 * e[6] + e[5] + 2) >> 2;
    d[0][1] = d[2][2] = (e[6] + e[5] + 1) >> 1;
    d[1][1] = d[3][2] = (e[6] + 2 * e[5] + e[4] + 2) >> 2;
    d[0][0] = d[2][1] = (e[5] + e[4] + 1) >> 1;

    d[1][0] = d[3][1] = (e[5] + 2 * e[4] + e[3] + 2) >> 2;
    d[2][0] = (e[4] + 2 * e[3] + e[2] + 2) >> 2;
    d[3][0] = (e[3] + 2 * e[2] + e[1] + 2) >> 2;
}

void pred4_horizontal_down(void *c, const unsigned char *s, int stride, nv_blk4 *d)
{
    unsigned char e[9];
    e[0] = s[3 * stride - 1];
    e[1] = s[2 * stride - 1];
    e[2] = s[stride - 1];
    e[3] = s[-1];
    e[4] = s[-stride - 1];
    e[5] = s[-stride];
    e[6] = s[1 - stride];
    e[7] = s[2 - stride];
    e[8] = s[3 - stride];
    d[0][3] = (e[7] + 2 * e[6] + e[5] + 2) >> 2;
    d[0][2] = (e[6] + 2 * e[5] + e[4] + 2) >> 2;
    d[0][1] = d[1][3] = (e[5] + 2 * e[4] + e[3] + 2) >> 2;
    d[0][0] = d[1][2] = (e[4] + e[3] + 1) >> 1;
    d[1][1] = d[2][3] = (e[4] + 2 * e[3] + e[2] + 2) >> 2;
    d[1][0] = d[2][2] = (e[3] + e[2] + 1) >> 1;
    d[2][1] = d[3][3] = (e[3] + 2 * e[2] + e[1] + 2) >> 2;
    d[2][0] = d[3][2] = (e[2] + e[1] + 1) >> 1;
    d[3][1] = (e[2] + 2 * e[1] + e[0] + 2) >> 2;
    d[3][0] = (e[1] + e[0] + 1) >> 1;
}

void pred4_vertical_left(void *c, const unsigned char *s, int stride, nv_blk4 *d)
{
    unsigned char e[13];
    e[0] = s[3 * stride - 1];
    e[1] = s[2 * stride - 1];
    e[2] = s[stride - 1];
    e[3] = s[-1];
    e[4] = s[-stride - 1];
    e[5] = s[-stride];
    e[6] = s[1 - stride];
    e[7] = s[2 - stride];
    e[8] = s[3 - stride];
    e[9] = s[4 - stride];
    e[10] = s[5 - stride];
    e[11] = s[6 - stride];
    e[12] = s[7 - stride];
    d[0][0] = (e[5] + e[6] + 1) >> 1;
    d[1][0] = (e[5] + 2 * e[6] + e[7] + 2) >> 2;
    d[0][1] = d[2][0] = (e[6] + e[7] + 1) >> 1;
    d[1][1] = d[3][0] = (e[6] + 2 * e[7] + e[8] + 2) >> 2;
    d[0][2] = d[2][1] = (e[7] + e[8] + 1) >> 1;
    d[1][2] = d[3][1] = (e[7] + 2 * e[8] + e[9] + 2) >> 2;
    d[0][3] = d[2][2] = (e[8] + e[9] + 1) >> 1;
    d[1][3] = d[3][2] = (e[8] + 2 * e[9] + e[10] + 2) >> 2;
    d[2][3] = (e[9] + e[10] + 1) >> 1;
    d[3][3] = (e[9] + 2 * e[10] + e[11] + 2) >> 2;
}
