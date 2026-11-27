/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct ga_mb {
    int x0;
    int type;
    int blk;
    int field;
    char pad16[40 - 16];
    int i16;
    int cbp;
    int dqp;
    char pad52[80 - 52];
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
    int x72;
    ga_info *infos;
    ga_info *info;
    char pad84[0x4b20 - 84];
    int slice_type;
    char pad4b24[0x4b28 - 0x4b24];
    int prev_mb;
    int idx;
    int comp;
    int list;
    char pad4b38[0x4efc - 0x4b38];
    ga_nb nb;
    char pad[0x6c84 - 0x4efc - sizeof(ga_nb)];
    int cur_blk;
};

struct ga_parser {
    char pad0[68];
    ga_ctx c;
};

extern const unsigned char ga_sub_types[] __asm__("ga_sub_types");
__asm__(".set ga_sub_types, 0x08379450");

int ga_decision(ga_parser *p, int ctx) __asm__("FUN_081d99c0");
int ga_terminate(ga_parser *p) __asm__("FUN_081d9b00");
int ga_bypass(ga_parser *p) __asm__("FUN_081db320");
int ga_mb_type_ctx(ga_parser *p, int base) __asm__("FUN_081d8980");
int ga_cbp_luma_ctx(ga_parser *p, int blk, int *bits) __asm__("FUN_081d9b60");
int ga_cbp_chroma_ctx(ga_parser *p, int bin) __asm__("FUN_081d9de0");
int ga_dqp_ctx(ga_parser *p) __asm__("FUN_081d8ae0");
int ga_chroma_pred_ctx(ga_parser *p) __asm__("FUN_081d9400");
int ga_ref_ctx(ga_parser *p) __asm__("FUN_081d8b80");
int ga_mvd_ctx(ga_parser *p, int base) __asm__("FUN_081d8fa0");
int ga_t8x8_ctx(ga_parser *p) __asm__("FUN_081d94e0");
int ga_is_i16(int t) __asm__("FUN_0824da20");
int ga_is_inter(int t) __asm__("FUN_0824da40");

int ga_mb_i(ga_parser *p, int ctx) __asm__("FUN_081d7ea0");
int ga_mb_type_i(ga_parser *p) __asm__("FUN_081d7f80");
int ga_mb_type_p(ga_parser *p) __asm__("FUN_081d8060");
int ga_mb_type_b(ga_parser *p) __asm__("FUN_081d8100");
int ga_t8x8_flag(ga_parser *p) __asm__("FUN_081d8200");
int ga_cbp(ga_parser *p) __asm__("FUN_081d8240");
int ga_dqp(ga_parser *p) __asm__("FUN_081d8340");
int ga_pred_flag(ga_parser *p) __asm__("FUN_081d8400");
int ga_rem_mode(ga_parser *p) __asm__("FUN_081d8420");
int ga_pred_flag8(ga_parser *p) __asm__("FUN_081d8460");
int ga_rem_mode8(ga_parser *p) __asm__("FUN_081d8480");
int ga_chroma_pred(ga_parser *p) __asm__("FUN_081d84c0");
int ga_sub_type(ga_parser *p, int i) __asm__("FUN_081d8540");
int ga_sub_type_p(ga_parser *p) __asm__("FUN_081d85e0");
int ga_sub_type_b(ga_parser *p) __asm__("FUN_081d8640");
int ga_ref_idx(ga_parser *p, int idx, int list) __asm__("FUN_081d86e0");
int ga_mvd(ga_parser *p, int idx, int comp, int list, int y) __asm__("FUN_081d8780");
int ga_bypass_bin(ga_parser *p) __asm__("FUN_081d8880");
int ga_skip_ctx(ga_parser *p) __asm__("FUN_081d88a0");
int ga_field_ctx(ga_parser *p) __asm__("FUN_081d8920");

int ga_mb_i(ga_parser *p, int ctx)
{
    if (!ga_decision(p, ctx))
        return 0;
    if (ga_terminate(p))
        return 25;
    int r = ga_decision(p, ctx + 1) ? 13 : 1;
    if (!ga_decision(p, ctx + 2)) {
        r += ga_decision(p, ctx + 3) * 2;
        return ga_decision(p, ctx + 3) + r;
    }
    r += ga_decision(p, ctx + 2) * 4;
    r += ga_decision(p, ctx + 3) * 2;
    return ga_decision(p, ctx + 3) + r + 4;
}

