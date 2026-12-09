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
    virtual void *f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual int f15(int a, int b, int c, void *d);
    virtual void f16();
    virtual int f17(int a);
};

void *gn_cfg_sub(void *p) __asm__("FUN_08205ae0");
int gn_cfg_state(void *p) __asm__("FUN_08205e00");
int gn_sub_cur(void *s) __asm__("FUN_08260a40");
void gn_sub_set(void *s, int n) __asm__("FUN_08260a20");
unsigned gn_ctx_count(void *p) __asm__("FUN_082033a0");
void *gn_pg(char *p) __asm__("FUN_082145e0");
int gn_pg_valid(void *s, int n) __asm__("FUN_0826a8e0");
int gn_err(char *p, int e) __asm__("FUN_082117a0");
int gn_apply(char *p) __asm__("FUN_08213c80");
int gn_spu_cur(void *s) __asm__("FUN_08260ac0");
int gn_spu_on(void *s) __asm__("FUN_08260b00");
void gn_spu_set(void *s, int a, int b) __asm__("FUN_08260a60");
void gn_spu_seton(void *s, int b) __asm__("FUN_08260ae0");
unsigned gn_spu_count(void *p) __asm__("FUN_08203440");
void *gn_spu_attr(void *p, int a) __asm__("FUN_08203100");
int gn_pg_valid_spu(void *s, int n) __asm__("FUN_0826a900");
void *gn_ctx_dec(void *p) __asm__("FUN_08202dc0");
void gn_dec_reset(void *d) __asm__("FUN_0826ccc0");
int gn_apply_spu(char *p) __asm__("FUN_08213f40");

#define gn_f(p) (((gn_If *)((p) + 8))->f2())

int gn_set_spu(char *p, unsigned a, int b) __asm__("FUN_0820e280");
int gn_set_spu(char *p, unsigned a, int b)
{
    int cur = gn_spu_cur(gn_cfg_sub(gn_f(p)->f10()));
    int on = gn_spu_on(gn_cfg_sub(gn_f(p)->f10()));
    if (a == cur && b == on)
        { return 0; }
    if (gn_cfg_state(gn_f(p)->f10()) != 5) {
        gn_spu_set(gn_cfg_sub(gn_f(p)->f10()), a, b);
        return 0;
    }
    unsigned n = gn_spu_count(gn_f(p)->f6());
    __asm__ ("" : "+m" (n));
    if (a != cur) {
        if (a != 63 && (a >= n || !gn_pg_valid_spu(gn_pg(p), a)))
            { return gn_err(p, 0x80000037); }
        gn_dec_reset(gn_ctx_dec(gn_f(p)->f6()));
        __asm__ volatile ("" : : "r" (p));
        gn_spu_set(gn_cfg_sub(gn_f(p)->f10()), a, b);
        __asm__ volatile ("" : : "r" (a));
        return gn_apply_spu(p);
    }
    int e = gn_f(p)->f3()->f17(b);
    __asm__ ("" : "+m" (e));
    if (!e) {
        void *h = gn_spu_attr(gn_f(p)->f6(), a);
        gn_f(p)->f2()->f15(a, n, b, h);
        gn_spu_seton(gn_cfg_sub(gn_f(p)->f10()), b);
        return 0;
    }
    return gn_err(p, e);
}
