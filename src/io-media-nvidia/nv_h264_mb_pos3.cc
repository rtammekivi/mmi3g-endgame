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
    int px, py;
    if (!d->mbaff) {
        int n = gq_div(d->width, 16);
        px = mb % n * 16;
        py = mb / n * 16;
        *top = py;
        *ls = d->ls;
        *cs = d->cs;
        dst[0] = d->plane[0] + d->ls * py + px;
        dst[1] = d->plane[1] + d->cs * (py >> 1) + (px >> 1);
        dst[2] = d->plane[2] + d->cs * (py >> 1) + (px >> 1);
        *w = d->width;
        *f = d->f1914;
        *x = px;
        *y = py;
        return;
    }
    int m = mb / 2;
    int n = gq_div(d->width, 16);
    px = m % n * 16;
    int ty = m / n * 32;
    *top = ty;
    if (!field) {
        py = ty + mb % 2 * 16;
        *ls = d->ls;
        *cs = d->cs;
        dst[0] = d->plane[0] + d->ls * py + px;
        dst[1] = d->plane[1] + d->cs * (py >> 1) + (px >> 1);
        dst[2] = d->plane[2] + d->cs * (py >> 1) + (px >> 1);
        *w = d->width;
        *f = d->f1914;
        *x = px;
        *y = py;
        return;
    }
    *ls = d->ls * 2;
    *cs = d->cs * 2;
    dst[0] = d->plane[0] + d->ls * (ty + mb % 2) + px;
    dst[1] = d->plane[1] + d->cs * ((ty >> 1) + mb % 2) + (px >> 1);
    dst[2] = d->plane[2] + d->cs * ((ty >> 1) + mb % 2) + (px >> 1);
    *w = d->width;
    *f = d->f1914 >> 1;
    *x = px;
    *y = ty >> 1;
}
