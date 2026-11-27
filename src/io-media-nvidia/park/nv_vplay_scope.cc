/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct hg_tracer {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void Log(int ctx, int code);
};

struct hg_scope {
    hg_tracer *t;
    int code;
    int ctx;
    hg_scope(hg_tracer *tr, int c, int n) : t(tr), code(n), ctx(c)
    {
        if (t && ctx != -1)
            t->Log(ctx, 4);
    }
    ~hg_scope()
    {
        if (t && ctx != -1)
            t->Log(ctx, code);
    }
};

struct hg_cfg;

struct hg_src {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual hg_cfg *cfg();
};

struct hg_ctx {
    virtual void v0();
    virtual void v1();
    virtual hg_src *src();
};

struct hg_pre {
    int x;
};

struct hg_vbase : hg_pre, hg_ctx {
};

struct hg_impl2 {
    int x0;
    hg_tracer *tracer;
    int ctx;
};

struct hg_player : virtual hg_vbase {
    hg_impl2 i2;
    int op27(int a) __asm__("FUN_0825c460");
};

int hg_cfg_mode(hg_cfg *c) __asm__("FUN_08205ce0");
int hg_impl1_op27(hg_player *p, int a) __asm__("FUN_0828b720");
int hg_impl2_op27(hg_impl2 *p, int a) __asm__("FUN_0828eb40");

int hg_player::op27(int a)
{
    hg_scope s(i2.tracer, i2.ctx, 27);
    switch (hg_cfg_mode(src()->cfg())) {
    case 1:
        return hg_impl1_op27(this, a);
    case 2:
        return hg_impl2_op27(&i2, a);
    }
    return 0x80000028;
}
