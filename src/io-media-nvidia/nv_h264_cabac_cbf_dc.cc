/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-gcse */
struct ga_mb {
    int x0;
    int type;
    int blk;
    int field;
    char pad16[40 - 16];
    int i16;
    int cbp;
    int dqp;
    unsigned char cbf;
    char pad53[80 - 53];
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

int ga_bypass(ga_parser *p) __asm__("FUN_081db320");
int ga_decision(ga_parser *p, int ctx) __asm__("FUN_081d99c0");
int ga_is_i16(int t) __asm__("FUN_0824da20");
int ga_is_inter(int t) __asm__("FUN_0824da40");

int ga_cbp_chroma_ctx(ga_parser *p, int bin) __asm__("FUN_081d9de0");
int ga_bypass_bin2(ga_parser *p) __asm__("FUN_081d9f40");
int ga_cbf_dc(ga_parser *p) __asm__("FUN_081d9f60");

int ga_cbf_dc(ga_parser *p)
{
    ga_ctx *c = &p->c;
    int left = c->nb.left;
    int up = c->nb.up;
    int fa, fb;
    if (left >= 0 && ga_is_i16(c->infos[c->nb.mbs[left].blk].type))
        fa = c->nb.mbs[left].cbf;
    else
        fa = -1;
    if (up >= 0 && ga_is_i16(c->infos[c->nb.mbs[up].blk].type))
        fb = c->nb.mbs[up].cbf;
    else
        fb = -1;
    int a, b;
    if ((left < 0 && ga_is_inter(c->info->type)) ||
        (left >= 0 && fa < 0 && c->infos[c->nb.mbs[left].blk].type != 25))
        a = 0;
    else if ((left < 0 && (*c->x72 & 0x100)) || c->infos[c->nb.mbs[left].blk].type == 25)
        a = 1;
    else
        a = fa;
    if ((up < 0 && ga_is_inter(c->info->type)) ||
        (up >= 0 && fb < 0 && c->infos[c->nb.mbs[up].blk].type != 25))
        b = 0;
    else if ((up < 0 && (*c->x72 & 0x100)) || c->infos[c->nb.mbs[up].blk].type == 25)
        b = 1;
    else
        b = fb;
    int r = ga_decision(p, a + b * 2 + 85);
    c->nb.cur->cbf = r;
    return r;
}
