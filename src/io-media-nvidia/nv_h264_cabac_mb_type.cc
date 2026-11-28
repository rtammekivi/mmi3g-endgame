/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-gcse */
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

struct ga_info {
    int x0;
    short type;
    short x6;
    unsigned char sub[4];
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
    ga_info *info;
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

#define ga_i_types ((const unsigned char *)0x083793f6)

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
int ga_mb_type(ga_parser *p) __asm__("FUN_081d7d60");

int ga_mb_type(ga_parser *p)
{
    int r = 0;
    ga_ctx *c = &p->c;
    switch (c->slice_type) {
    case 2:
        r = ga_mb_b(p);
        break;
    case 0:
        r = ga_mb_p(p);
        break;
    case 1:
        r = ga_mb_si(p);
        break;
    }
    c->info->type = r;
    c->nb.cur->type = ga_i_types[r];
    for (int i = 0; i <= 3; i++) {
        c->info->sub[i] = 0;
        c->nb.cur->ref0[i] = c->nb.cur->ref1[i] = 0;
    }
    if (ga_is_i16(r)) {
        int x = r > 12 ? 15 : 0;
        int y = ((r - 1) >> 2) % 3;
        c->nb.cur->cbp = y << 4 | x;
    }
    return r;
}
