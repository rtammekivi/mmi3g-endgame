/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gm_ref {
    int pic;
    int par;
};

struct gm_mv {
    int x;
    int y;
};

struct gm_part {
    char n;
};

struct gm_mbi {
    char x0[4];
    short type;
    signed char field;
    char x7;
    char sub[4];
    char xc[8];
    gm_part *part;
    char x18[56 - 24];
    gm_mv mv[2][4][4];
    char x138[0x144 - 0x138];
    int ref[2][4];
    int pred[2][4];
    gm_ref r[2][4];
};

struct gm_blk {
    char x0[0x530];
    short ref[2][4];
    short mvd[2][4][4][2];
};

struct gm_pb {
    int x23c;
    int cur;
    void *flags;
    void *flag;
    gm_mbi *mbs;
    gm_mbi *mb;
    gm_blk *blks;
    gm_blk *blk;
};

struct gm_ctx {
    int x0;
    int x4;
    gm_ref list[2][33];
    char x218[0x23c - 0x218];
    gm_pb b;
};

int gm_part_pred(unsigned t, int i) __asm__("FUN_0824d940");
int gm_sub_pred(unsigned t) __asm__("FUN_0824da00");
void gm_ctx_mc(gm_ctx *c, int part, int sub, gm_mv *mv, int *ref, int *pred) __asm__("FUN_081e29a0");
void gm_skip_mv(gm_ctx *c, gm_mv *mv, int *ref) __asm__("FUN_081e2880");
void gm_pred_mv(gm_ctx *c, int x, int y, int part, int list, int ref, gm_mv *mv) __asm__("FUN_081e37c0");
void gm_mv_field(gm_ctx *c, gm_mv *src, int idx, int list, gm_mv *dst) __asm__("FUN_081e5740");

void gm_mb_motion(gm_ctx *c, int part, int sub, gm_mv *mv, gm_mv *mvo, int *ref, int *pred) __asm__("FUN_081e24e0");
void gm_mb_motion(gm_ctx *c, int part, int sub, gm_mv *mv, gm_mv *mvo, int *ref, int *pred)
{
    __asm__ ("" : "+r" (mv));
    gm_pb *b;
    gm_mbi *mb;
    int i;
    int t = c->b.mb->type;

    if (__builtin_expect(t == -1, 0)) {
        gm_skip_mv(c, mv, ref);
        { register int c__ __asm__("r0") = 1; pred[0] = c__; }
        ref[1] = -1;
        { register int c__ __asm__("r6") = 0; pred[1] = c__; }
    } else if (t == -2 || t == 64 || (t == 86 && c->b.mb->sub[part] == 4)) {
        gm_ctx_mc(c, part, sub, mv, ref, pred);
    } else {
        b = &c->b;
        { register int z__ __asm__("r1"); __asm__ volatile ("" : "=z" (z__)); }
        for (i = 0; i < 2; i++) {
            { register int z__ __asm__("r1"); __asm__ volatile ("" : "=z" (z__)); }
            if (__builtin_expect(!!(!(gm_part_pred(b->mb->type, part) == (i == 0 ? 0 : 1) || gm_part_pred(b->mb->type, part) == 2
                || (b->mbs[b->cur].part->n == 4
                    && (gm_sub_pred(b->mb->sub[part]) == (i == 0 ? 0 : 1) || gm_sub_pred(b->mb->sub[part]) == 2)))), 1)) {
                { register int c__ __asm__("r4") = -1; ref[i] = c__; }
                pred[i] = 0;
            } else {
                ref[i] = b->blk->ref[i][part];
                pred[i] = 1;
            }
            if (pred[i] == 1) {
                gm_mv p;
                gm_pred_mv(c, part, sub, -1, i, ref[i], &p);
                __asm__ volatile ("" : : "r" (part));
                { __typeof__(mv[i].x) *pbv0_ = &(mv[i].x); *pbv0_ = p.x + b->blk->mvd[i][part][sub][0]; }
                mv[i].y = p.y + b->blk->mvd[i][part][sub][1];
            }
        }
    }
    for (i = 0; i < 2; i++)
        if (pred[i] == 1)
            { gm_mv_field(c, &mv[i], ref[i], i, &mvo[i]); }
    b = &c->b;
    mb = b->mb;
    for (i = 0; i < 2; i++) {
        mb->mv[i][part][sub].x = mv[i].x;
        mb->mv[i][part][sub].y = mv[i].y;
        mb->ref[i][part] = ref[i];
        mb->pred[i][part] = pred[i];
        if (pred[i]) {
            if (mb->field) {
                mb->r[i][part].pic = c->list[i][ref[i] / 2].pic;
                mb->r[i][part].par = b->cur % 2 != ref[i] % 2;
            } else
                { mb->r[i][part] = c->list[i][ref[i]]; }
        }
    }
}
