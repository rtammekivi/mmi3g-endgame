/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct fy_parser;

int fy_mb_type(fy_parser *p) __asm__("FUN_081d7d60");
void fy_qp_flags(fy_parser *p) __asm__("FUN_081d4720");
void fy_mb_parts(fy_parser *p) __asm__("FUN_081d11e0");
void fy_mb_pred_cabac(fy_parser *p, unsigned int t) __asm__("FUN_081d20a0");
void fy_sub_mb_pred_cabac(fy_parser *p, int t) __asm__("FUN_081d27e0");
int fy_part_pred(unsigned int t, int i) __asm__("FUN_0824d940");
int fy_t8x8_flag(fy_parser *p) __asm__("FUN_081d8200");
int fy_cbp(fy_parser *p) __asm__("FUN_081d8240");
int fy_dqp(fy_parser *p) __asm__("FUN_081d8340");
void fy_residual(fy_parser *p) __asm__("FUN_081d6740");
void fy_pcm_reset(fy_parser *p) __asm__("FUN_081d7bc0");
extern "C" void *memcpy(void *d, const void *s, unsigned int n);

struct fy_part {
    unsigned char n;
};

struct fy_mb {
    char pad0[4];
    short type;
    char pad6[2];
    char sub_type[4];
    char padc[20 - 12];
    const fy_part *part;
    const fy_part *sub_part[4];
    char pad28[0x138 - 40];
    int qp;
    char pad13c[0x1c4 - 0x13c];
};

struct fy_flags {
    unsigned short flags;
    char pad[8];
};

struct fy_res {
    char coef4[0x220];
    char cac[0xf4c - 0x220];
    short cbp;
    char padf4e[0xf64 - 0xf4e];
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
    char pad0[0x588];
    int direct_8x8;
};

struct fy_pps {
    char pad0[0xb0];
    int t8x8;
};

struct fy_bits {
    const unsigned char *data;
    int size;
    unsigned int pos;
};

struct fy_ctx {
    char pad0[64];
    fy_sub sub;
    char pad5c[0x4ef0 - 0x5c];
    int cbp;
    int cbp_c;
    char pad4ef8[0x6c7c - 0x4ef8];
    fy_sh sh;
    char pad6c88[0x7114 - 0x6c88];
    fy_sps *sps;
    fy_pps *pps;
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

void fy_mb_cabac(fy_parser *p) __asm__("FUN_081d1340");

void fy_mb_cabac(fy_parser *p)
{
    c->sub.cur->type = fy_mb_type(p);
    fy_qp_flags(p);
    fy_mb_parts(p);
    if (c->sub.cur->type == 25) {
        c->cbp = 0;
        c->cbp_c = 0;
        fy_bits *b = fy_bs(p);
        b->pos = (b->pos + 7) & ~7;
        unsigned int o = b->pos >> 3;
        memcpy(c->sub.cur_res->coef4, b->data + o, 0x100);
        memcpy(c->sub.cur_res->cac, b->data + o + 0x100, 0x80);
        b->pos += 0xc00;
        fy_pcm_reset(p);
    } else {
        int no_sub = 1;
        if (c->sub.cur->type != 0 && fy_part_pred(c->sub.cur->type, 0) != 5
            && c->sub.mbs[c->sh.mb].part->n == 4) {
            fy_sub_mb_pred_cabac(p, c->sub.cur->type);
            for (int i = 0; i < 4; i++) {
                if (c->sub.cur->sub_type[i] != 4) {
                    if (c->sub.cur->sub_part[i]->n > 1)
                        no_sub = 0;
                } else if (!c->sps->direct_8x8)
                    no_sub = 0;
            }
        } else {
            if (c->pps->t8x8 && c->sub.cur->type == 0 && fy_t8x8_flag(p))
                c->sub.cur_flags->flags |= 16;
            fy_mb_pred_cabac(p, c->sub.cur->type);
        }
        if (fy_part_pred(c->sub.cur->type, 0) != 5) {
            int cbp = fy_cbp(p);
            c->cbp_c = cbp / 16;
            c->cbp = cbp % 16;
            if (c->cbp && c->pps->t8x8 && ((c->sub.cur->type != 0) & (no_sub != 0))
                && (c->sub.cur->type != 64 || c->sps->direct_8x8) && fy_t8x8_flag(p))
                c->sub.cur_flags->flags |= 16;
        } else {
            c->cbp = c->sub.cur->type > 12 ? 15 : 0;
            c->cbp_c = ((c->sub.cur->type - 1) / 4) % 3;
        }
        if (c->cbp || c->cbp_c || fy_part_pred(c->sub.cur->type, 0) == 5) {
            c->sh.qp = (c->sh.qp + fy_dqp(p) + 52) % 52;
            fy_residual(p);
        }
        c->sub.cur->qp = c->sh.qp;
    }
    c->sub.cur_res->cbp = c->cbp_c;
}
