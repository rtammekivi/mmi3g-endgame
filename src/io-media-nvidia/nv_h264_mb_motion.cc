/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gm_ref {
    int pic;
    int par;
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
    int mv[2][4][4][2];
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
void gm_ctx_mc(gm_ctx *c, int part, int sub, int (*mv)[2], int *ref, int *pred) __asm__("FUN_081e29a0");
void gm_skip_mv(gm_ctx *c, int (*mv)[2], int *ref) __asm__("FUN_081e2880");
void gm_pred_mv(gm_ctx *c, int x, int y, int part, int list, int ref, int *mv) __asm__("FUN_081e37c0");
void gm_mv_field(gm_ctx *c, int *src, int idx, int list, int *dst) __asm__("FUN_081e5740");

void gm_mb_motion(gm_ctx *c, int part, int sub, int (*mv)[2], int (*mvo)[2], int *ref, int *pred) __asm__("FUN_081e24e0");
void gm_mb_motion(gm_ctx *c, int part, int sub, int (*mv)[2], int (*mvo)[2], int *ref, int *pred)
{
    int i;
    int t = c->b.mb->type;

    if (t == -1) {
        gm_skip_mv(c, mv, ref);
        pred[0] = 1;
        ref[1] = -1;
        pred[1] = 0;
    } else if (t == -2 || t == 64 || (t == 86 && c->b.mb->sub[part] == 4)) {
        gm_ctx_mc(c, part, sub, mv, ref, pred);
    } else {
        for (i = 0; i < 2; i++) {
            if (gm_part_pred(c->b.mb->type, part) == (i == 0 ? 0 : 1) || gm_part_pred(c->b.mb->type, part) == 2
                || (c->b.mbs[c->b.cur].part->n == 4
                    && (gm_sub_pred(c->b.mb->sub[part]) == (i == 0 ? 0 : 1) || gm_sub_pred(c->b.mb->sub[part]) == 2))) {
                ref[i] = c->b.blk->ref[i][part];
                pred[i] = 1;
            } else {
                ref[i] = -1;
                pred[i] = 0;
            }
            if (pred[i] == 1) {
                int p[2];
                gm_pred_mv(c, part, sub, -1, i, ref[i], p);
                mv[i][0] = p[0] + c->b.blk->mvd[i][part][sub][0];
                mv[i][1] = p[1] + c->b.blk->mvd[i][part][sub][1];
            }
        }
    }
    for (i = 0; i < 2; i++)
        if (pred[i] == 1)
            gm_mv_field(c, mv[i], ref[i], i, mvo[i]);
    for (i = 0; i < 2; i++) {
        c->b.mb->mv[i][part][sub][0] = mv[i][0];
        c->b.mb->mv[i][part][sub][1] = mv[i][1];
        c->b.mb->ref[i][part] = ref[i];
        c->b.mb->pred[i][part] = pred[i];
        if (pred[i]) {
            if (c->b.mb->field) {
                c->b.mb->r[i][part].pic = c->list[i][ref[i] / 2].pic;
                c->b.mb->r[i][part].par = c->b.cur % 2 != ref[i] % 2;
            } else
                c->b.mb->r[i][part] = c->list[i][ref[i]];
        }
    }
}
