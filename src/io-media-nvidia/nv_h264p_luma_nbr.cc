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
    char pad6c74[0x6c7c - 0x6c74];
    struct {
        int field;
        int qp;
        int mb;
    } sh;
    int Left() { return sub.cur->left; }
    int Top() { return sub.cur->top; }
    int Mbaff() { return mbaff; }
    int CurMb() { return sh.mb; }
};

struct fy_parser {
    char pad0[68];
    fy_ctx ctx;
};

extern int fy_blk_x[16] __asm__("d_08377a10");
extern int fy_blk_y[16] __asm__("d_08377a50");
extern int fy_blk_idx[16] __asm__("d_08377a90");

void fy_aff_nbr(fy_parser *p, int xn, int yn, int maxw, int *mb, int *x, int *y) __asm__("FUN_081d3b40");

void fy_luma_nbr(fy_parser *p, int blk, int *mba, int *blka, int *mbb, int *blkb) __asm__("FUN_081d3760");

void fy_luma_nbr(fy_parser *p, int blk, int *mba, int *blka, int *mbb, int *blkb)
{
    int x = fy_blk_x[blk];
    int y = fy_blk_y[blk];
    int xn, yn;

    if (x != 0 && y != 0) {
        *blka = fy_blk_idx[(y & 12) | ((x - 4) >> 2)];
        *mba = p->ctx.CurMb();
        *blkb = fy_blk_idx[((y - 4) & 12) | (x >> 2)];
        *mbb = p->ctx.CurMb();
    } else if (x != 0) {
        *blka = fy_blk_idx[(y & 12) | ((x - 4) >> 2)];
        *mba = p->ctx.CurMb();
        if (p->ctx.Mbaff()) {
            fy_aff_nbr(p, fy_blk_x[blk], fy_blk_y[blk] - 1, 16, mbb, &xn, &yn);
            *blkb = fy_blk_idx[(yn & 12) | (xn >> 2)];
        } else {
            *mbb = p->ctx.Top();
            *blkb = blk + 10;
        }
    } else if (y != 0) {
        if (p->ctx.Mbaff()) {
            fy_aff_nbr(p, -1, fy_blk_y[blk], 16, mba, &xn, &yn);
            *blka = fy_blk_idx[(yn & 12) | (xn >> 2)];
        } else {
            *mba = p->ctx.Left();
            *blka = blk + 5;
        }
        *blkb = fy_blk_idx[((y - 4) & 12) | (x >> 2)];
        *mbb = p->ctx.CurMb();
    } else {
        if (p->ctx.Mbaff()) {
            fy_aff_nbr(p, -1, 0, 16, mba, &xn, &yn);
            *blka = fy_blk_idx[(yn & 12) | (xn >> 2)];
            fy_aff_nbr(p, fy_blk_x[blk], fy_blk_y[blk] - 1, 16, mbb, &xn, &yn);
            *blkb = fy_blk_idx[(yn & 12) | (xn >> 2)];
        } else {
            *mba = p->ctx.Left();
            *blka = blk + 5;
            *mbb = p->ctx.Top();
            *blkb = blk + 10;
        }
    }
}