int ga_mb_type_i(ga_parser *p)
{
    if (!ga_decision(p, ga_mb_type_ctx(p, 3) + 3))
        return 0;
    if (ga_terminate(p))
        return 25;
    int r = ga_decision(p, 6) ? 13 : 1;
    if (!ga_decision(p, 7)) {
        r += ga_decision(p, 9) * 2;
        return ga_decision(p, 10) + r;
    }
    r += ga_decision(p, 8) * 4;
    r += ga_decision(p, 9) * 2;
    return ga_decision(p, 10) + r + 4;
}

int ga_mb_type_p(ga_parser *p)
{
    if (ga_decision(p, 14))
        return ga_mb_i(p, 17);
    if (!ga_decision(p, 15))
        return ga_decision(p, 16) ? 35 : 32;
    return 34 - ga_decision(p, 17);
}

int ga_mb_type_b(ga_parser *p)
{
    if (!ga_decision(p, ga_mb_type_ctx(p, 27) + 27))
        return 64;
    if (!ga_decision(p, 30))
        return ga_decision(p, 32) + 65;
    int b = ga_decision(p, 31);
    b = b * 2 | ga_decision(p, 32);
    b = b * 2 | ga_decision(p, 32);
    b = b * 2 | ga_decision(p, 32);
    if (b <= 7)
        return b + 67;
    if (b <= 12)
        return (b * 2 | ga_decision(p, 32)) + 60;
    if (b == 14)
        return 75;
    if (b == 15)
        return 86;
    return ga_mb_i(p, 32);
}

int ga_t8x8_flag(ga_parser *p)
{
    return ga_decision(p, ga_t8x8_ctx(p) + 399);
}

int ga_cbp(ga_parser *p)
{
    int b[4];
    b[0] = ga_decision(p, ga_cbp_luma_ctx(p, 0, b) + 73);
    b[1] = ga_decision(p, ga_cbp_luma_ctx(p, 1, b) + 73);
    b[2] = ga_decision(p, ga_cbp_luma_ctx(p, 2, b) + 73);
    b[3] = ga_decision(p, ga_cbp_luma_ctx(p, 3, b) + 73);
    int cbp = b[0] | b[1] << 1 | b[2] << 2 | b[3] << 3;
    int c = ga_decision(p, ga_cbp_chroma_ctx(p, 0) + 77);
    if (c)
        c = ga_decision(p, ga_cbp_chroma_ctx(p, 1) + 77) + 1;
    int v = c << 4 | cbp;
    p->c.nb.cur->cbp = v;
    return v;
}

int ga_dqp(ga_parser *p)
{
    int ctx = ga_dqp_ctx(p) + 60;
    int n = 0;
    if (ga_decision(p, ctx)) {
        if (!ga_decision(p, 62)) {
            n = 1;
        } else {
            n = 2;
            while (ga_decision(p, 63))
                n++;
        }
    }
    int v = (n & 1) ? (n + 1) >> 1 : -(n >> 1);
    p->c.nb.cur->dqp = v;
    return v;
}

int ga_pred_flag(ga_parser *p)
{
    return ga_decision(p, 68);
}

int ga_rem_mode(ga_parser *p)
{
    int r = ga_decision(p, 69);
    r |= ga_decision(p, 69) << 1;
    r |= ga_decision(p, 69) << 2;
    return r;
}

int ga_pred_flag8(ga_parser *p)
{
    return ga_decision(p, 68);
}

int ga_rem_mode8(ga_parser *p)
{
    int r = ga_decision(p, 69);
    r |= ga_decision(p, 69) << 1;
    r |= ga_decision(p, 69) << 2;
    return r;
}

int ga_chroma_pred(ga_parser *p)
{
    int ctx = ga_chroma_pred_ctx(p) + 64;
    int r = 0;
    if (ga_decision(p, ctx)) {
        if (!ga_decision(p, 67))
            r = 1;
        else
            r = ga_decision(p, 67) + 2;
    }
    p->c.nb.cur->i16 = r;
    return r;
}

int ga_sub_type(ga_parser *p, int i)
{
    int r = 0;
    ga_ctx *c = &p->c;
    switch (c->slice_type) {
    case 0:
        r = ga_sub_type_p(p);
        break;
    case 1:
        r = ga_sub_type_b(p);
        break;
    }
    c->info->sub[i] = r;
    c->nb.cur->type |= ga_sub_types[r] << (i * 2 + 2);
    return r;
}

