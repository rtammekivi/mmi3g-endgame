/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
typedef unsigned char nv_blk4[4];
void pred4_vertical_left4(void *c, const unsigned char *s, int stride, nv_blk4 *d) __asm__("FUN_08288320");

void pred4_vertical_left4(void *c, const unsigned char *s, int stride, nv_blk4 *d)
{
    int n = -stride;
    unsigned t0, t1, t2, t3;
    t0 = s[n];
    t1 = s[n + 1];
    t2 = s[n + 2];
    t3 = s[n + 3];
    d[0][0] = (t0 + t1 + 1) >> 1;
    d[1][0] = (t0 + 2 * t1 + t2 + 2) >> 2;
    d[0][1] = d[2][0] = (t1 + t2 + 1) >> 1;
    d[1][1] = d[3][0] = (t1 + 2 * t2 + t3 + 2) >> 2;
    d[0][2] = d[2][1] = (t2 + t3 + 1) >> 1;
    {
        unsigned char *p = &d[3][1];
        unsigned v = (t2 + 2 * t3 + t3 + 2) >> 2;
        *p = v;
        d[1][2] = v;
    }
    d[0][3] = d[2][2] = (t3 + t3 + 1) >> 1;
    d[1][3] = d[3][2] = t3;
    d[2][3] = (t3 + t3 + 1) >> 1;
    d[3][3] = t3;
}
