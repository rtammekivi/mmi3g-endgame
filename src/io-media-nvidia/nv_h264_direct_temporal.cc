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
    virtual void v23();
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
int gt_ref_index(gt_slice *s, int ref, int mode, gt_ref *k) __asm__("FUN_081e3660");

static inline int gt_clip(int lo, int hi, int x)
{
    return x < lo ? lo : x > hi ? hi : x;
}

static inline int gt_abs(int x)
{
    return x < 0 ? -x : x;
}

static inline int gt_scale(int d, int v)
{
    return (d * v + 128) >> 8;
}

static inline bool gt_is_field(gt_slice *s)
{
    return s->mbaff_off == 0 && s->sub.cur->field;
}

static inline bool gt_is_frame(gt_slice *s)
{
    return s->mbaff_off == 0 && !s->sub.cur->field;
}

static inline void gt_adjust(gt_mv *m, int mode)
{
    if (mode == 1)
        m->y /= 2;
    else if (mode == 2)
        m->y *= 2;
}

void gt_temporal(gt_slice *s, int a, int b, int *mv, int *ref, int *pred) __asm__("FUN_081e3320");
void gt_temporal(gt_slice *s, int a, int b, int *mv, int *ref, int *pred)
{
    int blk;
    gt_mv mvc;
    int rc;
    int mode;
    gt_ref k;
    gt_ref col;
    gt_colocated(s, a, b, &col, &blk, &mvc, &rc, &mode, &k);
    int r = rc >= 0 ? gt_ref_index(s, rc, mode, &k) : 0;
    gt_adjust(&mvc, mode);
    int cur, par;
    gt_ref r1, r0;
    if (gt_is_field(s)) {
        cur = s->dec->Poc();
        int bottom = s->sub.idx & 1;
        par = bottom % 2;
        r1.pic = s->ref[1][0].pic;
        r1.par = bottom;
        r0.pic = s->ref[0][r / 2].pic;
        if ((r & 1) == 0)
            r0.par = bottom;
        else
            r0.par = (s->sub.idx ^ 1) & 1;
    } else {
        cur = s->dec->Poc();
        par = s->bottom;
        r1 = s->ref[1][0];
        r0 = s->ref[0][r];
    }
    int p0;
    if (gt_is_frame(s)) {
        par = s->dec->FramePoc(cur);
        cur = s->dec->FramePoc(r1.pic);
        p0 = s->dec->FramePoc(r0.pic);
    } else {
        par = s->dec->FieldPoc(cur, par != 0);
        cur = s->dec->FieldPoc(r1.pic, r1.par != 0);
        p0 = s->dec->FieldPoc(r0.pic, r0.par != 0);
    }
    int pc = par;
    int p1 = cur;
    if (s->dec->IsLong(r0.pic, r0.par != 0) || p1 == p0) {
        mv[0] = mvc.x;
        mv[1] = mvc.y;
        mv[2] = 0;
        mv[3] = 0;
    } else {
        int td = gt_clip(-128, 127, p1 - p0);
        int tb = gt_clip(-128, 127, pc - p0);
        int tx = (16384 + gt_abs(td / 2)) / td;
        int dsf = gt_clip(-1024, 1023, (tb * tx + 32) >> 6);
        mv[0] = gt_scale(dsf, mvc.x);
        mv[1] = gt_scale(dsf, mvc.y);
        mv[2] = mv[0] - mvc.x;
        mv[3] = mv[1] - mvc.y;
    }
    ref[0] = r;
    ref[1] = 0;
    pred[0] = 1;
    pred[1] = 1;
}
