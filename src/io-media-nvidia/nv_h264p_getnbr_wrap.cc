/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct fy_ctx {
    char pad0[0x6c70];
    int mbaff;
};

struct fy_parser {
    char pad0[68];
    fy_ctx ctx;
};

void fy_blk_nbr(fy_parser *p, int blk, int *a, int *b, int *c, int *d, int e, int *f, int *g) __asm__("FUN_081d35c0");
void fy_nonaff_nbr(fy_parser *p, int xn, int yn, int maxw, int *mb, int *x, int *y) __asm__("FUN_081d3a60");
void fy_aff_nbr(fy_parser *p, int xn, int yn, int maxw, int *mb, int *x, int *y) __asm__("FUN_081d3b40");

void fy_blk_nbr_thunk(fy_parser *p, int blk, int *a, int *b, int *c, int *d, int e, int *f, int *g) __asm__("FUN_081d39e0");
void fy_get_nbr(fy_parser *p, int xn, int yn, int luma, int *mb, int *x, int *y) __asm__("FUN_081d3a00");

void fy_blk_nbr_thunk(fy_parser *p, int blk, int *a, int *b, int *c, int *d, int e, int *f, int *g)
{
    fy_blk_nbr(p, blk, a, b, c, d, e, f, g);
}

void fy_get_nbr(fy_parser *p, int xn, int yn, int luma, int *mb, int *x, int *y)
{
    int maxw = luma ? 16 : 8;

    if (!p->ctx.mbaff)
        fy_nonaff_nbr(p, xn, yn, maxw, mb, x, y);
    else
        fy_aff_nbr(p, xn, yn, maxw, mb, x, y);
}
