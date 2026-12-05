/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __sdivsi3_i4=0x08045000 */
struct fm_flags {
    unsigned short flags;
    char pad[8];
};

struct fm_mb {
    short addr;
    short slice;
    char pad4[40 - 4];
    short a;
    short b;
    short na;
    short nb;
    short nc;
    short nd;
    char pad52[0x1c4 - 52];
};

struct fm_res {
    char pad0[0xf64];
};

struct fm_sub {
    int x0;
    fm_flags *flags;
    fm_flags *cur_flags;
    fm_mb *mbs;
    fm_mb *cur;
    fm_res *res;
    fm_res *cur_res;
    char pad28[36 - 28];
    int slice;
};

struct fm_sh {
    int field;
    int qp;
    int mb;
};

struct fm_ctx {
    char pad0[64];
    fm_sub sub;
    char pad68[0x6c64 - 64 - sizeof(fm_sub)];
    int width;
    char pad6c68[0x6c70 - 0x6c68];
    int mbaff;
    char pad6c74[0x6c7c - 0x6c74];
    fm_sh sh;
};

struct fm_parser {
    char pad0[68];
    fm_ctx ctx;
};

#define c (&p->ctx)

void fm_mb_nbrs(fm_parser *p) __asm__("FUN_081d0e40");
void fm_mb_nbrs(fm_parser *p)
{
    int mb = c->sh.mb;
    c->sub.cur = &c->sub.mbs[mb];
    c->sub.cur_res = &c->sub.res[mb];
    c->sub.cur->slice = c->sub.slice;
    c->sub.flags[mb].flags |= 1;
    if (c->mbaff) {
        if ((c->sh.mb >> 1) < c->width)
            c->sub.cur->b = c->sub.cur->nb = c->sub.cur->nc = c->sub.cur->nd = -2;
        else {
            c->sub.cur->b = c->sub.cur->nb = (c->sh.mb & -2) - 2 * c->width;
            c->sub.cur->nc = c->sub.cur->nb + 2;
            c->sub.cur->nd = c->sub.cur->nb - 2;
        }
        if ((c->sh.mb >> 1) % c->width == 0)
            c->sub.cur->a = c->sub.cur->na = c->sub.cur->nd = -2;
        else
            c->sub.cur->a = c->sub.cur->na = (c->sh.mb - 2) & -2;
        if (((c->sh.mb >> 1) + 1) % c->width == 0)
            c->sub.cur->nc = -2;
    } else {
        c->sub.cur->a = c->sub.cur->na = c->sh.mb % c->width == 0 ? -1 : c->sh.mb - 1;
        c->sub.cur->b = c->sub.cur->nb = c->sh.mb >= c->width ? c->sh.mb - c->width : -1;
        c->sub.cur->nc = c->sub.cur->nd = -1;
        if (c->sub.cur->na >= 0 && c->sub.cur->nb >= 0)
            c->sub.cur->nd = c->sub.cur->nb - 1;
        if (c->sub.cur->nb >= 0 && (c->sh.mb + 1) % c->width != 0)
            c->sub.cur->nc = c->sub.cur->nb + 1;
    }
    if (c->sub.cur->na >= 0 && ((c->sub.flags[c->sub.cur->na].flags & 1) == 0 || c->sub.mbs[c->sub.cur->na].slice != c->sub.slice))
        c->sub.cur->na = -2;
    if (c->sub.cur->nb >= 0 && ((c->sub.flags[c->sub.cur->nb].flags & 1) == 0 || c->sub.mbs[c->sub.cur->nb].slice != c->sub.slice))
        c->sub.cur->nb = -2;
    if (c->sub.cur->nc >= 0 && ((c->sub.flags[c->sub.cur->nc].flags & 1) == 0 || c->sub.mbs[c->sub.cur->nc].slice != c->sub.slice))
        c->sub.cur->nc = -2;
    if (c->sub.cur->nd >= 0 && ((c->sub.flags[c->sub.cur->nd].flags & 1) == 0 || c->sub.mbs[c->sub.cur->nd].slice != c->sub.slice))
        c->sub.cur->nd = -2;
}
