/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-gcse -fno-strict-aliasing */
struct gp_pic {
    unsigned char *luma;
    unsigned char chroma[0x1c54 - 0x19f8];
    int stride;
};

struct gp_ctx {
    char pad[0x18f8];
    int width;
    char pad18fc[0x190c - 0x18fc];
    int mbaff;
    char pad1910[4];
    int f1914;
    char pad1918[0x19f4 - 0x1918];
    gp_pic pic;
};

static inline int gp_div(int a, int b)
{
    return a / b;
}

void gp_mb_pos(gp_ctx *d, int mb, int field, unsigned char **dst, int *stride, int *x, int *y, int *w, int *f)
    __asm__("FUN_081e7bc0");
void gp_mb_pos(gp_ctx * const d, int mb, int field, unsigned char **dst, int *stride, int *x, int *y, int *w, int *f)
{
    if (!d->mbaff) {
        int n = gp_div(d->width, 16);
        register __typeof__(d) d_h __asm__("r5") = d;
        gp_pic *p = &d_h->pic;
        int px = mb % n * 16;
        int py = mb / n * 16;
        *stride = p->stride;
        *w = d->width;
        dst[0] = p->luma + py * p->stride + px;
        *f = d->f1914;
        *x = px;
        dst[1] = p->chroma + (py >> 1) * p->stride + px;
        *y = py;
        return;
    }
    int m = mb / 2;
    int n = gp_div(d->width, 16);
    int px = m % n * 16;
    int py = m / n * 32;
    if (!field) {
        gp_pic *p = &d->pic;
        py += (mb - m * 2) * 16;
        *stride = p->stride;
        *y = py;
        dst[0] = p->luma + py * p->stride + px;
        *w = d->width;
        *x = px;
        dst[1] = p->chroma + (py >> 1) * p->stride + px;
        *f = d->f1914;
        return;
    }
    int p = mb - m * 2;
    *stride = d->pic.stride * 2;
    { int z_; __asm__ volatile ("" : "=z" (z_)); }
    dst[0] = d->pic.luma + (py + p) * d->pic.stride + px;
    *w = d->width;
    *f = d->f1914 >> 1;
    dst[1] = d->pic.chroma + (p + (py >> 1)) * d->pic.stride + px;
    *x = px;
    *y = py >> 1;
}
