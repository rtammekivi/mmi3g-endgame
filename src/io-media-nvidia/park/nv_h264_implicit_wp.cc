/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gw_ref {
    int pic;
    int par;
};

struct gw_dec {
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

struct gw_cur {
    int x0;
    short type;
    char field;
};

struct gw_sub {
    int s0;
    int idx;
    void *info;
    int sc;
    int s10;
    gw_cur *cur;
};

struct gw_slice {
    gw_dec *dec;
    int x4;
    gw_ref ref[2][33];
    char pad218[0x22c - 0x218];
    int mbaff_off;
    int bottom;
    char pad234[0x23c - 0x234];
    gw_sub sub;
};

static inline int gw_clip(int lo, int hi, int x)
{
    return x < lo ? lo : x > hi ? hi : x;
}

static inline int gw_abs(int x)
{
    return x < 0 ? -x : x;
}

static inline bool gw_is_field(gw_slice *s)
{
    return s->mbaff_off == 0 && s->sub.cur->field;
}

static inline bool gw_is_frame(gw_slice *s)
{
    return s->mbaff_off == 0 && !s->sub.cur->field;
}

void gw_implicit(gw_slice *s, const int *ref, int *logwd, int *w, int *off) __asm__("FUN_081e5800");
void gw_implicit(gw_slice *s, const int *ref, int *logwd, int *w, int *off)
{
    int cur, par;
    gw_ref r0, r1;
    if (gw_is_field(s)) {
        cur = s->dec->Poc();
        int bottom = s->sub.idx & 1;
        par = bottom % 2;
        r0.pic = s->ref[0][ref[0] / 2].pic;
        if ((ref[0] & 1) == 0)
            r0.par = bottom;
        else
            r0.par = (s->sub.idx ^ 1) & 1;
        r1.pic = s->ref[1][ref[1] / 2].pic;
        if ((ref[1] & 1) == 0)
            r1.par = s->sub.idx & 1;
        else
            r1.par = (s->sub.idx ^ 1) & 1;
    } else {
        cur = s->dec->Poc();
        par = s->bottom;
        r0 = s->ref[0][ref[0]];
        r1 = s->ref[1][ref[1]];
    }
    int pc;
    if (gw_is_frame(s)) {
        pc = s->dec->FramePoc(cur);
        par = s->dec->FramePoc(r0.pic);
        cur = s->dec->FramePoc(r1.pic);
    } else {
        pc = s->dec->FieldPoc(cur, par != 0);
        par = s->dec->FieldPoc(r0.pic, r0.par != 0);
        cur = s->dec->FieldPoc(r1.pic, r1.par != 0);
    }
    int p0 = par;
    int p1 = cur;
    int w0, w1;
    if (p1 != p0 && !s->dec->IsLong(r0.pic, r0.par != 0) && !s->dec->IsLong(r1.pic, r1.par != 0)) {
        int td = gw_clip(-128, 127, p1 - p0);
        int tb = gw_clip(-128, 127, pc - p0);
        int tx = (16384 + gw_abs(td / 2)) / td;
        int dsf = gw_clip(-1024, 1023, (tb * tx + 32) >> 6);
        int x = dsf >> 2;
        if (x >= -64 && x <= 128) {
            w0 = 64 - x;
            w1 = x;
        } else {
            w0 = 32;
            w1 = 32;
        }
    } else {
        w0 = 32;
        w1 = 32;
    }
    *logwd = 5;
    w[0] = w0;
    w[1] = w1;
    off[0] = 0;
    off[1] = 0;
}
