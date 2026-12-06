/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gv_mb {
    int x0;
    int type;
    int blk;
    int field;
    char pad16[112 - 16];
};

struct gv_blk {
    unsigned short flags;
    char pad[8];
};

struct gv_info {
    int x0;
    short type;
    short x6;
    signed char sub[4];
    char pad[452 - 12];
};

struct gv_mvd {
    char pad0[0x540];
    short mvd[2][4][4][2];
    char pad[0xf64 - 0x540 - 128];
};

struct gv_nb {
    gv_mb *cur;
    char pad4[20 - 4];
    gv_mb *mbs;
    char pad24[56 - 24];
    int a[4][4];
    int b[4][4];
    int done;
};

struct gv_ctx {
    char pad0[64];
    int x64;
    gv_blk *blks;
    int x72;
    gv_info *infos;
    int x80;
    gv_mvd *mvds;
    char pad88[0x4b2c - 88];
    int idx;
    int comp;
    int list;
    char pad4b38[0x4efc - 0x4b38];
    gv_nb nb;
    char pad[0x6c70 - 0x4efc - sizeof(gv_nb)];
    int mbaff;
};

struct gv_parser {
    char pad0[68];
    gv_ctx c;
};

int gv_part_pred(unsigned int t, int i) __asm__("FUN_0824d940");
int gv_sub_pred(unsigned int t) __asm__("FUN_0824da00");
void gv_part_nbrs(gv_parser *p) __asm__("FUN_081d71c0");

int gv_mvd_ctx(gv_parser *p, int base) __asm__("FUN_081d8fa0");

int gv_mvd_ctx(gv_parser *p, int base)
{
#define c (&p->c)
    int v, pr, sa, sb;
    if (!c->nb.done)
        gv_part_nbrs(p);
    int va, vb, ma, ba, xa, mb, bb, xb;
    va = c->nb.a[c->idx][c->comp];
    ma = va >> 4;
    ba = (va >> 2) & 3;
    xa = va & 3;
    vb = c->nb.b[c->idx][c->comp];
    mb = vb >> 4;
    bb = (vb >> 2) & 3;
    xb = vb & 3;
    if (base == 40)
        v = 0;
    else
        v = 1;
    if (ma >= 0) {
        if (c->infos[c->nb.mbs[ma].blk].type == 35 || c->infos[c->nb.mbs[ma].blk].type == 86)
            if (gv_sub_pred(c->infos[c->nb.mbs[ma].blk].sub[ba]) == c->list || gv_sub_pred(c->infos[c->nb.mbs[ma].blk].sub[ba]) == 2)
                pr = 1;
            else
                pr = 0;
        else
            if (gv_part_pred(c->infos[c->nb.mbs[ma].blk].type, ba) == c->list || gv_part_pred(c->infos[c->nb.mbs[ma].blk].type, ba) == 2)
                pr = 1;
            else
                pr = 0;
    }
    if (ma < 0 || (c->blks[c->nb.mbs[ma].blk].flags & 0x108) || !pr)
        sa = 0;
    else {
        sa = __builtin_abs(c->mvds[c->nb.mbs[ma].blk].mvd[c->list][ba][xa][v]);
        if (v == 1 && c->mbaff && !c->nb.cur->field && c->nb.mbs[ma].field)
            sa *= 2;
        else if (v == 1 && c->mbaff && c->nb.cur->field && !c->nb.mbs[ma].field)
            sa /= 2;
    }
    if (mb >= 0) {
        if (c->infos[c->nb.mbs[mb].blk].type == 35 || c->infos[c->nb.mbs[mb].blk].type == 86)
            if (gv_sub_pred(c->infos[c->nb.mbs[mb].blk].sub[bb]) == c->list || gv_sub_pred(c->infos[c->nb.mbs[mb].blk].sub[bb]) == 2)
                pr = 1;
            else
                pr = 0;
        else
            if (gv_part_pred(c->infos[c->nb.mbs[mb].blk].type, bb) == c->list || gv_part_pred(c->infos[c->nb.mbs[mb].blk].type, bb) == 2)
                pr = 1;
            else
                pr = 0;
    }
    if (mb < 0 || (c->blks[c->nb.mbs[mb].blk].flags & 0x108) || !pr)
        sb = 0;
    else {
        sb = __builtin_abs(c->mvds[c->nb.mbs[mb].blk].mvd[c->list][bb][xb][v]);
        if (v == 1 && c->mbaff && !c->nb.cur->field && c->nb.mbs[mb].field)
            sb *= 2;
        else if (v == 1 && c->mbaff && c->nb.cur->field && !c->nb.mbs[mb].field)
            sb /= 2;
    }
    int sum = sa + sb;
    if (sum < 3)
        return 0;
    return sum > 32 ? 2 : 1;
}
