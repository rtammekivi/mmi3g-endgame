/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gd_slh {
    int x0;
    char pad4[0x34 - 4];
    int x34;
    char pad38[0xc1c - 0x38];
};

struct gd_ctx {
    char pad0[44];
    void *pa;
    void *pb;
    gd_slh *pc;
};

struct gd_sink {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual int SetSlice(gd_slh *s);
};

struct gd_member {
    int Slice(int a, int b) __asm__("FUN_081e08e0");
};

struct gd_dec {
    void *vt;
    int x4;
    gd_sink *sink;
    gd_member m;
    char pad0d[0x18bc - 13];
    gd_ctx ctx;
};

int gd_set_slice(gd_dec *d, const gd_slh *src) __asm__("FUN_081e66a0");

int gd_set_slice(gd_dec *d, const gd_slh *src)
{
    *d->ctx.pc = *src;
    d->sink->SetSlice(d->ctx.pc);
    return d->m.Slice(d->ctx.pc->x0, d->ctx.pc->x34);
}
