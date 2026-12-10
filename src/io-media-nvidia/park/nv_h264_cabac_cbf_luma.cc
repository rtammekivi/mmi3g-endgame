/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-gcse -fno-strict-aliasing */
struct ga_mb {
    int x0;
    int type;
    int blk;
    int field;
    char pad16[40 - 16];
    int i16;
    int cbp;
    int dqp;
    unsigned char cbf[3];
    unsigned char ac[4][2];
    unsigned char luma[16];
    char pad79[80 - 79];
    int ref[2][4];
};

struct ga_blk {
    unsigned short flags;
    char pad[8];
};

struct ga_info {
    int x0;
    short type;
    short x6;
    unsigned char sub[4];
    char pad[452 - 12];
};

struct ga_nb {
    ga_mb *cur;
    char pad4[20 - 4];
    ga_mb *mbs;
    char pad24[36 - 24];
    int top;
    int a;
    int b;
    int left;
    int up;
};

struct ga_ctx {
    char pad0[64];
    int x64;
    ga_blk *blks;
    unsigned short *x72;
    ga_info *infos;
    ga_info *info;
    char pad84[0x4b38 - 84];
    unsigned char st[460][2];
    int range;
    int value;
    char pad4ed8[0x4efc - 0x4ed8];
    ga_nb nb;
    char pad4f34[0x6c70 - 0x4efc - sizeof(ga_nb)];
    int mbaff;
};

struct ga_bits {
    unsigned char *data;
    int x4;
    unsigned int pos;
};

struct ga_parser {
    char pad0[68];
    ga_ctx c;
    char padc[0x7e0c - 68 - sizeof(ga_ctx)];
    ga_bits bs;
};

#define ga_blk4x4 ((const int *)0x082baf2c)

int ga_decision(ga_parser *p, int ctx) __asm__("FUN_081d99c0");

int ga_cbf_luma(ga_parser *p, int cat, int n) __asm__("FUN_081da200");

int ga_cbf_luma(ga_parser *p, const int cat, int n)
{
    ga_ctx *c = &p->c;
    int flag = (*c->x72 >> 8) & 1;
    int a, b, ia, ib;
    if (c->mbaff) {
        int x = ((n >> 1) & 2) | (n & 1);
        int y = ((n >> 2) & 2) | ((n >> 1) & 1);
        int A, ya, B;
        if (x == 0) {
            int cur = c->nb.top;
            ga_mb *m = c->nb.mbs;
            int t = ((cur & 1) << 3 | y * 2) >> (m[c->nb.a].field - m[cur].field + 1);
            A = c->nb.a | ((t >> 2) & 1);
            ya = t & 3;
        } else {
            A = c->nb.top;
            ya = y;
        }
        ia = ga_blk4x4[ya * 4 + ((x - 1) & 3)];
        if (__builtin_expect(y == 0, 1)) {
            int cur = c->nb.top;
            ga_mb *m = c->nb.mbs;
            B = cur & -2;
            int f = m[cur].field;
            if (__builtin_expect((~f & cur & 1) == 0, 1))
                { B = c->nb.b | (1 ^ (f & m[c->nb.b].field & ~cur)); }
        } else
            { B = c->nb.top; }
        ib = ga_blk4x4[((y - 1) & 3) * 4 + x];
        if (A >= 0) {
            ga_mb *m0 = c->nb.mbs; ga_mb *ma = (ga_mb *)(A * 112 + (int)m0);
            int fl = c->blks[ma->blk].flags;
            if (fl & 8)
                { a = 0; }
            else if (c->infos[ma->blk].type == 25)
                { a = 1; }
            else if (__builtin_expect(!!((ma->cbp >> (ia >> 2)) & 1), 1)) {
                if (fl & 16)
                    { a = 1; }
                else
                    { a = ma->luma[ia]; }
            } else
                { a = 0; }
        } else
            { a = flag; }
        if (B >= 0) {
            ga_mb *mb = &c->nb.mbs[B];
            int fl = c->blks[mb->blk].flags;
            if (fl & 8)
                { b = 0; }
            else if (c->infos[mb->blk].type == 25)
                { b = 1; }
            else if ((mb->cbp >> (ib >> 2)) & 1) {
                if (fl & 16)
                    { b = 1; }
                else
                    { b = mb->luma[ib]; }
            } else
                { b = 0; }
        } else
            { b = flag; }
    } else {
        ia = n ^ ((n & 1) << 2) ^ 5;
        ib = n ^ ((n & 2) << 2) ^ 10;
        if (n & 5)
            { a = c->nb.cur->luma[ia]; }
        else if (c->nb.a >= 0) {
            ga_mb *ma = &c->nb.mbs[c->nb.a];
            if (c->blks[ma->blk].flags & 16)
                { a = (ma->cbp >> (ia >> 2)) & 1; }
            else
                { a = ma->luma[ia]; }
        } else
            { a = flag; }
        if (n & 10)
            { b = c->nb.cur->luma[ib]; }
        else if (c->nb.b >= 0) {
            ga_mb *mb = &c->nb.mbs[c->nb.b];
            if (c->blks[mb->blk].flags & 16)
                { b = (mb->cbp >> (ib >> 2)) & 1; }
            else
                { b = mb->luma[ib]; }
        } else
            { b = flag; }
    }
    int r = ga_decision(p, a + b * 2 + cat * 4 + 85);
    c->nb.cur->luma[n] = r;
    return r;
}
