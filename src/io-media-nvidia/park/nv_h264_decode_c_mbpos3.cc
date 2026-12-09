/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __sdivsi3_i4=0x08045000 */
struct gq_ctx {
    char pad[0x18f8];
    int width;
    char pad18fc[0x190c - 0x18fc];
    int mbaff;
    char pad1910[4];
    int f1914;
    char pad1918[0x19f4 - 0x1918];
    unsigned char *plane[3];
    int ls;
    int cs;
};

static inline int gq_div(int a, int b)
{
    return a / b;
}

void gq_mb_pos(gq_ctx *d, int mb, int field, unsigned char **dst, int *ls, int *cs, int *top, int *x, int *y,
               int *w, int *f) __asm__("FUN_081e79e0");
void gq_mb_pos(gq_ctx *d, int mb, int field, unsigned char **dst, int *ls, int *cs, int *top, int *x, int *y,
               int *w, int *f)
{
    __asm__ ("" : "+r" (top));
    __asm__ ("" : "+r" (top));
    if (__builtin_expect(!d->mbaff, 0)) {
        int n = gq_div(d->width, 16);
        int px = mb % n * 16;
        int py = mb / n * 16;
        *top = py;
        *ls = d->ls;
        *cs = d->cs;
        dst[0] = d->plane[0] + py * d->ls + px;
        dst[2] = d->plane[2] + (py >> 1) * d->cs + (px >> 1);
        dst[1] = d->plane[1] + (py >> 1) * d->cs + (px >> 1);
        *w = d->width;
        *f = d->f1914;
        *x = px;
        *y = py;
        return;
    }
    int m = mb / 2;
    int n = gq_div(d->width, 16);
    int px = m % n * 16;
    int py = m / n * 32;
    *top = py;
    if (!field) {
        py += (mb - m * 2) * 16;
        *ls = d->ls;
        *cs = d->cs;
        dst[0] = d->plane[0] + py * d->ls + px;
        dst[1] = d->plane[1] + (py >> 1) * d->cs + (px >> 1);
        *w = d->width;
        dst[2] = d->plane[2] + (py >> 1) * d->cs + (px >> 1);
        *f = d->f1914;
        *x = px;
        *y = py;
        return;
    }
    int p = mb - m * 2;
    *ls = d->ls * 2;
    *cs = d->cs * 2;
    dst[0] = d->plane[0] + (py + p) * d->ls + px;
    dst[1] = d->plane[1] + (p + (py >> 1)) * d->cs + (px >> 1);
    *w = d->width;
    dst[2] = d->plane[2] + (p + (py >> 1)) * d->cs + (px >> 1);
    *f = d->f1914 >> 1;
    *x = px;
    *y = py >> 1;
}
