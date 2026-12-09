/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct nv_mc {
    typedef unsigned char (nv_mc::*qpel_fn)(int w, int h, int x, int y, const unsigned char *s, int stride);

    char pad0[0xb4];
    qpel_fn ops[16];
    char pad1[0x1b8 - 0xb4 - 16 * 8];
    int off;

    void copy4(const unsigned *s, unsigned *d, unsigned char n, unsigned stride) __asm__("FUN_08289380");
    void copy8(const unsigned *s, unsigned *d, unsigned char n, unsigned stride) __asm__("FUN_082893e0");
    void luma(int w, int h, int x, int y, const int *mv, int n, int m, const unsigned char *src, int stride,
              unsigned char *dst) __asm__("FUN_08289180");
};

void nv_mc::luma(int w, int h, int x, int y, const int *mv, int n, int m, const unsigned char *src, int stride,
                 unsigned char *dst)
{
    int i, j;
    if (off)
        return;
    int ix = (mv[0] >> 2) + x;
    int iy = (mv[1] >> 2) + y;
    int fx = mv[0] & 3;
    int fy = mv[1] & 3;
    int idx = fy << 2 | fx;
    if (idx == 0) {
        if (ix > 7 && iy > 7 && ix < w - n - 1 && iy < h - m - 1) {
            const unsigned char *p = &src[stride * iy + ix];
            if (n == 4) {
                copy4((const unsigned *)p, (unsigned *)dst, m, stride);
                return;
            }
            if (n == 8) {
                copy8((const unsigned *)p, (unsigned *)dst, m, stride);
                return;
            }
        }
    }
    for (j = 0; j < m; j++)
        for (i = 0; i < n; i++)
            dst[16 * j + i] = (this->*ops[idx])(w, h, ix + i, iy + j, src, stride);
}
