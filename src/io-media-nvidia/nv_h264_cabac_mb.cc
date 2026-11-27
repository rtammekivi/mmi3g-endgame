/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memset=0x08045954 */
extern "C" void *memset(void *, int, unsigned int);

struct ga_mb {
    int x0;
    int type;
    int x8;
    int skip;
    char pad16[40 - 16];
    int x40;
    int cbp;
    int x48;
    char pad52[55 - 52];
    unsigned char nz_c[8];
    unsigned char nz_y[16];
    char pad79[80 - 79];
    int ref0[4];
    int ref1[4];
};

struct ga_blk {
    unsigned short flags;
    char pad[8];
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
    int x72;
    int x76;
    short *info;
    char pad84[0x4b20 - 84];
    int slice_type;
    char pad4b24[0x4efc - 0x4b24];
    ga_nb nb;
    char pad[0x6c84 - 0x4efc - sizeof(ga_nb)];
    int cur_blk;
};

struct ga_parser {
    char pad0[68];
    ga_ctx c;
};


void ga_reset_ctx(ga_parser *p) __asm__("FUN_081d9960");
int ga_decision(ga_parser *p, int ctx) __asm__("FUN_081d99c0");
int ga_terminate(ga_parser *p) __asm__("FUN_081d9b00");
int ga_skip_ctx(ga_parser *p) __asm__("FUN_081d88a0");
int ga_field_ctx(ga_parser *p) __asm__("FUN_081d8920");
int ga_mb_i(ga_parser *p, int base) __asm__("FUN_081d7ea0");
int ga_mb_p(ga_parser *p) __asm__("FUN_081d8060");
int ga_mb_b(ga_parser *p) __asm__("FUN_081d7f80");
int ga_mb_si(ga_parser *p) __asm__("FUN_081d8100");
int ga_is_i16(int t) __asm__("FUN_0824da20");

void ga_skip_reset(ga_parser *p) __asm__("FUN_081d7bc0");
int ga_skip_flag(ga_parser *p) __asm__("FUN_081d7c00");
int ga_field_flag(ga_parser *p) __asm__("FUN_081d7c80");
int ga_end_of_slice(ga_parser *p) __asm__("FUN_081d7d40");

void ga_skip_reset(ga_parser *p)
{
    ga_reset_ctx(p);
    ga_ctx *c = &p->c;
    memset(c->nb.cur->nz_y, 1, 16);
    memset(c->nb.cur->nz_c, 1, 8);
}

int ga_skip_flag(ga_parser *p)
{
    int base = ga_skip_ctx(p);
    ga_ctx *c = &p->c;
    int r = ga_decision(p, c->slice_type == 0 ? base + 11 : base + 24);
    if (r) {
        c->info[2] = c->slice_type == 0 ? -1 : -2;
        c->blks[c->cur_blk].flags |= 8;
        c->nb.cur->type = 0;
    }
    return r;
}

int ga_field_flag(ga_parser *p)
{
    int r = ga_decision(p, ga_field_ctx(p) + 70);
    ga_ctx *c = &p->c;
    ga_nb *n = &c->nb;
    ga_mb *mbs = n->mbs;
    int t = n->top;
    mbs[t & ~1].skip = mbs[t | 1].skip = r;
    ga_mb *cur = c->nb.cur;
    n->left = n->a | (c->cur_blk & (cur->skip ^ mbs[n->a].skip ^ 1));
    int cs = cur->skip;
    int top = n->top;
    if (~cs & top & 1)
        n->up = top & ~1;
    else
        n->up = n->b | ((cs & mbs[n->b].skip & ~top) ^ 1);
    return r;
}

int ga_end_of_slice(ga_parser *p)
{
    return ga_terminate(p);
}
