/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __sdivsi3_i4=0x08045000 */
struct gp_ctx {
    char pad[0x18f8];
    int width;
    char pad18fc[0x190c - 0x18fc];
    int mbaff;
    char pad1910[4];
    int f1914;
    char pad1918[0x19f4 - 0x1918];
    unsigned char *luma;
    unsigned char chroma[0x1c54 - 0x19f8];
    int stride;
};

static inline int gp_div(int a, int b)
{
    return a / b;
}

void gp_mb_pos(gp_ctx *const d, int mb, int field, unsigned char **dst, int *stride, int *x, int *y, int *w, int *f)
    __asm__("FUN_081e7bc0");
void gp_mb_pos(gp_ctx *const d, int mb, int field, unsigned char **dst, int *stride, int *x, int *y, int *w, int *f)
{
    int px, py;
    if (!d->mbaff) {
        int n = gp_div(d->width, 16);
        px = mb % n * 16;
        py = mb / n * 16;
        *stride = d->stride;
        dst[0] = d->luma + d->stride * py + px;
        dst[1] = d->chroma + d->stride * (py >> 1) + px;
        *w = d->width;
        *f = d->f1914;
        *x = px;
        *y = py;
        return;
    }
    int m = mb / 2;
    int n = gp_div(d->width, 16);
    px = m % n * 16;
    int ty = m / n * 32;
    if (!field) {
        py = ty + mb % 2 * 16;
        *stride = d->stride;
        dst[0] = d->luma + d->stride * py + px;
        dst[1] = d->chroma + d->stride * (py >> 1) + px;
        *w = d->width;
        *f = d->f1914;
        *x = px;
        *y = py;
        return;
    }
    *stride = d->stride * 2;
    dst[0] = d->luma + d->stride * (ty + mb % 2) + px;
    dst[1] = d->chroma + d->stride * ((ty >> 1) + mb % 2) + px;
    *w = d->width;
    *f = d->f1914 >> 1;
    *x = px;
    *y = ty >> 1;
}
