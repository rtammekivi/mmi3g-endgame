/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gd_q {
    char pad0[0x1c];
    int a;
    int b;
    int c;
    int pad28;
    int d;
    int e;
    int n;
    int arr[242];
};

struct gd_spsdim {
    int hm1;
    int fmo;
    int x8;
    int xc;
};

struct gd_sps {
    char pad0[0x34];
    int x34;
    int x38;
    int wm1;
    gd_spsdim dim;
    char pad50[0x68 - 0x50];
};

struct gd_params {
    char pad0[0x34];
    char scal[0x13c - 0x34];
    gd_q q;
    gd_sps sps;
};

struct gd_info {
    int a;
    int b;
    int c;
    int d;
    int e;
    int n;
    int arr[255];
    int x34;
    int x38;
};

struct gd_dim {
    int w8;
    int h;
    int wh;
    int hc;
};

struct gd_ctx {
    char pad0[44];
    gd_params *pa;
    void *pb;
    void *pc;
    int w;
    int w16;
    gd_dim dim;
};

struct gd_sink {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual int SetInfo(gd_info *i);
};

struct gd_member {
    int Init(int w, int h, int a, int b) __asm__("FUN_081e0700");
};

struct gd_dec {
    void *vt;
    int x4;
    gd_sink *sink;
    gd_member m;
    char pad0d[0x380 - 13];
    char scal[0x18bc - 0x380];
    gd_ctx ctx;
};

void gd_set_params(gd_dec *d, const gd_params *src) __asm__("FUN_081e6240");
int gd_alloc_pics(gd_dec *d, int w, int h) __asm__("FUN_081e6ac0");
int gd_set_scaling(void *dst, const void *src) __asm__("FUN_08259420");

void gd_set_params(gd_dec *d, const gd_params *src)
{
    *d->ctx.pa = *src;
    gd_params *p = d->ctx.pa;
    gd_q *q = &p->q;
    gd_info info;
    info.a = q->a;
    info.b = q->b;
    info.c = q->c;
    info.d = q->d;
    info.e = q->e;
    info.n = q->n;
    for (int i = 0; i < p->q.n; i++)
        info.arr[i] = p->q.arr[i];
    gd_sink *k = d->sink;
    info.x34 = d->ctx.pa->sps.x34;
    info.x38 = d->ctx.pa->sps.x38;
    k->SetInfo(&info);
    int w = d->ctx.pa->sps.wm1 + 1;
    d->ctx.w = w;
    d->ctx.w16 = w << 4;
    d->ctx.dim.w8 = w << 3;
    int h = d->ctx.pa->sps.dim.hm1 + 1;
    d->ctx.dim.h = h;
    d->ctx.dim.wh = w * h;
    d->ctx.dim.hc = (2 - d->ctx.pa->sps.dim.fmo) * h;
    gd_alloc_pics(d, w, d->ctx.dim.hc);
    d->m.Init(d->ctx.w, d->ctx.dim.hc, d->ctx.pa->sps.dim.xc, d->ctx.pa->sps.dim.x8);
    gd_set_scaling(d->scal, d->ctx.pa->scal);
}
