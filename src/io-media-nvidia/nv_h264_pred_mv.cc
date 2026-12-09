/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct pm_mv {
    int v[2];
};

struct pm_part {
    char x0;
    unsigned char w;
    unsigned char h;
};

struct pm_mb {
    char pad0[20];
    pm_part *part;
    char pad18[0x1c4 - 0x18];
};

struct pm_ctx {
    char pad0[0x240];
    int idx;
    char pad244[0x24c - 0x244];
    pm_mb *mbs;
};

struct pm_nb {
    int n;
    int x;
    int y;
    pm_mv mv;
    int ref;
};

void pm_nbrs(pm_ctx *c, int part, int b, int d, int e, int *na, int *xa, int *ya, pm_mv *mva, int *ra, int *nb,
             int *xb, int *yb, pm_mv *mvb, int *rb, int *nc, int *xc, int *yc, pm_mv *mvc, int *rc)
    __asm__("FUN_081e4f60");
void pm_mvpred(pm_ctx *ctx, int na, int nax, int nay, int nb, int nbx, int nby, int nc, int ncx, int ncy, pm_mv *a,
               pm_mv *b, pm_mv *c, int ra, int rb, int rc, int ref, pm_mv *out) __asm__("FUN_081e3aa0");

void pm_pred_mv(pm_ctx *c, int part, int b, int d, int e, int ref, pm_mv *out) __asm__("FUN_081e37c0");
void pm_pred_mv(pm_ctx *c, int part, int b, int d, int e, int ref, pm_mv *out)
{
    int An, Ax, Ay;
    pm_mv Amv;
    int Aref;
    int Bn, Bx, By;
    pm_mv Bmv;
    int Bref;
    int Cn, Cx, Cy;
    pm_mv Cmv;
    int Cref;
    pm_nbrs(c, part, b, d, e, &An, &Ax, &Ay, &Amv, &Aref, &Bn, &Bx, &By, &Bmv, &Bref, &Cn, &Cx, &Cy,
            &Cmv, &Cref);
    if (c->mbs[c->idx].part->w == c->mbs[c->idx].part->h) {
        pm_mvpred(c, An, Ax, Ay, Bn, Bx, By, Cn, Cx, Cy, &Amv, &Bmv, &Cmv, Aref, Bref, Cref, ref, out);
    } else {
        if (c->mbs[c->idx].part->w == 16 && (c->mbs[c->idx].part->h == 8) & (part == 0) && Bref == ref) {
            out->v[0] = Bmv.v[0];
            out->v[1] = Bmv.v[1];
            return;
        }
        if (c->mbs[c->idx].part->w == 16 && (c->mbs[c->idx].part->h == 8) & (part == 1) && Aref == ref) {
            out->v[0] = Amv.v[0];
            out->v[1] = Amv.v[1];
            return;
        }
        if (c->mbs[c->idx].part->w == 8 && (c->mbs[c->idx].part->h == 16) & (part == 0) && Aref == ref) {
            out->v[0] = Amv.v[0];
            out->v[1] = Amv.v[1];
            return;
        }
        if (c->mbs[c->idx].part->w == 8 && (c->mbs[c->idx].part->h == 16) & (part == 1) && Cref == ref) {
            out->v[0] = Cmv.v[0];
            out->v[1] = Cmv.v[1];
            return;
        }
        pm_mvpred(c, An, Ax, Ay, Bn, Bx, By, Cn, Cx, Cy, &Amv, &Bmv, &Cmv, Aref, Bref, Cref, ref, out);
    }
}
