/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gm_mv {
    int x;
    int y;
};

struct gd_part {
    signed char n;
    unsigned char w;
    unsigned char h;
    char x3[5];
    unsigned char sx[4];
    unsigned char sy[4];
    char x10[4];
    unsigned char px[4];
    unsigned char py[4];
};

struct gd_sub {
    unsigned char n;
    unsigned char w;
    unsigned char h;
    char x3[5];
    unsigned char sx[4];
    unsigned char sy[4];
};

struct gd_mbinfo {
    char x0[4];
    short type;
    signed char field;
    char x7;
    char subt[4];
    char xc[4];
    short x10;
    short x12;
    gd_part *part;
    gd_sub *subs[4];
    char x28[0x138 - 0x28];
    int qp;
    int cqp[2];
    char x144[0x1c4 - 0x144];
};

struct gd_mbpos {
    short flags;
    char x2[8];
};

struct gd_blk {
    gm_mv mv[2];
    gm_mv mvo[8];
    int ref[4];
    int pred;
    unsigned char x;
    unsigned char y;
    unsigned char w;
    unsigned char h;
};

struct gd_mbdata {
    char x0[0x5c0];
    gd_blk blk[16];
    char xc40[0xc54 - 0x5c0 - 16 * 104];
    char modes[16];
    char rem[16];
    char flag8;
    char xc75[3];
    char rem8[4];
    unsigned char mode16;
    char xc7d[3];
    unsigned char scl4[48];
    unsigned char scl8[64];
    char xcf0[0];
    int refmask;
    int addr;
    unsigned char *dst[3];
    int y[2][16];
    int u[2][16];
    int v[2][16];
    char idx[2][16];
    char fld[2][16];
    int ls;
    int cs;
    int cls;
    int xed0;
    int imodes[16];
    int modes8[4];
    int f24;
    int f28;
    char avail;
    char xf2d[3];
    int w;
    int f;
    int x;
    int yy;
    int top;
    int count;
    char xf48[0xf64 - 0xf48];
};

struct gd_pc {
    char x0[8];
    int type;
    char xc[0x14 - 0xc];
    int x14;
    char x18[0x3c - 0x18];
    int n0;
    int n1;
    char x44[0x54 - 0x44];
    char x54;
    char x55[3];
    short x58;
    char x5a[2];
    short x5c;
};

struct gd_pps {
    char x0[0xa0];
    int cb_off;
    char xa4[0x1d8 - 0xa4];
    int cr_off;
};

struct gd_seq {
    char x0[0x588];
    int direct8x8;
};

struct gd_refpic {
    int y;
    int u;
    int v;
};

struct gd_member {
};

struct hf_scl {
    void get_lists(unsigned char *l4, unsigned char *l8, int inter);
};

struct gd_dec {
    void *vt;
    int x4;
    void *sink;
    gd_member m;
    char pad0d[0x380 - 13];
    hf_scl scl;
    char pad381[0x18e8 - 0x381];
    gd_seq *seq;
    gd_pps *pps;
    gd_pc *pc;
    char pad18f4[0x190c - 0x18f4];
    int field;
    char pad1910[0x1920 - 0x1910];
    int mb;
    gd_refpic refs[17];
    char pad[0x19fc - 0x1924 - 17 * 12];
    int x19fc;
    int ls;
    int cs;
    char pad1a08[0x1c5c - 0x1a08];
    gd_mbpos *pos;
    gd_mbinfo *info;
    gd_mbinfo *ci;
    gd_mbdata *mbs;
    gd_mbdata *cm;
};

