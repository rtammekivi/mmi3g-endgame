/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct nv_mc {
    char pad0[0x1b8];
    int off;

    void chroma(int w, int h, int x, int y, const int *mv, int n, int m, const unsigned char *su,
                const unsigned char *sv, int stride, unsigned char *du, unsigned char *dv) __asm__("FUN_08288860");
};

static inline int clip(int v, int hi)
{
    int r = 0;
    if (v >= 0) {
        r = v;
        if (v > hi)
            { r = hi; }
    }
    return r;
}

void nv_mc::chroma(int w, int h, int x, int y, const int *mv, int n, int m, const unsigned char *su,
                   const unsigned char *sv, int stride, unsigned char *du, unsigned char *dv)
{
    int i, j, ix, iy, fx, fy;
    if (off)
        { return; }
    fx = mv[0] & 7;
    *(volatile __typeof__(ix) *)&ix = (mv[0] >> 3) + (x >> 1);
    fy = mv[1] & 7;
    *(volatile __typeof__(iy) *)&iy = (mv[1] >> 3) + (y >> 1);
    if (ix >= 0 && iy >= 0 && ix < w - 9 && iy < h - 9) {
        int row = stride * iy;
        if (fx && fy) {
            for (i = 0; i < m / 2; i++) {
                int o = row + ix;
                for (j = 0; j < n / 2; j++, o++) {
                    du[8 * i + j] = ((8 - fx) * (8 - fy) * su[o] + fx * (8 - fy) * su[o + 1] +
                                     (8 - fx) * fy * su[o + stride] + fx * fy * su[o + stride + 1] + 32) >> 6;
                    dv[8 * i + j] = ((8 - fx) * (8 - fy) * sv[o] + fx * (8 - fy) * sv[o + 1] +
                                     (8 - fx) * fy * sv[o + stride] + fx * fy * sv[o + stride + 1] + 32) >> 6;
                }
                row += stride;
            }
        } else if (fx) {
            for (i = 0; i < m / 2; i++) {
                int o = row + ix;
                for (j = 0; j < n / 2; j++, o++) {
                    du[8 * i + j] = ((fx * su[o + 1] + (8 - fx) * su[o]) * 8 + 32) >> 6;
                    dv[8 * i + j] = (((8 - fx) * sv[o] + fx * sv[o + 1]) * 8 + 32) >> 6;
                }
                row += stride;
            }
        } else if (fy) {
            for (i = 0; i < m / 2; i++) {
                int o = row + ix;
                for (j = 0; j < n / 2; j++, o++) {
                    du[8 * i + j] = (((8 - fy) * su[o] + fy * su[o + stride]) * 8 + 32) >> 6;
                    dv[8 * i + j] = (((8 - fy) * sv[o] + fy * sv[o + stride]) * 8 + 32) >> 6;
                }
                row += stride;
            }
        } else {
            for (i = 0; i < m / 2; i++) {
                int o = row + ix;
                for (j = 0; j < n / 2; j++, o++) {
                    du[8 * i + j] = (su[o] * 64 + 32) >> 6;
                    dv[8 * i + j] = (sv[o] * 64 + 32) >> 6;
                }
                row += stride;
            }
        }
    } else if (fx || fy) {
        for (i = 0; i < m / 2; i++) {
            int y0 = clip(iy + i, h - 1);
            int y1 = clip(iy + i + 1, h - 1);
            for (j = 0; j < n / 2; j++) {
                int x0 = clip(ix + j, w - 1);
                int x1 = clip(ix + j + 1, w - 1);
                du[8 * i + j] = ((8 - fx) * (8 - fy) * su[stride * y0 + x0] + fx * (8 - fy) * su[stride * y0 + x1] +
                                 (8 - fx) * fy * su[stride * y1 + x0] + fx * fy * su[stride * y1 + x1] + 32) >> 6;
                dv[8 * i + j] = ((8 - fx) * (8 - fy) * sv[stride * y0 + x0] + fx * (8 - fy) * sv[stride * y0 + x1] +
                                 (8 - fx) * fy * sv[stride * y1 + x0] + fx * fy * sv[stride * y1 + x1] + 32) >> 6;
            }
        }
    } else {
        for (i = 0; i < m / 2; i++) {
            int y0 = clip(iy + i, h - 1);
            for (j = 0; j < n / 2; j++) {
                int x0 = clip(ix + j, w - 1);
                du[8 * i + j] = (su[stride * y0 + x0] * 64 + 32) >> 6;
                dv[8 * i + j] = (sv[stride * y0 + x0] * 64 + 32) >> 6;
            }
        }
    }
}
