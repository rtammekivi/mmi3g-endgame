/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing -fno-if-conversion */
/* asmtree-syms: __sdivsi3_i4=0x08045000 */
struct fz_mmb {
    int avail;
    char pad[112 - 4];
};

struct fz_mctx {
    char pad0[0x4b24];
    int last;
    char pad1[0x4efc - 0x4b28];
    fz_mmb *cur;
    char pad2[0x4f10 - 0x4f00];
    fz_mmb *mbs;
    char pad3[0x4f1c - 0x4f14];
    int col;
    int pos;
    int left;
    int top;
    int left2;
    int top2;
    char pad4[0x6c64 - 0x4f34];
    int width;
};

struct fz_mparser {
    char pad0[68];
    fz_mctx ctx;

    void InitMbFrame(int mb) __asm__("FUN_081d78e0");
};

void fz_mparser::InitMbFrame(int mb)
{
    int w = ctx.width;
    int w2 = w + 2;
    int col;
    if (mb == ctx.last + 1) {
        int pos = ctx.pos + 1;
        if (pos >= w2)
            pos = 0;
        ctx.pos = pos;
        col = ctx.col + 1;
        if (col >= w)
            col = 0;
    } else {
        ctx.pos = mb % w2;
        col = mb % w;
    }
    ctx.last = mb;
    fz_mmb *m = &ctx.mbs[ctx.pos];
    __asm__ ("" : "+r" (m));
    ctx.col = col;
    m->avail = 1;
    ctx.cur = m;
    int l = ctx.pos - 1;
    if (l < 0)
        l += w2;
    ctx.left = l;
    int t = ctx.pos + 2;
    ctx.left |= ctx.mbs[l].avail - 1;
    if (t >= w2)
        t -= w2;
    ctx.top = t;
    ctx.top |= ctx.mbs[t].avail - 1;
    if (ctx.col == 0)
        ctx.left = -1;
    { __typeof__(ctx.left2) *pbv0_ = &(ctx.left2); *pbv0_ = ctx.left; }
    ctx.top2 = ctx.top;
}