int gd_qp_clip(void *self, int qp, int off) __asm__("FUN_081e5ae0");
void gd_ref_get(gd_member *l, int list, int idx, int *a, int *b) __asm__("FUN_081e5b20");
int gc_ctx_mb_x6(gd_member *c, int i) __asm__("FUN_081e0940");
void gc_ctx_set_mb(gd_member *c, int i) __asm__("FUN_081e09a0");
int ga_is_inter(int t) __asm__("FUN_0824da40");
int ga_is_i16(int t) __asm__("FUN_0824da20");
int gd_mb_avail(gd_member *s) __asm__("FUN_081e5c40");
int gc_ctx_mode16_fix(gd_member *c, int mode) __asm__("FUN_081e2120");
int gc_ctx_mode_fix(gd_member *c, int mode) __asm__("FUN_081e1f00");
void gc_intra8_modes(gd_member *c, int *out, char *flag, char *rem) __asm__("FUN_081e1720");
void gi_intra4x4_modes(gd_member *c, int *modes, char *prev, char *rem) __asm__("FUN_081e0a00");
void gj_intra4x4_modes_mbaff(gd_member *c, int *modes, char *prev, char *rem) __asm__("FUN_081e0e80");
void gm_mb_motion(gd_member *c, int part, int sub, gm_mv *mv, gm_mv *mvo, int *ref, int *pred)
    __asm__("FUN_081e24e0");
void gr_sel_ref(gd_dec *d, gd_blk *mb) __asm__("FUN_081e7d60");
void gq_mb_pos(gd_dec *d, int mb, int field, unsigned char **dst, int *ls, int *cs, int *top, int *x, int *y,
               int *w, int *f) __asm__("FUN_081e79e0");
void gd_dbk_setup(gd_dec *d, int mb, gd_mbpos *pos, gd_mbinfo *info) __asm__("FUN_081e8360");

