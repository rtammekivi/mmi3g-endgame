/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct fm_flags {
    unsigned short flags;
    char pad[8];
};

struct fm_mb {
    short addr;
    char pad2[4];
    char field;
    char pad7[0x1c4 - 7];
};

struct fm_z {
    int v[4];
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
    int cabac;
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
};

struct fm_parser {
    char pad0[68];
    fm_ctx ctx;
};

void fm_mb_cabac(fm_parser *p) __asm__("FUN_081d1340");
void fm_mb_cavlc(fm_parser *p) __asm__("FUN_081d1700");

void fm_mb_start(fm_parser *p) __asm__("FUN_081d1280");
void fm_mb_start(fm_parser *p)
{
    fm_ctx *c = &p->ctx;
    fm_sub *s = &c->sub;
    int mb = c->sh.mb;
    s->cur_flags = &s->flags[mb];
    s->cur = &s->mbs[mb];
    s->cur_res = &s->res[mb];
    __builtin_memset(&s->cur_res->z, 0, sizeof(fm_z));
    s->cur_res->n = 0;
    s->mbs[c->cnt.n++].addr = c->sh.mb;
    s->cur->field = c->sh.field;
    if (c->pps->cabac)
        fm_mb_cabac(p);
    else
        fm_mb_cavlc(p);
}
