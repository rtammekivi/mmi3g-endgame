/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gk_mb {
    int x0;
    int type;
    int blk;
    int field;
    char pad16[80 - 16];
    int ref[2][4];
};

struct gk_blk {
    unsigned short flags;
    char pad[8];
};

struct gk_info {
    int x0;
    short type;
    short x6;
    signed char sub[4];
    char pad[452 - 12];
};

struct gk_nb {
    gk_mb *cur;
    char pad4[20 - 4];
    gk_mb *mbs;
    char pad24[56 - 24];
    int a[4][4];
    int b[4][4];
    int done;
};

struct gk_ctx {
    char pad0[64];
    int x64;
    gk_blk *blks;
    int x72;
    gk_info *infos;
    char pad80[0x4b2c - 80];
    int idx;
    int comp;
    int list;
    char pad4b38[0x4efc - 0x4b38];
    gk_nb nb;
    char pad[0x6c70 - 0x4efc - sizeof(gk_nb)];
    int mbaff;
};

struct gk_parser {
    char pad0[68];
    gk_ctx c;
};

int gk_part_pred(unsigned int t, int i) __asm__("FUN_0824d940");
int gk_sub_pred(unsigned int t) __asm__("FUN_0824da00");
void gk_part_nbrs(gk_parser *p) __asm__("FUN_081d71c0");

int gk_ref_ctx(gk_parser *p) __asm__("FUN_081d8b80");

int gk_ref_ctx(gk_parser *p)
{
#define c (&p->c)
    int za, zb, pa, pb, ca, cb;
    if (!c->nb.done)
        gk_part_nbrs(p);
    int va, vb, ma, ba, mb, bb;
    va = c->nb.a[c->idx][0];
    ma = va >> 4;
    ba = (va >> 2) & 3;
    vb = c->nb.b[c->idx][0];
    mb = vb >> 4;
    bb = (vb >> 2) & 3;
    if (ma >= 0) {
        if (c->mbaff == 1 && !c->nb.cur->field && c->nb.mbs[ma].field)
            za = c->nb.mbs[ma].ref[c->list][ba] <= 1;
        else
            za = c->nb.mbs[ma].ref[c->list][ba] <= 0;
        if (c->infos[c->nb.mbs[ma].blk].type == 35 || c->infos[c->nb.mbs[ma].blk].type == 86)
            if (gk_sub_pred(c->infos[c->nb.mbs[ma].blk].sub[ba]) == c->list || gk_sub_pred(c->infos[c->nb.mbs[ma].blk].sub[ba]) == 2)
                pa = 1;
            else
                pa = 0;
        else
            if (gk_part_pred(c->infos[c->nb.mbs[ma].blk].type, ba) == c->list || gk_part_pred(c->infos[c->nb.mbs[ma].blk].type, ba) == 2)
                pa = 1;
            else
                pa = 0;
    }
    if (ma < 0 || (c->blks[c->nb.mbs[ma].blk].flags & 0x108) || !pa || za == 1)
        ca = 0;
    else
        ca = 1;
    if (mb >= 0) {
        if (c->mbaff == 1 && !c->nb.cur->field && c->nb.mbs[mb].field)
            zb = c->nb.mbs[mb].ref[c->list][bb] <= 1;
        else
            zb = c->nb.mbs[mb].ref[c->list][bb] <= 0;
        if (c->infos[c->nb.mbs[mb].blk].type == 35 || c->infos[c->nb.mbs[mb].blk].type == 86)
            if (gk_sub_pred(c->infos[c->nb.mbs[mb].blk].sub[bb]) == c->list || gk_sub_pred(c->infos[c->nb.mbs[mb].blk].sub[bb]) == 2)
                pb = 1;
            else
                pb = 0;
        else
            if (gk_part_pred(c->infos[c->nb.mbs[mb].blk].type, bb) == c->list || gk_part_pred(c->infos[c->nb.mbs[mb].blk].type, bb) == 2)
                pb = 1;
            else
                pb = 0;
    }
    if (mb < 0 || (c->blks[c->nb.mbs[mb].blk].flags & 0x108) || !pb || zb == 1)
        cb = 0;
    else
        cb = 1;
    return ca + cb * 2;
}
