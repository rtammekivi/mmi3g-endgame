/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gn_If {
    virtual void f0();
    virtual void f1();
    virtual gn_If *f2();
    virtual gn_If *f3();
    virtual void f4();
    virtual void f5();
    virtual void *f6();
    virtual void f7();
    virtual void *f8();
    virtual void f9();
    virtual void *f10();
    virtual int f11(int a);
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual int f16(int a, int b);
    virtual int f17();
};

struct gn_Self {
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
    virtual int f13();
    virtual void f14();
    virtual void f15();
    virtual int f16();
    virtual int f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual int f23();
    virtual void f24();
    virtual void f25();
    virtual int f26(int a, int b);
    virtual void f27();
    virtual int f28();
    virtual int f29(int a);
    virtual int f30(int a, int b, int c);
    virtual void f31();
    virtual int f32(int a, int b);
    virtual int f33(int a, int b);
    virtual int f34(int a, int b);
};

void gn_stop(char *p) __asm__("FUN_08214bc0");
void gn_cfg_setstate(void *c, int s) __asm__("FUN_08205e20");
void gn_cfg_setmask(void *c, int m) __asm__("FUN_08206740");
void gn_cfg_6160(void *c, int a) __asm__("FUN_08206160");
int gn_ctx_1240(void *c, int a) __asm__("FUN_08201240");
int gn_ctx_1960(void *c, int a, int *n) __asm__("FUN_08201960");
int gn_ctx_001c0(void *c, int n) __asm__("FUN_082001c0");
int gn_seek_a80(char *p, int n) __asm__("FUN_08211a80");
int gn_err(gn_Self *s, int e) __asm__("FUN_082117a0");

static inline gn_If *gn_f(char *p)
{
    return ((gn_If *)(p + 8))->f2();
}

int gn_ret_18e0(gn_Self *s, int a) __asm__("FUN_082118e0");
int gn_ret_18e0(gn_Self *s, int a)
{
    char *p = (char *)s;
    int n;
    int e;
    if (!gn_ctx_1240(gn_f(p)->f6(), a))
        return gn_err(s, 0x80000048);
    gn_stop(p);
    e = gn_ctx_1960(gn_f(p)->f6(), a, &n);
    if (e == (int)0x8000002f)
        return s->f30(1, 1, a);
    if (e)
        return gn_err(s, e);
    e = gn_ctx_001c0(gn_f(p)->f6(), n);
    if (e)
        return gn_err(s, e);
    gn_cfg_setstate(gn_f(p)->f10(), 4);
    gn_cfg_setmask(gn_f(p)->f10(), 0x10000);
    *(int *)(p + 88) = e;
    gn_cfg_6160(gn_f(p)->f10(), 0);
    return gn_seek_a80(p, 1);
}
