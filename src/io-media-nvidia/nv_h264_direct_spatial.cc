/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gt_ref {
    int pic;
    int par;
};

struct gt_dec {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual int Poc();
    virtual void v15();
    virtual void v16();
    virtual int FramePoc(int pic);
    virtual int FieldPoc(int pic, int bottom);
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual int IsShort(int pic);
    virtual void v24();
    virtual int IsLong(int pic, int bottom);
};

struct gt_cur {
    int x0;
    short type;
    char field;
};

struct gt_sub {
    int s0;
    int idx;
    void *info;
    int sc;
    int s10;
    gt_cur *cur;
};

struct gt_slice {
    gt_dec *dec;
    int x4;
    gt_ref ref[2][33];
    char pad218[0x22c - 0x218];
    int mbaff_off;
    int bottom;
    char pad234[0x23c - 0x234];
    gt_sub sub;
};

struct gt_mv {
    int x;
    int y;
};

void gt_colocated(gt_slice *s, int a, int b, gt_ref *col, int *blk, gt_mv *mv, int *ref, int *mode, gt_ref *k)
    __asm__("FUN_081e29e0");
int gt_min_positive(gt_slice *s, int a, int b) __asm__("FUN_081e32c0");
void gt_mv_abc(gt_slice *c, int x, int y, int part, int list, int *oma, int *oba, int *osa, gt_mv *mva, int *ora,
               int *omb, int *obb, int *osb, gt_mv *mvb, int *orb, int *omc, int *obc, int *osc, gt_mv *mvc,
               int *orc) __asm__("FUN_081e4f60");
void gt_pred_mv(gt_slice *c, int x, int y, int part, int list, int ref, int *mv) __asm__("FUN_081e37c0");

static inline int gt_abs(int v)
{
    return v < 0 ? -v : v;
}

void gt_spatial(gt_slice *s, int a, int b, int *mv, int *ref, int *pred) __asm__("FUN_081e2fe0");
void gt_spatial(gt_slice *s, int a, int b, int *mv, int *ref, int *pred)
{
    int na, xa, ya;
    gt_mv mva0;
    int ra0;
    int nb, xb, yb;
    gt_mv mvb0;
    int rb0;
    int nc, xc, yc;
    gt_mv mvc0;
    int rc0;
    gt_mv mva1;
    int ra1;
    gt_mv mvb1;
    int rb1;
    gt_mv mvc1;
    int rc1;
    int blk;
    gt_mv mvcol;
    int rcol;
    int mode;
    gt_ref k;
    gt_ref col;
    gt_mv_abc(s, 0, 0, 4, 0, &na, &xa, &ya, &mva0, &ra0, &nb, &xb, &yb, &mvb0, &rb0, &nc, &xc, &yc, &mvc0, &rc0);
    gt_mv_abc(s, 0, 0, 4, 1, &na, &xa, &ya, &mva1, &ra1, &nb, &xb, &yb, &mvb1, &rb1, &nc, &xc, &yc, &mvc1, &rc1);
    ref[0] = gt_min_positive(s, ra0, gt_min_positive(s, rb0, rc0));
    ref[1] = gt_min_positive(s, ra1, gt_min_positive(s, rb1, rc1));
    int dz = 0;
    if (ref[0] < 0 && ref[1] < 0) {
        ref[0] = 0;
        ref[1] = 0;
        dz = 1;
    }
    gt_colocated(s, a, b, &col, &blk, &mvcol, &rcol, &mode, &k);
    int cz;
    if (s->dec->IsShort(s->ref[1][0].pic) && rcol == 0 && gt_abs(mvcol.x) <= 1 && gt_abs(mvcol.y) <= 1)
        cz = 1;
    else
        cz = 0;
    if (dz == 1 || ref[0] < 0 || (ref[0] == 0) & (cz != 0)) {
        mv[1] = 0;
        mv[0] = 0;
    } else
        gt_pred_mv(s, 0, 0, 4, 0, ref[0], mv);
    if (dz == 1 || ref[1] < 0 || (ref[1] == 0) & (cz != 0)) {
        mv[3] = 0;
        mv[2] = 0;
    } else
        gt_pred_mv(s, 0, 0, 4, 1, ref[1], mv + 2);
    pred[0] = ref[0] >= 0;
    pred[1] = ref[1] >= 0;
}
