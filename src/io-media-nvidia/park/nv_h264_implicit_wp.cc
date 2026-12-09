/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-rerun-cse-after-loop */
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

static inline void gw_set(int *logwd, int *w, int *off, int w0, int w1)
{
    *logwd = 5;
    w[0] = w0;
    w[1] = w1;
    off[0] = 0;
    off[1] = 0;
}

void gw_implicit(gw_slice *s, const int *ref, int *logwd, int *w, int *off) __asm__("FUN_081e5800");

void gw_implicit(gw_slice *s, const int *ref, int *logwd, int *w, int *off)
{
    int cur, cpar;
    gw_ref r0, r1;
    if (s->mbaff_off == 0 && s->sub.cur->field) {
        cur = s->dec->Poc();
        cpar = s->sub.idx & 1;
        r0.pic = s->ref[0][ref[0] / 2].pic;
        r0.par = ref[0] & 1 ? (s->sub.idx ^ 1) & 1 : cpar;
        r1.pic = s->ref[1][ref[1] / 2].pic;
        { register int z__ __asm__("r1"); __asm__ volatile ("" : "=z" (z__)); }
        r1.par = (ref[1] & 1 ? s->sub.idx ^ 1 : s->sub.idx) & 1;
    } else {
        cur = s->dec->Poc();
        __asm__ volatile ("" : : "r" (cur));
        r0 = s->ref[0][ref[0]];
        cpar = s->bottom;
        __asm__ volatile ("" : : "r" (s));
        r1 = s->ref[1][ref[1]];
    }
    int p0, p1;
    if (s->mbaff_off == 0 && !s->sub.cur->field) {
        cur = s->dec->FramePoc(cur);
        p0 = s->dec->FramePoc(r0.pic);
        p1 = s->dec->FramePoc(r1.pic);
    } else {
        cur = s->dec->FieldPoc(cur, cpar != 0);
        p0 = s->dec->FieldPoc(r0.pic, r0.par != 0);
        p1 = s->dec->FieldPoc(r1.pic, r1.par != 0);
    }
    int w0, w1;
    if (p1 != p0 && !s->dec->IsLong(r0.pic, r0.par != 0) && !s->dec->IsLong(r1.pic, r1.par != 0)) {
        int td = gw_clip(-128, 127, p1 - p0);
        int tb = gw_clip(-128, 127, cur - p0);
        int h = td / 2;
        int tx = (16384 + (h < 0 ? -h : h)) / td;
        int dsf = gw_clip(-1024, 1023, (tb * tx + 32) >> 6);
        __asm__ volatile ("" : : "r" (tb));
        int x = dsf >> 2;
        { register int z__ __asm__("r1"); __asm__ volatile ("" : "=z" (z__)); }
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
