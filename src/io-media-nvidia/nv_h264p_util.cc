/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __sdivsi3_i4=0x08045000 */
struct fy_bits {
    unsigned char *buf;
    unsigned int len;
    unsigned int pos;
};

struct fy_mb {
    unsigned short flags;
    char pad[8];
};

struct fy_mbinfo {
    short x0;
    short id;
    char pad[0x1c4 - 4];
};

struct fy_cur {
    int x0;
    fy_mb *mbs;
    int x8;
    fy_mbinfo *info;
    char pad0[20];
    int slice_id;
};

struct fy_ctx {
    char pad0[64];
    fy_cur cur;
    char pad1[0x6c84 - 64 - sizeof(fy_cur)];
    int max_mb;
};

struct fy_parser {
    char pad0[68];
    fy_ctx ctx;
};

struct fy_list;

static inline fy_bits *fy_bs(fy_parser *p)
{
    return (fy_bits *)((char *)p + 0x7e0c);
}

int fy_flush_pending(fy_parser *p) __asm__("FUN_081d4660");
void fy_ev_5(fy_parser *p) __asm__("FUN_081d41a0");
void fy_list_reset(fy_list *l) __asm__("FUN_081d53e0");

void fy_end_stream(fy_parser *p) __asm__("FUN_081d3300");
void fy_reset_list(fy_parser *p) __asm__("FUN_081d3340");
int fy_more_rbsp(fy_parser *p) __asm__("FUN_081d3360");
int fy_more_rbsp_trailing(fy_parser *p) __asm__("FUN_081d3400");
void fy_blk_pos(fy_parser *p, int blk, int *x, int *y) __asm__("FUN_081d3420");
int fy_mb_available(fy_parser *p, int mb) __asm__("FUN_081d3460");

void fy_end_stream(fy_parser *p)
{
    if (*(int *)((char *)p + 0x7d7c))
        fy_flush_pending(p);
    fy_ev_5(p);
}

void fy_reset_list(fy_parser *p)
{
    fy_list_reset((fy_list *)((char *)p + 0x6c6c));
}

int fy_more_rbsp(fy_parser *p)
{
    fy_bits *b = fy_bs(p);
    unsigned int pos = b->pos + 1;
    unsigned int byte = pos >> 3;

    if (byte >= b->len)
        return 0;
    int sh = pos & 7;
    int rem = 8 - sh;
    if (rem <= 7) {
        unsigned int v = b->buf[byte] << 24 | b->buf[byte + 1] << 16 | b->buf[byte + 2] << 8 | b->buf[byte + 3];
        if ((v << sh) >> (32 - rem))
            return 1;
        byte++;
    }
    while (byte < fy_bs(p)->len) {
        if (fy_bs(p)->buf[byte++])
            return 1;
    }
    return 0;
}

int fy_more_rbsp_trailing(fy_parser *p)
{
    fy_bits *b = fy_bs(p);
    return (b->pos >> 3) < b->len;
}

void fy_blk_pos(fy_parser *p, int blk, int *x, int *y)
{
    int w = 2;
    int s = 3;
    *x = (blk % w) << s;
    *y = (blk / w) << s;
}

int fy_mb_available(fy_parser *p, int mb)
{
    if (mb >= 0) {
        fy_ctx *c = &p->ctx;
        if (mb <= c->max_mb) {
            if (!(c->cur.mbs[mb].flags & 1))
                goto out;
            if (c->cur.info[mb].id == c->cur.slice_id)
                return 1;
        }
    }
out:
    return 0;
}

struct fy_mbd {
    char pad0[44];
    short addr_a;
    short addr_b;
};

struct fy_mbs {
    int x0;
    int x4;
    int x8;
    int field;
    char pad[112 - 16];
};

struct fy_ncur {
    int x0;
    int x4;
    int x8;
    int x12;
    fy_mbd *mbd;
};

struct fy_pos {
    int x0;
    int x4;
    int mb;
};

struct fy_nctx {
    char pad0[64];
    fy_ncur cur;
    char pad1[0x4ef8 - 64 - sizeof(fy_ncur)];
    fy_mbs *mbs;
    char pad2[0x6c70 - 0x4ef8 - 4];
    int mbaff;
    char pad3[8];
    fy_pos pos;
};

struct fy_nparser {
    char pad0[68];
    fy_nctx ctx;
};

extern const int fy_nbr_a_tab[] __asm__("d_083779f0");

void fy_mb_neighbours(fy_nparser *p, int *a, int *b) __asm__("FUN_081d34c0");

void fy_mb_neighbours(fy_nparser *p, int *a, int *b)
{
    fy_nctx *c = &p->ctx;

    if (!c->mbaff) {
        *a = c->cur.mbd->addr_a;
        *b = c->cur.mbd->addr_b;
        return;
    }
    *a = c->cur.mbd->addr_a;
    *b = c->cur.mbd->addr_b;
    int idx = c->mbs[c->pos.mb].field << 2 | (c->pos.mb & 1) << 1;
    if (*a >= 0)
        idx |= c->mbs[*a].field;
    *a += fy_nbr_a_tab[idx];
    int cur = c->pos.mb;
    if (!c->mbs[cur].field) {
        if (cur & 1) {
            if (c->cur.mbd->addr_b > 0)
                *b = cur - 1;
        } else {
            *b = *b + 1;
        }
    } else {
        if (cur & 1 || (*b >= 0 && !c->mbs[*b].field))
            *b = *b + 1;
    }
}
