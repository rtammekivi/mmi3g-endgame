/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct fo_tracer {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void Log(int ctx, int code);
};

struct fo_trace_cfg {
    int pad;
    fo_tracer *tracer;
    int ctx;
};

struct fo_scope {
    fo_tracer *t;
    int code;
    int ctx;
    fo_scope(const fo_trace_cfg &c, int n) : t(c.tracer), code(n), ctx(c.ctx)
    {
        if (t && ctx != -1)
            t->Log(ctx, 25);
    }
    ~fo_scope()
    {
        if (t && ctx != -1)
            t->Log(ctx, code);
    }
};

struct fo_dev {
    char pad[32];
    char sub[0x117c - 32];
    fo_trace_cfg trace;
};

int fo_sub_a0b00(char *s) __asm__("FUN_081a0b00");

int fo_dev_a3e0(fo_dev *d) __asm__("FUN_0818a3e0");
int fo_dev_a3e0(fo_dev *d)
{
    fo_scope s(d->trace, 39);
    return fo_sub_a0b00(d->sub);
}
