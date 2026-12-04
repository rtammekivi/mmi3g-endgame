/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct hg_tracer {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual int Log(int ctx, int code);
};

struct hg_scope {
    hg_tracer *t;
    int code;
    int ctx;
    hg_scope(hg_tracer *tr, int c, int id) : t(tr), code(27), ctx(c)
    {
        if (t && ctx != -1)
            t->Log(ctx, id);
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
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual int stop(int a, int b);
};

struct hg_ctx {
    virtual void v0();
    virtual void v1();
    virtual hg_src *src();
};

struct hg_pre {
    virtual void p0();
};

struct hg_vbase : hg_pre, hg_ctx {
};

struct hg_impl2 {
    int x0;
    hg_tracer *tracer;
    int ctx;
    int busy;
};

struct hg_player : virtual hg_vbase {
    hg_impl2 i2;
    int op0(int a, int b, int c) __asm__("FUN_0825bac0");
    int op1(int a) __asm__("FUN_0825bd80");
};

int hg_cfg_mode(hg_cfg *c) __asm__("FUN_08205ce0");
int hg_disc_type(hg_cfg *c) __asm__("FUN_08205d20");
int hg_vbase_op0(hg_vbase *v, int a, int b, int c) __asm__("FUN_0828d820");
int hg_vbase_fail(hg_vbase *v, int a) __asm__("FUN_0828d880");

int hg_impl1_op0(hg_player *p, int a, int b, int c) __asm__("FUN_0828b380");
int hg_impl2_op0(hg_impl2 *p, int a, int b, int c) __asm__("FUN_0828e780");

int hg_player::op0(int a, int b, int c)
{
    hg_scope s(i2.tracer, i2.ctx, 0);
    if (__builtin_expect(hg_disc_type(src()->cfg()), 0))
        return 0x8000002b;
    int r = hg_vbase_op0(this, a, b, c);
    if (r)
        return r;
    switch (hg_cfg_mode(src()->cfg())) {
    case 1:
        r = hg_impl1_op0(this, a, b, c);
        break;
    case 2:
        r = hg_impl2_op0(&i2, a, b, c);
        break;
    default:
        r = 0x80000028;
    }
    if (r < 0)
        hg_vbase_fail(this, 0);
    i2.busy = 0;
    return r;
}

int hg_impl1_op1(hg_player *p, int a) __asm__("FUN_0828b5c0");
int hg_impl2_op1(hg_impl2 *p, int a) __asm__("FUN_0828ea40");

int hg_player::op1(int a)
{
    hg_scope s(i2.tracer, i2.ctx, 1);
    if (!hg_disc_type(src()->cfg()) && i2.busy)
        return 0;
    int r;
    switch (hg_cfg_mode(src()->cfg())) {
    case 1:
        r = hg_impl1_op1(this, a);
        i2.busy = 1;
        return r;
    case 2:
        r = hg_impl2_op1(&i2, a);
        i2.busy = 1;
        return r;
    default:
        return src()->stop(0, 0);
    }
    i2.busy = 1;
    return r;
}
