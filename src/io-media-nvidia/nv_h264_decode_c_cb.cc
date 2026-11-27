/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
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

int gd_event(gd_dec *d, int ev, int val) __asm__("FUN_081e82a0");
int gd_get_frame(gd_dec *d, int idx, unsigned char **y) __asm__("FUN_081e8340");

int gd_event(gd_dec *d, int ev, int val)
{
    if (ev == 3)
        d->vt->release_ref(d, (unsigned char)val, val < 0 ? 2 : 0);
    if (ev == 4) {
        gd_st *s = &d->st;
        if (s->prev != -1)
            d->sink->Release(s->prev);
        s->prev = s->cur;
        s->cur = val;
    }
    return 0;
}

int gd_get_frame(gd_dec *d, int idx, unsigned char **y)
{
    *y = d->frames[idx].y;
    return 0;
}
