/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
unsigned char qpel_hv(void *c, int w, int h, int x, int y, const unsigned char *s, int stride, int *mh, int *mv) __asm__("FUN_0828ad60");

static inline int nv_clamp(int v, int lo, int hi)
{
    return v < lo ? lo : v > hi ? hi : v;
}

unsigned char qpel_hv(void *ctx, int w, int h, int x, int y, const unsigned char *s, int stride, int *mh, int *mv)
{
    unsigned char t[6][6];
    if (x > 1 && y > 1 && x < w - 4 && y < h - 4) {
        int k = stride * (y - 2) + x;
        for (int i = 0; i < 6; i++) {
            const unsigned char *q = s + k;
            t[i][0] = q[-2];
            t[i][1] = q[-1];
            t[i][2] = q[0];
            t[i][3] = q[1];
            t[i][4] = q[2];
            t[i][5] = q[3];
            k += stride;
        }
    } else {
        for (int i = 0; i < 6; i++)
            for (int j = 0; j < 6; j++) {
                int r = j - 2;
                t[j][i] = s[nv_clamp(x + i - 2, 0, w - 1) + stride * nv_clamp(y + r, 0, h - 1)];
            }
    }
    int c0 = 20 * (t[2][0] + t[3][0]) + (t[0][0] - 5 * t[1][0]) - 5 * t[4][0] + t[5][0];
    int c1 = 20 * (t[2][1] + t[3][1]) + (t[0][1] - 5 * t[1][1]) - 5 * t[4][1] + t[5][1];
    int c2 = 20 * (t[2][2] + t[3][2]) + (t[0][2] - 5 * t[1][2]) - 5 * t[4][2] + t[5][2];
    int c3 = 20 * (t[2][3] + t[3][3]) + (t[0][3] - 5 * t[1][3]) - 5 * t[4][3] + t[5][3];
    int c4 = 20 * (t[2][4] + t[3][4]) + (t[0][4] - 5 * t[1][4]) - 5 * t[4][4] + t[5][4];
    int c5 = 20 * (t[2][5] + t[3][5]) + (t[0][5] - 5 * t[1][5]) - 5 * t[4][5] + t[5][5];
    int r = nv_clamp((20 * (c2 + c3) + (c0 - 5 * c1) - 5 * c4 + c5 + 512) >> 10, 0, 255);
    *mh = c2;
    *mv = c3;
    return r;
}
