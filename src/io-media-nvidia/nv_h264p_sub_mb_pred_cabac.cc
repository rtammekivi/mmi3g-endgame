/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct fy_bits;
struct fy_parser;

unsigned int fy_ue(fy_bits *b) __asm__("FUN_081db060");
int fy_sub_pred(unsigned int t) __asm__("FUN_0824da00");
int fy_sub_type(fy_parser *p, int i) __asm__("FUN_081d8540");
int fy_ref_idx(fy_parser *p, int idx, int list) __asm__("FUN_081d86e0");
int fy_mvd(fy_parser *p, int idx, int sub, int list, int comp) __asm__("FUN_081d8780");

struct fy_part {
    unsigned char n;
};

struct fy_sub_info {
    int x0;
    const fy_part *part;
};

extern const fy_sub_info fy_sub_tab[] __asm__("d_082bf880");

struct fy_mb {
    char pad0[8];
    char sub_type[4];
    char padc[20 - 12];
    const fy_part *part;
    const fy_part *sub_part[4];
    char pad28[0x1c4 - 40];
};

struct fy_res {
    char pad0[0x530];
    short ref_l0[4];
    short ref_l1[4];
    short mvd_l0[4][4][2];
    short mvd_l1[4][4][2];
};

struct fy_sub {
    int x0;
    void *flags;
    void *cur_flags;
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

struct fy_pps {
    int x0;
    int x4;
    int cabac;
};

struct fy_slice {
    char pad0[8];
    int type;
    char padc[60 - 12];
    int num_ref_l0;
    int num_ref_l1;
};

struct fy_ctx {
    char pad0[64];
    fy_sub sub;
    char pad5c[0x6c7c - 0x5c];
    fy_sh sh;
    char pad6c88[0x7118 - 0x6c88];
    fy_pps *pps;
    char pad711c[0x7d38 - 0x711c];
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

#define c (&p->ctx)

void fy_sub_mb_pred_cabac(fy_parser *p, int mb_type) __asm__("FUN_081d27e0");

void fy_sub_mb_pred_cabac(fy_parser *p, int mb_type)
{
    int i, j, k;
    for (i = 0; i < 4; i++) {
        if (c->pps->cabac == 0) {
            unsigned int v = fy_ue(fy_bs(p));
            c->sub.cur->sub_type[i] = c->slice->type == 0 ? (unsigned char)v : (unsigned char)(v + 4);
        } else
            c->sub.cur->sub_type[i] = fy_sub_type(p, i);
    }
    i = 0;
    goto t0;
b0:
    if ((c->slice->num_ref_l0 > 0 || c->sh.field) && mb_type != 36 && c->sub.cur->sub_type[i] != 4
        && fy_sub_pred(c->sub.cur->sub_type[i]) != 1)
        c->sub.cur_res->ref_l0[i] = fy_ref_idx(p, i, 0);
    i++;
t0:
    if (i < 4)
        goto b0;
    i = 0;
    goto t1;
b1:
    if ((c->slice->num_ref_l1 > 0 || c->sh.field) && c->sub.cur->sub_type[i] != 4
        && fy_sub_pred(c->sub.cur->sub_type[i]) != 0)
        c->sub.cur_res->ref_l1[i] = fy_ref_idx(p, i, 1);
    i++;
t1:
    if (i < 4)
        goto b1;
    fy_mb *m = c->sub.cur;
    m->sub_part[0] = fy_sub_tab[m->sub_type[0]].part;
    m->sub_part[1] = fy_sub_tab[m->sub_type[1]].part;
    m->sub_part[2] = fy_sub_tab[m->sub_type[2]].part;
    m->sub_part[3] = fy_sub_tab[m->sub_type[3]].part;
    for (i = 0; i < 4; i++)
        if (c->sub.cur->sub_type[i] != 4 && fy_sub_pred(c->sub.cur->sub_type[i]) != 1)
            for (j = 0; j < c->sub.cur->sub_part[i]->n; j++)
                for (k = 0; k < 2; k++)
                    c->sub.cur_res->mvd_l0[i][j][k] = fy_mvd(p, i, j, 0, k);
    for (i = 0; i < 4; i++)
        if (c->sub.cur->sub_type[i] != 4 && fy_sub_pred(c->sub.cur->sub_type[i]) != 0)
            for (j = 0; j < c->sub.cur->sub_part[i]->n; j++)
                for (k = 0; k < 2; k++)
                    c->sub.cur_res->mvd_l1[i][j][k] = fy_mvd(p, i, j, 1, k);
}
