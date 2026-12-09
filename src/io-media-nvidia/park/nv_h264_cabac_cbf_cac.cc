/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-gcse -fno-force-mem */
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
    char pad63[80 - 63];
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

int ga_decision(ga_parser *p, int ctx) __asm__("FUN_081d99c0");
int ga_is_inter(int t) __asm__("FUN_0824da40");

int ga_cbf_chroma_ac(ga_parser *p, int n, int k) __asm__("FUN_081da840");

int ga_cbf_chroma_ac(ga_parser *p, int n0, int k)
{
    register const int n __asm__("r8") = n0;
    ga_ctx *c = &p->c;
    int flag = (*c->x72 >> 8) & 1;
    int a, b, ia, ib;
    if (c->mbaff) {
        int x = n & 1;
        int y = (n >> 1) & 1;
        int A, ia0, B;
        if (x == 0) {
            int cur = c->nb.top;
            ga_mb *m = c->nb.mbs;
            int t = ((cur & 1) << 2 | y * 2) >> (m[c->nb.a].field - m[cur].field + 1);
            A = c->nb.a | ((t >> 1) & 1);
            ia0 = t & 1;
        } else {
            A = c->nb.top;
            ia0 = y;
        }
        ia = ia0 * 2 | (x ^ 1);
        __asm__ ("" : "+r" (A));
        __asm__ ("" : "+r" (A));
        __asm__ ("" : "+r" (A));
        __asm__ ("" : "+r" (ia));
        __asm__ ("" : "+r" (ia));
        __asm__ ("" : "+r" (ia));
        __asm__ ("" : "+r" (ia));
        __asm__ ("" : "+r" (ia));
        __asm__ ("" : "+r" (ia));
        if (y == 0) {
            int cur = c->nb.top;
            ga_mb *m = c->nb.mbs;
            B = cur & -2;
            int f = m[cur].field;
            if (__builtin_expect(!!((~f & cur & 1) == 0), 1))
                { B = c->nb.b | (1 ^ (f & m[c->nb.b].field & ~cur)); __asm__ volatile ("" : : "r" (cur));__asm__ volatile ("" : : "r" (cur)); }
        } else
            { B = c->nb.top; }
        ib = n ^ 2;
        if (A >= 0) {
            ga_mb *ma = &c->nb.mbs[A];
            if (c->blks[ma->blk].flags & 8)
                { a = 0; }
            else if (c->infos[ma->blk].type == 25)
                { a = 1; }
            else if ((ma->cbp >> 4) == 2)
                { a = ma->ac[ia][k]; }
            else
                { a = 0; }
        } else
            { a = flag; }
        if (B >= 0) {
            ga_mb *mb = c->nb.mbs; mb += B;
            __asm__ volatile ("" : : "r" (mb));
            __asm__ volatile ("" : : "r" (mb));
            __asm__ volatile ("" : : "r" (mb));
            if (c->blks[mb->blk].flags & 8)
                { b = 0; }
            else if (c->infos[mb->blk].type == 25)
                { b = 1; }
            else if ((mb->cbp >> 4) == 2)
                { b = mb->ac[ib][k]; }
            else
                { b = 0; }
        } else
            { b = flag; }
    } else {
        int ia = n ^ 1;
        ib = n ^ 2;
        if (n & 1)
            { a = c->nb.cur->ac[ia][k]; }
        else if (c->nb.a >= 0)
            { a = c->nb.mbs[c->nb.a].ac[ia][k]; }
        else
            { a = flag; }
        if (n & 2)
            { b = c->nb.cur->ac[ib][k]; }
        else if (c->nb.b >= 0)
            { b = c->nb.mbs[c->nb.b].ac[ib][k]; }
        else
            { b = flag; }
    }
    int r = ga_decision(p, b * 2 + a + 101);
    c->nb.cur->ac[n][k] = r;
    return r;
}