void gd_decode_mb(gd_dec *d) __asm__("FUN_081e6c40");
void gd_decode_mb(gd_dec *d)
{
    int qp, cb, cr, t, cls, i, j, k;
    int pred[2];
    int a, b;
    gd_blk *blk;

    char x7 = d->pc->x54;
    d->ci = &d->info[d->mb];
    d->cm = &d->mbs[d->mb];
    d->ci->x7 = x7;
    d->ci->x10 = d->pc->x58;
    d->ci->x12 = d->pc->x5c;
    if (d->ci->field == -1)
        { d->ci->field = gc_ctx_mb_x6(&d->m, d->mb); }
    if (d->field)
        { gd_dbk_setup(d, d->mb, d->pos, d->info); }
    qp = 0;
    if (d->ci->type != 25)
        { qp = d->ci->qp; }
    cb = gd_qp_clip(&d->m, qp, d->pps->cb_off);
    cr = gd_qp_clip(&d->m, qp, d->pps->cr_off);
    gc_ctx_set_mb(&d->m, d->mb);
    t = d->ci->type;
    if (t < 0)
        { d->cm->cls = 3; }
    else if (t == 0)
        { d->cm->cls = 2; }
    else if (t <= 24)
        { d->cm->cls = 1; }
    else if (t == 25)
        { d->cm->cls = 0; }
    else
        { d->cm->cls = 3; }
    d->cm->xed0 = d->pc->x14 | d->ci->field;
    d->ci->qp = qp;
    d->ci->cqp[1] = cr;
    d->ci->cqp[0] = cb;
    d->scl.get_lists(d->cm->scl4, d->cm->scl8, ga_is_inter(d->ci->type));
    gq_mb_pos(d, d->mb, d->ci->field, d->cm->dst, &d->cm->ls, &d->cm->cs, &d->cm->top, &d->cm->x,
              &d->cm->yy, &d->cm->w, &d->cm->f);
    if (d->ci->type == 0) {
        if (d->pos[d->mb].flags & 16)
            { gc_intra8_modes(&d->m, d->cm->modes8, &d->cm->flag8, d->cm->rem8); }
        else if (d->field)
            { gj_intra4x4_modes_mbaff(&d->m, d->cm->imodes, d->cm->modes, d->cm->rem); }
        else
            { gi_intra4x4_modes(&d->m, d->cm->imodes, d->cm->modes, d->cm->rem); }
    }
    if (ga_is_i16(d->ci->type))
        { d->cm->f24 = gc_ctx_mode_fix(&d->m, (d->ci->type - 1) % 4); }
    if ((d->pos[d->mb].flags & 0x100) && d->ci->type != 25)
        { d->cm->f28 = gc_ctx_mode16_fix(&d->m, d->cm->mode16); }
    d->cm->avail = gd_mb_avail(&d->m);
    t = d->ci->type;
    if (__builtin_expect(t == -1, 0)) {
        blk = &d->cm->blk[0];
        gm_mb_motion(&d->m, 0, 0, blk->mv, blk->mvo, blk->ref, pred);
        blk->pred = pred[1] * 2 | pred[0];
        { __typeof__(blk->x) *pbv0_ = &(blk->x); *pbv0_ = 0; }
        blk->y = 0;
        blk->w = 16;
        blk->h = 16;
        gr_sel_ref(d, blk);
        d->cm->count = 1;
    } else {
        if (t == -2 || t == 64) {
            k = 0;
            for (j = 0; j < 4; j++) {
                gd_mbinfo *mi = &d->info[d->mb];
                gd_seq *seq = d->seq;
                __asm__ ("" : "+r" (seq));
                int py = mi->part->py[j];
                int px = mi->part->px[j];
                gd_sub *sub = mi->subs[j];
                if (!seq->direct8x8) {
                    for (i = 0; i < 4; i++) {
                        blk = &d->cm->blk[k];
                        gm_mb_motion(&d->m, j, i, blk->mv, blk->mvo, blk->ref, pred);
                        blk->pred = pred[1] * 2 | pred[0];
                        blk->x = sub->sx[i] + px;
                        blk->y = sub->sy[i] + py;
                        blk->w = 4;
                        blk->h = 4;
                        gr_sel_ref(d, blk);
                        k++;
                    }
                } else {
                    blk = &d->cm->blk[k];
                    for (i = 0; i < 4; i++)
                        { gm_mb_motion(&d->m, j, i, blk->mv, blk->mvo, blk->ref, pred); }
                    blk->pred = pred[1] * 2 | pred[0];
                    blk->x = px;
                    blk->y = py;
                    blk->w = 8;
                    { __typeof__(blk->h) *pbv1_ = &(blk->h); *pbv1_ = 8; }
                    gr_sel_ref(d, blk);
                    k++;
                }
            }
        } else {
            if (!ga_is_inter(t))
                { goto refs; }
            k = 0;
            if (d->info[d->mb].part->n == 4) {
                for (j = 0; j < 4; j++) {
                    gd_mbinfo *mi = &d->info[d->mb];
                    gd_seq *seq = d->seq;
                    int px = mi->part->px[j];
                    int py = mi->part->py[j];
                    gd_sub *sub = d->ci->subs[j];
                    if (seq->direct8x8 && d->ci->subt[j] == 4) {
                        blk = &d->cm->blk[k];
                        for (i = 0; i < sub->n; i++)
                            { gm_mb_motion(&d->m, j, i, blk->mv, blk->mvo, blk->ref, pred); }
                        blk->x = px;
                        blk->y = py;
                        blk->w = 8;
                        blk->h = 8;
                        blk->pred = pred[1] * 2 | pred[0];
                        gr_sel_ref(d, blk);
                        k++;
                    } else {
                        for (i = 0; i < sub->n; i++) {
                            blk = &d->cm->blk[k];
                            gm_mb_motion(&d->m, j, i, blk->mv, blk->mvo, blk->ref, pred);
                            blk->pred = pred[1] * 2 | pred[0];
                            blk->x = sub->sx[i] + px;
                            blk->y = sub->sy[i] + py;
                            blk->w = sub->w;
                            blk->h = sub->h;
                            gr_sel_ref(d, blk);
                            k++;
                        }
                    }
                }
            } else {
                for (j = 0; j < d->info[d->mb].part->n; j++) {
                    blk = &d->cm->blk[k];
                    gm_mb_motion(&d->m, j, 0, blk->mv, blk->mvo, blk->ref, pred);
                    blk->pred = pred[1] * 2 | pred[0];
                    blk->x = d->info[d->mb].part->px[j];
                    blk->y = d->info[d->mb].part->py[j];
                    blk->w = d->info[d->mb].part->w;
                    blk->h = d->info[d->mb].part->h;
                    gr_sel_ref(d, blk);
                    k++;
                }
            }
        }
        d->cm->count = k;
    }
refs:
    if (!ga_is_inter(d->ci->type))
        { return; }
    d->cm->refmask = 0;
    if (d->ci->field) {
        for (i = 0; i <= d->pc->n0 * 2 + 1; i++) {
            gd_ref_get(&d->m, 0, i / 2, &a, &b);
            d->cm->refmask |= 1 << a;
            { __typeof__(d->cm->y[0][i]) *pbv2_ = &(d->cm->y[0][i]); *pbv2_ = d->refs[a].y; }
            d->cm->u[0][i] = d->refs[a].u;
            d->cm->v[0][i] = d->refs[a].v;
            d->cm->idx[0][i] = a;
            d->cm->fld[0][i] = 0;
            if (d->mb % 2 != i % 2) {
                d->cm->y[0][i] += d->ls;
                d->cm->u[0][i] += d->cs;
                d->cm->v[0][i] += d->cs;
                d->cm->fld[0][i] = 1;
            }
        }
    } else {
        for (i = 0; i <= d->pc->n0; i++) {
            gd_ref_get(&d->m, 0, i, &a, &b);
            d->cm->refmask |= 1 << a;
            { __typeof__(d->cm->y[0][i]) *pbv3_ = &(d->cm->y[0][i]); *pbv3_ = d->refs[a].y; }
            d->cm->u[0][i] = d->refs[a].u;
            d->cm->v[0][i] = d->refs[a].v;
            d->cm->idx[0][i] = a;
            d->cm->fld[0][i] = 0;
            if (__builtin_expect(d->pc->x14 && b, 1)) {
                d->cm->y[0][i] += d->ls >> 1;
                d->cm->u[0][i] += d->cs >> 1;
                d->cm->v[0][i] += d->cs >> 1;
                d->cm->fld[0][i] = 1;
            }
        }
    }
    if (__builtin_expect(d->pc->type != 1, 0))
        { return; }
    if (d->ci->field) {
        for (i = 0; i <= d->pc->n1 * 2 + 1; i++) {
            gd_ref_get(&d->m, 1, i / 2, &a, &b);
            d->cm->refmask |= 1 << a;
            d->cm->y[1][i] = d->refs[a].y;
            d->cm->u[1][i] = d->refs[a].u;
            d->cm->v[1][i] = d->refs[a].v;
            d->cm->idx[1][i] = a;
            d->cm->fld[1][i] = 0;
            if (d->mb % 2 != i % 2) {
                d->cm->y[1][i] += d->ls;
                d->cm->u[1][i] += d->cs;
                d->cm->v[1][i] += d->cs;
                d->cm->fld[1][i] = 1;
            }
        }
    } else {
        for (i = 0; i <= d->pc->n1; i++) {
            gd_ref_get(&d->m, 1, i, &a, &b);
            d->cm->refmask |= 1 << a;
            d->cm->y[1][i] = d->refs[a].y;
            d->cm->u[1][i] = d->refs[a].u;
            d->cm->v[1][i] = d->refs[a].v;
            *(volatile __typeof__(d->cm->idx[1][i]) *)&d->cm->idx[1][i] = a;
            d->cm->fld[1][i] = 0;
            if (d->pc->x14 && b) {
                d->cm->y[1][i] += d->ls >> 1;
                d->cm->u[1][i] += d->cs >> 1;
                d->cm->v[1][i] += d->cs >> 1;
                d->cm->fld[1][i] = 1;
            }
        }
    }
}
