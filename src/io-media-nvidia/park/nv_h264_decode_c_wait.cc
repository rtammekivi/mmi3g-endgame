/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-regmove */
struct gd_sink {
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
    virtual int Release(int idx);
};

struct gd_frame {
    unsigned char *y;
    unsigned char *cr;
    unsigned char *cb;
};

struct gd_st {
    void *pic;
    int used0;
    int used1;
    int nref;
    int cur;
    int prev;
    int busy(int m)
    {
        return (used0 | used1) & m;
    }
};

struct gd_dec;

struct gd_vt {
    int (*f0)(gd_dec *d);
    void (*release_ref)(gd_dec *d, int idx, int structure);
};

struct gd_dec {
    gd_vt *vt;
    void *alloc;
    gd_sink *sink;
    char pad0c[0x1924 - 12];
    gd_frame frames[16];
    char pad19e4[0x1c3c - 0x19e4];
    gd_st st;
};

int gd_wait_free(gd_dec *d, int idx) __asm__("FUN_081e8240");
int gd_msleep(int ms) __asm__("FUN_0824ba40");

int gd_wait_free(gd_dec *d, int idx)
{
    int m = 1 << idx;
    while (d->st.busy(m))
        gd_msleep(1);
    return 0;
}
