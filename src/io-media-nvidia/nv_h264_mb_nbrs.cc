/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __sdivsi3_i4=0x08045000 */
struct fz_mmb {
    int avail;
    int x4;
    int x8;
    int field;
    char pad[112 - 16];
};

struct fz_nbr {
    fz_mmb *cur;
    char pad4[20 - 4];
    fz_mmb *mbs;
    char pad18[32 - 24];
    int col;
    int pos;
    int left;
    int top;
    int left2;
    int top2;
};

struct fz_mctx {
    char pad0[0x4b24];
    int last;
    char pad1[0x4efc - 0x4b28];
    fz_nbr nb;
    char pad4[0x6c64 - 0x4efc - sizeof(fz_nbr)];
    int width;
};

struct fz_mparser {
    char pad0[68];
    fz_mctx ctx;

    void InitMbFrame(int mb) __asm__("FUN_081d78e0");
    void InitMbField(int mb) __asm__("FUN_081d7a00");
};

void fz_mparser::InitMbFrame(int mb)
{
    fz_mctx *c = &ctx;
    int w = c->width;
    int w2 = w + 2;
    if (mb == c->last + 1) {
        c->nb.pos = c->nb.pos + 1 >= w2 ? 0 : c->nb.pos + 1;
        c->nb.col = c->nb.col + 1 >= c->width ? 0 : c->nb.col + 1;
    } else {
        c->nb.pos = mb % w2;
        c->nb.col = mb % w;
    }
    c->last = mb;
    fz_mmb *m = &c->nb.mbs[c->nb.pos];
    m->avail = 1;
    c->nb.cur = m;
    int l = c->nb.pos - 1;
    if (l < 0)
        l += w2;
    c->nb.left = l;
    c->nb.left |= c->nb.mbs[l].avail - 1;
    int t = c->nb.pos + 2;
    if (t >= w2)
        t -= w2;
    c->nb.top = t;
    c->nb.top |= c->nb.mbs[t].avail - 1;
    if (c->nb.col == 0)
        c->nb.left = -1;
    c->nb.left2 = c->nb.left;
    c->nb.top2 = c->nb.top;
}

void fz_mparser::InitMbField(int mb)
{
    fz_mctx *c = &ctx;
    int w = c->width;
    int w2 = w * 2 + 4;
    if (mb == c->last + 1) {
        c->nb.pos = c->nb.pos + 1 >= w2 ? 0 : c->nb.pos + 1;
        if (!(mb & 1))
            c->nb.col = c->nb.col + 1 >= c->width ? 0 : c->nb.col + 1;
    } else {
        c->nb.pos = mb % w2;
        c->nb.col = (mb >> 1) % w;
    }
    c->last = mb;
    fz_mmb *m = &c->nb.mbs[c->nb.pos];
    m->avail = 1;
    c->nb.cur = m;
    int pos = c->nb.pos & ~1;
    int l = pos - 2;
    if (l < 0)
        l += w2;
    c->nb.left = l;
    c->nb.left |= c->nb.mbs[l].avail - 1;
    int t = pos + 4;
    if (t >= w2)
        t -= w2;
    c->nb.top = t;
    c->nb.top |= c->nb.mbs[t].avail - 1;
    if (c->nb.col == 0)
        c->nb.left = -1;
    if ((mb & 1) == 0) {
        int f;
        if (c->nb.left >= 0)
            f = c->nb.mbs[c->nb.left].field;
        else if (c->nb.top >= 0)
            f = c->nb.mbs[c->nb.top].field;
        else
            f = 0;
        c->nb.cur->field = c->nb.mbs[c->nb.pos | 1].field = f;
    }
    c->nb.left2 = c->nb.left | (mb & (c->nb.cur->field ^ c->nb.mbs[c->nb.left].field ^ 1));
    if (~c->nb.cur->field & c->nb.pos & 1)
        c->nb.top2 = c->nb.pos & ~1;
    else
        c->nb.top2 = c->nb.top | ((c->nb.cur->field & c->nb.mbs[c->nb.top].field & ~c->nb.pos) ^ 1);
}
