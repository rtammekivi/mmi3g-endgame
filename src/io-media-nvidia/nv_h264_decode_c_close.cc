/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdaPv=0x08045984 */
void operator delete[](void *p) throw();

struct gd_cobj {
    virtual void f0();
    virtual void Release();
};

struct gd_xobj {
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
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
    virtual void f24();
    virtual void f25();
    virtual void f26();
    virtual void f27();
    virtual void f28();
    virtual void Close();
};

struct gd_ops {
    void *f[11];
    void (*free)(void *);
};

struct gd_dbk {
    char pad[0x84];
    unsigned char *buf;
};

struct gd_s53c {
    int x0;
    int x4;
    gd_ops **ops;
};

struct gd_st {
    gd_cobj *a;
};

struct gd_member {
    void Close() __asm__("FUN_081e06c0");
};

struct gd_dec {
    void *vt;
    int x4;
    gd_xobj *x8;
    gd_member m;
    char pad0d[0x53c - 13];
    gd_s53c s53c;
    char pad548[0x18ec - 0x548];
    gd_dbk *pb;
    char pad18f0[0x1c3c - 0x18f0];
    gd_st st;
};

void gd_close(gd_dec *d) __asm__("FUN_081e6140");
void gd_reset_refs(gd_dec *d) __asm__("FUN_081e6bc0");

void gd_close(gd_dec *d)
{
    if (d->st.a) {
        d->st.a->Release();
        d->st.a = 0;
    }
    if (d->x8) {
        d->x8->Close();
        d->x8 = 0;
    }
    d->m.Close();
    gd_reset_refs(d);
    gd_s53c *p = &d->s53c;
    if (p->ops) {
        (*p->ops)->free(p->ops);
        p->ops = 0;
    }
    if (d->pb->buf) {
        delete[] d->pb->buf;
        d->pb->buf = 0;
    }
}
