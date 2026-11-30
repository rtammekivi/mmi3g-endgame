/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct fm_flags {
    unsigned short flags;
    char pad[8];
};

struct fm_mb {
    short addr;
    char pad2[2];
    short slice;
    char field;
    char pad7[0x138 - 7];
    int qp;
    char pad13c[0x1c4 - 0x13c];
};

struct fm_z {
    union {
        int v[4];
    };
    void clear()
    {
        v[0] = 0;
        v[1] = 0;
        v[2] = 0;
        v[3] = 0;
    }
};

struct fm_res {
    char pad0[0x530];
    fm_z z;
    char pad540[0xf4c - 0x540];
    short n;
    char padf4e[0xf64 - 0xf4e];
};

struct fm_sub {
    int x0;
    fm_flags *flags;
    fm_flags *cur_flags;
    fm_mb *mbs;
    fm_mb *cur;
    fm_res *res;
    fm_res *cur_res;
};

struct fm_sh {
    int field;
    int qp;
    int mb;
};

struct fm_cnt {
    int x0;
    int n;
};

struct fm_pps {
    int x0;
    int x4;
    int x8;
};

struct fm_ctx {
    char pad0[64];
    fm_sub sub;
    char pad5c[0x4efc - 0x5c];
    fm_cnt cnt;
    char pad4f04[0x6c7c - 0x4f04];
    fm_sh sh;
    char pad6c88[0x7118 - 0x6c88];
    fm_pps *pps;
    char pad711c[0x7d38 - 0x711c];
    fm_pps *slice;
};

struct fm_parser {
    char pad0[68];
    fm_ctx ctx;
};

void fm_qp_flags(fm_parser *p) __asm__("FUN_081d4720");
void fm_deblock_init(fm_parser *p) __asm__("FUN_081d0e40");
void fm_fmo_next(fm_parser *p, int mb, int field, int slice) __asm__("FUN_081d5a20");
void fm_mb_parse(fm_parser *p) __asm__("FUN_081d11e0");

void fm_mb_init(fm_parser *p) __asm__("FUN_081d1b80");
void fm_mb_init(fm_parser *p)
{
    fm_ctx *c = &p->ctx;
    fm_sub *s = &c->sub;
    int mb = c->sh.mb;
    s->cur_flags = &s->flags[mb];
    s->cur = &s->mbs[mb];
    s->cur_res = &s->res[mb];
    s->cur_res->z.clear();
    s->cur_res->n = 0;
    s->mbs[c->cnt.n++].addr = c->sh.mb;
    s->cur->field = c->sh.field;
    s->cur->slice = c->slice->x8 == 0 ? -1 : -2;
    fm_qp_flags(p);
    s->flags[c->sh.mb].flags |= 8;
    s->cur->qp = c->sh.qp;
    if (c->pps->x8 == 0) {
        fm_deblock_init(p);
        fm_fmo_next(p, c->sh.mb, c->sh.field, s->cur->slice);
    }
    fm_mb_parse(p);
}
