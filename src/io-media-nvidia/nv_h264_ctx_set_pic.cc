/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gc_mbi;
struct gc_blk;

struct gc_rel {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual int Release(int type, void *p);
};

struct gc_src {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void Prepare(void *a, void *b);
    virtual void Commit(void *a, void *b);
    virtual int Index();
};

struct gc_ctx {
    gc_src *src;
    gc_rel *rel;
    char a8[0x218 - 8];
    int w;
    int h;
    int x220;
    int mbaff;
    int x228;
    int field;
    int bottom;
    int x234;
    int x238;
    int x23c;
    int cur;
    void *x244;
    void *x248;
    gc_mbi *mbs;
    gc_mbi *mb;
    gc_blk *blks;
    gc_blk *blk;
    void *y[32];
    gc_mbi *c[32];
    void set_pic(int a, int b, int x, void *py, gc_mbi *pm, gc_blk *pb) __asm__("FUN_081e0780");
};

void gc_ctx::set_pic(int a, int b, int x, void *py, gc_mbi *pm, gc_blk *pb)
{
    x228 = a;
    field = b;
    bottom = x;
    x234 = mbaff && !field;
    int k = src->Index() << 1;
    int j;

    for (j = 0; j < 2; j++) {
        if (j == 0 && field && bottom)
            continue;
        if (j == 1 && field && !bottom)
            break;
        if (y[k + j]) {
            rel->Release(0, y[k + j]);
            y[k + j] = 0;
        }
        if (c[k + j]) {
            rel->Release(1, c[k + j]);
            c[k + j] = 0;
        }
    }
    if (blks) {
        rel->Release(2, blks);
        blks = 0;
    }
    j = (field && bottom) ? 1 : 0;
    y[k + j] = py;
    c[k + j] = pm;
    x244 = py;
    mbs = pm;
    blks = pb;
}
