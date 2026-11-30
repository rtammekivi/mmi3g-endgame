/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct fy_mb {
    char pad0[44];
    short left;
    short top;
};

struct fy_sub {
    int x0;
    void *flags;
    void *cur_flags;
    fy_mb *mbs;
    fy_mb *cur;
};

struct fy_ctx {
    char pad0[64];
    fy_sub sub;
    char pad54[0x6c70 - 0x54];
    int mbaff;
    char pad6c74[0x6c84 - 0x6c74];
    int mb;
};

struct fy_parser {
    char pad0[68];
    fy_ctx ctx;
};

void fy_aff_nbr(fy_parser *p, int xn, int yn, int maxw, int *mb, int *x, int *y) __asm__("FUN_081d3b40");

void fy_blk_nbr(fy_parser *p, int blk, int *a, int *b, int *c, int *d, int e, int *f, int *g) __asm__("FUN_081d35c0");
void fy_blk_nbr(fy_parser *p, int blk, int *a, int *b, int *c, int *d, int e, int *f, int *g)
{
    fy_ctx *ctx = &p->ctx;

    if (!ctx->mbaff) {
        if (blk & 1) {
            *a = ctx->mb;
            *b = blk - 1;
            if (blk & 2) {
                *c = ctx->mb;
                *d = 1;
            } else {
                *c = ctx->sub.cur->top;
                *d = 3;
            }
        } else {
            *a = ctx->sub.cur->left;
            *b = blk + 1;
            if (blk & 2) {
                *c = ctx->mb;
                *d = 0;
            } else {
                *c = ctx->sub.cur->top;
                *d = 2;
            }
        }
    } else {
        int x = blk % 2 * 8;
        int y = blk / 2 * 8;
        int xn, yn;
        fy_aff_nbr(p, x - 1, y, 16, a, &xn, &yn);
        *b = ((yn & 8) >> 2) | ((xn & 8) >> 3);
        fy_aff_nbr(p, x, y - 1, 16, c, &xn, &yn);
        *d = ((yn & 8) >> 2) | ((xn & 8) >> 3);
    }
}
