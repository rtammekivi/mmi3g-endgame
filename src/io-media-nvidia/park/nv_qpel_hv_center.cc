/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
unsigned char qpel_hv_c(void *c, int w, int h, int x, int y, const unsigned char *s, int stride, int *t2, int *t3) __asm__("FUN_0828aa60");

static inline int nv_clamp(int v, int lo, int hi)
{
    return v < lo ? lo : v > hi ? hi : v;
}

static inline unsigned char nv_edge(const unsigned char *s, int stride, int w, int h, int x, int y, int dx, int dy)
{
    return s[nv_clamp(x + dx, 0, w - 1) + stride * nv_clamp(y + dy, 0, h - 1)];
}

static inline int nv_tap6(int a, int b, int p, int d, int e, int f)
{
    return 20 * (p + d) + (a - 5 * b) - 5 * e + f;
}

unsigned char qpel_hv_c(void *c, int w, int h, int x, const int y, const unsigned char *s, int stride, int *t2, int *t3)
{
    __asm__ ("" : "+r" (s));
    unsigned char b[6][6];
    int i, j;
    if (x > 1 && y > 1 && x < w - 4 && y < h - 4) {
        int o = stride * (y - 2) + x;
        for (i = 0; i < 6; i++) {
            const unsigned char *q = s + o;
            b[i][0] = q[-2];
            b[i][1] = q[-1];
            b[i][2] = q[0];
            b[i][3] = q[1];
            b[i][4] = q[2];
            b[i][5] = q[3];
            o += stride;
        }
    } else {
        for (i = 0; i < 6; i++)
            for (j = 0; j < 6; j++)
                b[j][i] = nv_edge(s, stride, w, h, x, y, i - 2, j - 2);
    }
    int r0 = nv_tap6(b[0][0], b[0][1], b[0][2], b[0][3], b[0][4], b[0][5]);
    int r2 = nv_tap6(b[2][0], b[2][1], b[2][2], b[2][3], b[2][4], b[2][5]);
    int r1 = nv_tap6(b[1][0], b[1][1], b[1][2], b[1][3], b[1][4], b[1][5]);
    int r5 = nv_tap6(b[5][0], b[5][1], b[5][2], b[5][3], b[5][4], b[5][5]);
    int r3 = nv_tap6(b[3][0], b[3][1], b[3][2], b[3][3], b[3][4], b[3][5]);
    int r4 = nv_tap6(b[4][0], b[4][1], b[4][2], b[4][3], b[4][4], b[4][5]);
    __asm__ ("" : "+r" (r4));
    __asm__ ("" : "+r" (r4));
    int v = nv_clamp(nv_tap6(r0, r1, r2, r3, r4, r5) + 512 >> 10, 0, 255);
    *t2 = r2;
    *t3 = r3;
    return v;
}
