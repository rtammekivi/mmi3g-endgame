/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
typedef unsigned char nv_blk4[4];
void pred4_horizontal_up(void *c, const unsigned char *s, int stride, nv_blk4 *d) __asm__("FUN_082883e0");

void pred4_horizontal_up(void *c, const unsigned char *s, int stride, nv_blk4 *d)
{
    unsigned char e[4];
    e[0] = s[3 * stride - 1];
    e[1] = s[2 * stride - 1];
    e[2] = s[stride - 1];
    e[3] = s[-1];
    d[0][0] = (e[3] + e[2] + 1) >> 1;
    d[0][1] = (e[3] + 2 * e[2] + e[1] + 2) >> 2;
    d[0][2] = d[1][0] = (e[2] + e[1] + 1) >> 1;
    d[0][3] = d[1][1] = (e[2] + 2 * e[1] + e[0] + 2) >> 2;
    d[1][2] = d[2][0] = (e[1] + e[0] + 1) >> 1;
    d[1][3] = d[2][1] = (e[1] + 2 * e[0] + e[0] + 2) >> 2;
    d[2][2] = d[2][3] = d[3][0] = d[3][1] = d[3][2] = d[3][3] = e[0];
}
