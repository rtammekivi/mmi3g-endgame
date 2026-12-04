/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct fy_bits;

unsigned int fy_u1(fy_bits *b) __asm__("FUN_081dada0");
unsigned int fy_u3(fy_bits *b) __asm__("FUN_081dae20");
unsigned int fy_ue(fy_bits *b) __asm__("FUN_081db060");
int fy_se(fy_bits *b) __asm__("FUN_081db0e0");
unsigned int fy_te(fy_bits *b, int range) __asm__("FUN_081db120");
int fy_part_pred(unsigned int t, int i) __asm__("FUN_0824d940");
int fy_part_pred2(unsigned int t, int i, int x) __asm__("FUN_0824d9c0");

struct fy_part {
    char n;
};

struct fy_mb {
    char pad0[20];
    const fy_part *part;
    char pad18[0x1c4 - 24];
};

struct fy_flags {
    unsigned short flags;
};

struct fy_res {
    char pad0[0x530];
    short ref_l0[4];
    short ref_l1[4];
    short mvd_l0[4][4][2];
    short mvd_l1[4][4][2];
    char pad5c0[0xc54 - 0x5c0];
    unsigned char prev4[16];
    unsigned char rem4[16];
    unsigned char prev8[4];
    unsigned char rem8[4];
    unsigned char chroma;
};

struct fy_sub {
    int x0;
    fy_flags *flags;
    fy_flags *cur_flags;
    fy_mb *mbs;
    fy_mb *cur;
    fy_res *res;
    fy_res *cur_res;
};

struct fy_sh {
    int field;
    int qp;
    int mb;
};

struct fy_sps {
    char pad0[32];
    int chroma;
};

struct fy_slice {
    char pad0[60];
    int num_ref_l0;
    int num_ref_l1;
};

struct fy_ctx {
    char pad0[64];
    fy_sub sub;
    char pad5c[0x6c7c - 0x5c];
    fy_sh sh;
    char pad6c88[0x7114 - 0x6c88];
    fy_sps *sps;
    char pad7118[0x7d38 - 0x7118];
    fy_slice *slice;
};

struct fy_parser {
    char pad0[68];
    fy_ctx ctx;
};

static inline fy_bits *fy_bs(fy_parser *p)
{
    return (fy_bits *)((char *)p + 0x7e0c);
}

void fy_mb_pred(fy_parser *p, unsigned int t) __asm__("FUN_081d1ca0");

void fy_mb_pred(fy_parser *p, unsigned int t)
{
    if (t == 0 || fy_part_pred(t, 0) == 5) {
        fy_ctx *c = &p->ctx;
        if (fy_part_pred2(t, 0, c->sub.cur_flags->flags & 16) == 3) {
            for (int i = 0; i < 16; i++) {
                c->sub.cur_res->prev4[i] = fy_u1(fy_bs(p));
                if (!c->sub.cur_res->prev4[i])
                    c->sub.cur_res->rem4[i] = fy_u3(fy_bs(p));
            }
        }
        if (fy_part_pred2(t, 0, c->sub.cur_flags->flags & 16) == 4) {
            for (int i = 0; i < 4; i++) {
                c->sub.cur_res->prev8[i] = fy_u1(fy_bs(p));
                if (!c->sub.cur_res->prev8[i])
                    c->sub.cur_res->rem8[i] = fy_u3(fy_bs(p));
            }
        }
        if (c->sps->chroma)
            c->sub.cur_res->chroma = fy_ue(fy_bs(p));
    } else if (fy_part_pred(t, 0) != 6) {
        fy_ctx *c = &p->ctx;
        int range;
        int i;
        range = c->sh.field ? c->slice->num_ref_l0 * 2 + 1 : c->slice->num_ref_l0;
        for (i = 0; i < c->sub.mbs[c->sh.mb].part->n; i++)
            if ((c->slice->num_ref_l0 > 0 || c->sh.field) && fy_part_pred(t, i) != 1)
                c->sub.cur_res->ref_l0[i] = fy_te(fy_bs(p), range);
        range = c->sh.field ? c->slice->num_ref_l1 * 2 + 1 : c->slice->num_ref_l1;
        for (i = 0; i < c->sub.mbs[c->sh.mb].part->n; i++)
            if ((c->slice->num_ref_l1 > 0 || c->sh.field) && fy_part_pred(t, i) != 0)
                c->sub.cur_res->ref_l1[i] = fy_te(fy_bs(p), range);
        for (i = 0; i < c->sub.mbs[c->sh.mb].part->n; i++)
            if (fy_part_pred(t, i) != 1)
                for (int k = 0; k < 2; k++)
                    c->sub.cur_res->mvd_l0[i][0][k] = fy_se(fy_bs(p));
        for (i = 0; i < c->sub.mbs[c->sh.mb].part->n; i++)
            if (fy_part_pred(t, i) != 0)
                for (int k = 0; k < 2; k++)
                    c->sub.cur_res->mvd_l1[i][0][k] = fy_se(fy_bs(p));
    }
}