int ga_sub_type_p(ga_parser *p)
{
    if (ga_decision(p, 21))
        return 0;
    if (!ga_decision(p, 22))
        return 1;
    return 3 - ga_decision(p, 23);
}

int ga_sub_type_b(ga_parser *p)
{
    if (!ga_decision(p, 36))
        return 4;
    if (!ga_decision(p, 37))
        return ga_decision(p, 39) + 5;
    int b = ga_decision(p, 38);
    b = b * 2 | ga_decision(p, 39);
    b = b * 2 | ga_decision(p, 39);
    if (b <= 3)
        return b + 7;
    if (b > 5)
        return b + 9;
    return (b * 2 | ga_decision(p, 39)) + 3;
}

int ga_ref_idx(ga_parser *p, int idx, int list)
{
    ga_ctx *c = &p->c;
    c->idx = idx;
    c->list = list;
    int r = 0;
    if (ga_decision(p, ga_ref_ctx(p) + 54)) {
        if (!ga_decision(p, 58)) {
            r = 1;
        } else {
            r = 2;
            while (ga_decision(p, 59))
                r++;
        }
    }
    c->nb.cur->ref[c->list][c->idx] = r;
    return r;
}

int ga_mvd(ga_parser *p, int idx, int comp, int list, int y)
{
    ga_ctx *c = &p->c;
    c->idx = idx;
    c->comp = comp;
    c->list = list;
    int base = 40;
    if (y)
        base = 47;
    int ctx = ga_mvd_ctx(p, base) + base;
    int v = 0;
    if (ga_decision(p, ctx)) {
        v = 1;
        do {
            int k = base + v + 2;
            if (v > 3)
                k = base + 6;
            if (!ga_decision(p, k))
                break;
            v++;
        } while (v <= 8);
        if (v == 9) {
            int k = 3;
            while (ga_bypass(p)) {
                v += 1 << k;
                k++;
            }
            k--;
            while (k != -1) {
                v += ga_bypass(p) << k;
                k--;
            }
        }
        if (ga_bypass(p))
            v = -v;
    }
    return v;
}

int ga_bypass_bin(ga_parser *p)
{
    return ga_bypass(p);
}

int ga_skip_ctx(ga_parser *p)
{
    ga_ctx *c = &p->c;
    int a = (c->nb.left >= 0 && !(c->blks[c->nb.mbs[c->nb.left].blk].flags & 8)) ? 1 : 0;
    int b = (c->nb.up >= 0 && !(c->blks[c->nb.mbs[c->nb.up].blk].flags & 8)) ? 1 : 0;
    return a + b;
}

int ga_field_ctx(ga_parser *p)
{
    ga_ctx *c = &p->c;
    int a = (c->nb.a >= 0 && c->nb.mbs[c->nb.a].field) ? 1 : 0;
    int b = (c->nb.b >= 0 && c->nb.mbs[c->nb.b].field) ? 1 : 0;
    return a + b;
}

int ga_mb_type_ctx(ga_parser *p, int base)
{
    ga_ctx *c = &p->c;
    int a = (c->nb.left < 0 || (base == 3 && c->infos[c->nb.mbs[c->nb.left].blk].type == 0) ||
        (base == 27 && ((c->blks[c->nb.mbs[c->nb.left].blk].flags & 8) ||
                        c->infos[c->nb.mbs[c->nb.left].blk].type == 64))) ? 0 : 1;
    int b = (c->nb.up < 0 || (base == 3 && c->infos[c->nb.mbs[c->nb.up].blk].type == 0) ||
        (base == 27 && ((c->blks[c->nb.mbs[c->nb.up].blk].flags & 8) ||
                        c->infos[c->nb.mbs[c->nb.up].blk].type == 64))) ? 0 : 1;
    return a + b;
}

int ga_dqp_ctx(ga_parser *p)
{
    ga_ctx *c = &p->c;
    if (c->prev_mb < 0 || (c->blks[c->nb.mbs[c->prev_mb].blk].flags & 8) ||
        c->infos[c->nb.mbs[c->prev_mb].blk].type == 25 ||
        (!ga_is_i16(c->infos[c->nb.mbs[c->prev_mb].blk].type) && c->nb.mbs[c->prev_mb].cbp == 0) ||
        c->nb.mbs[c->prev_mb].dqp == 0)
        return 0;
    return 1;
}
