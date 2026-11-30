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
};

struct hg_player : virtual hg_vbase {
    hg_impl2 i2;
    int op2(int a, int b) __asm__("FUN_0825c020");
    int op3(int a, int b) __asm__("FUN_0825c240");
    int op4(int a) __asm__("FUN_0825c460");
    int op5(int a) __asm__("FUN_0825c660");
    int op6(int a) __asm__("FUN_0825c860");
    int op7(int a) __asm__("FUN_0825ca60");
    int op8(int a) __asm__("FUN_0825cc60");
    int op9(int a, int b) __asm__("FUN_0825ce60");
    int op10(int a) __asm__("FUN_0825d080");
    int op11(int a) __asm__("FUN_0825d280");
    int op12(int a) __asm__("FUN_0825d480");
    int op13(int a) __asm__("FUN_0825d680");
    int op14(int a) __asm__("FUN_0825d880");
    int op15(int a) __asm__("FUN_0825da80");
    int op16(int a) __asm__("FUN_0825dc80");
    int op17(int a) __asm__("FUN_0825de80");
    int op18(int a, int b) __asm__("FUN_0825e080");
    int op19(int a) __asm__("FUN_0825e2a0");
    int op20(int a) __asm__("FUN_0825e4a0");
    int op21(int a) __asm__("FUN_0825e6a0");
    int op22(unsigned short a, int b) __asm__("FUN_0825e8a0");
    int op23(int a, int b) __asm__("FUN_0825eac0");
    int op24(int a, int b, int c) __asm__("FUN_0825ece0");
    int op25(int a, int b) __asm__("FUN_0825ef00");
    int op26(int a, int b) __asm__("FUN_0825f120");
};

int hg_cfg_mode(hg_cfg *c) __asm__("FUN_08205ce0");

int hg_impl1_op2(hg_player *p, int a, int b) __asm__("FUN_0828b640");
int hg_impl2_op2(hg_impl2 *p, int a, int b) __asm__("FUN_0828ea60");

int hg_player::op2(int a, int b)
{
    hg_scope s(i2.tracer, i2.ctx, 2);
    switch (__builtin_expect(hg_cfg_mode(src()->cfg()), 2)) {
    case 1:
        return hg_impl1_op2(this, a, b);
    case 2:
        return hg_impl2_op2(&i2, a, b);
    }
    return 0x80000028;
}

int hg_impl1_op3(hg_player *p, int a, int b) __asm__("FUN_0828b6c0");
int hg_impl2_op3(hg_impl2 *p, int a, int b) __asm__("FUN_0828eae0");

int hg_player::op3(int a, int b)
{
    hg_scope s(i2.tracer, i2.ctx, 3);
    switch (__builtin_expect(hg_cfg_mode(src()->cfg()), 2)) {
    case 1:
        return hg_impl1_op3(this, a, b);
    case 2:
        return hg_impl2_op3(&i2, a, b);
    }
    return 0x80000028;
}

int hg_impl1_op4(hg_player *p, int a) __asm__("FUN_0828b720");
int hg_impl2_op4(hg_impl2 *p, int a) __asm__("FUN_0828eb40");

int hg_player::op4(int a)
{
    hg_scope s(i2.tracer, i2.ctx, 4);
    switch (__builtin_expect(hg_cfg_mode(src()->cfg()), 2)) {
    case 1:
        return hg_impl1_op4(this, a);
    case 2:
        return hg_impl2_op4(&i2, a);
    }
    return 0x80000028;
}

int hg_impl1_op5(hg_player *p, int a) __asm__("FUN_0828b7c0");
int hg_impl2_op5(hg_impl2 *p, int a) __asm__("FUN_0828eba0");

int hg_player::op5(int a)
{
    hg_scope s(i2.tracer, i2.ctx, 5);
    switch (__builtin_expect(hg_cfg_mode(src()->cfg()), 2)) {
    case 1:
        return hg_impl1_op5(this, a);
    case 2:
        return hg_impl2_op5(&i2, a);
    }
    return 0x80000028;
}

int hg_impl1_op6(hg_player *p, int a) __asm__("FUN_0828b840");
int hg_impl2_op6(hg_impl2 *p, int a) __asm__("FUN_0828ec00");

int hg_player::op6(int a)
{
    hg_scope s(i2.tracer, i2.ctx, 6);
    switch (__builtin_expect(hg_cfg_mode(src()->cfg()), 2)) {
    case 1:
        return hg_impl1_op6(this, a);
    case 2:
        return hg_impl2_op6(&i2, a);
    }
    return 0x80000028;
}

int hg_impl1_op7(hg_player *p, int a) __asm__("FUN_0828b8c0");
int hg_impl2_op7(hg_impl2 *p, int a) __asm__("FUN_0828ec60");

int hg_player::op7(int a)
{
    hg_scope s(i2.tracer, i2.ctx, 7);
    switch (__builtin_expect(hg_cfg_mode(src()->cfg()), 2)) {
    case 1:
        return hg_impl1_op7(this, a);
    case 2:
        return hg_impl2_op7(&i2, a);
    }
    return 0x80000028;
}

int hg_impl1_op8(hg_player *p, int a) __asm__("FUN_0828b940");
int hg_impl2_op8(hg_impl2 *p, int a) __asm__("FUN_0828ecc0");

int hg_player::op8(int a)
{
    hg_scope s(i2.tracer, i2.ctx, 8);
    switch (__builtin_expect(hg_cfg_mode(src()->cfg()), 2)) {
    case 1:
        return hg_impl1_op8(this, a);
    case 2:
        return hg_impl2_op8(&i2, a);
    }
    return 0x80000028;
}

int hg_impl1_op9(hg_player *p, int a, int b) __asm__("FUN_0828b9c0");
int hg_impl2_op9(hg_impl2 *p, int a, int b) __asm__("FUN_0828ed20");

int hg_player::op9(int a, int b)
{
    hg_scope s(i2.tracer, i2.ctx, 9);
    switch (__builtin_expect(hg_cfg_mode(src()->cfg()), 2)) {
    case 1:
        return hg_impl1_op9(this, a, b);
    case 2:
        return hg_impl2_op9(&i2, a, b);
    }
    return 0x80000028;
}

int hg_impl1_op10(hg_player *p, int a) __asm__("FUN_0828baa0");
int hg_impl2_op10(hg_impl2 *p, int a) __asm__("FUN_0828ed80");

int hg_player::op10(int a)
{
    hg_scope s(i2.tracer, i2.ctx, 10);
    switch (__builtin_expect(hg_cfg_mode(src()->cfg()), 2)) {
    case 1:
        return hg_impl1_op10(this, a);
    case 2:
        return hg_impl2_op10(&i2, a);
    }
    return 0x80000028;
}

int hg_impl1_op11(hg_player *p, int a) __asm__("FUN_0828bb20");
int hg_impl2_op11(hg_impl2 *p, int a) __asm__("FUN_0828ede0");

int hg_player::op11(int a)
{
    hg_scope s(i2.tracer, i2.ctx, 11);
    switch (__builtin_expect(hg_cfg_mode(src()->cfg()), 2)) {
    case 1:
        return hg_impl1_op11(this, a);
    case 2:
        return hg_impl2_op11(&i2, a);
    }
    return 0x80000028;
}

int hg_impl1_op12(hg_player *p, int a) __asm__("FUN_0828bba0");
int hg_impl2_op12(hg_impl2 *p, int a) __asm__("FUN_0828ee40");

int hg_player::op12(int a)
{
    hg_scope s(i2.tracer, i2.ctx, 12);
    switch (__builtin_expect(hg_cfg_mode(src()->cfg()), 2)) {
    case 1:
        return hg_impl1_op12(this, a);
    case 2:
        return hg_impl2_op12(&i2, a);
    }
    return 0x80000028;
}

int hg_impl1_op13(hg_player *p, int a) __asm__("FUN_0828bc20");
int hg_impl2_op13(hg_impl2 *p, int a) __asm__("FUN_0828eea0");

int hg_player::op13(int a)
{
    hg_scope s(i2.tracer, i2.ctx, 13);
    switch (__builtin_expect(hg_cfg_mode(src()->cfg()), 2)) {
    case 1:
        return hg_impl1_op13(this, a);
    case 2:
        return hg_impl2_op13(&i2, a);
    }
    return 0x80000028;
}

int hg_impl1_op14(hg_player *p, int a) __asm__("FUN_0828bca0");
int hg_impl2_op14(hg_impl2 *p, int a) __asm__("FUN_0828ef00");

int hg_player::op14(int a)
{
    hg_scope s(i2.tracer, i2.ctx, 14);
    switch (__builtin_expect(hg_cfg_mode(src()->cfg()), 2)) {
    case 1:
        return hg_impl1_op14(this, a);
    case 2:
        return hg_impl2_op14(&i2, a);
    }
    return 0x80000028;
}

int hg_impl1_op15(hg_player *p, int a) __asm__("FUN_0828bd20");
int hg_impl2_op15(hg_impl2 *p, int a) __asm__("FUN_0828ef60");

int hg_player::op15(int a)
{
    hg_scope s(i2.tracer, i2.ctx, 15);
    switch (__builtin_expect(hg_cfg_mode(src()->cfg()), 2)) {
    case 1:
        return hg_impl1_op15(this, a);
    case 2:
        return hg_impl2_op15(&i2, a);
    }
    return 0x80000028;
}

int hg_impl1_op16(hg_player *p, int a) __asm__("FUN_0828bda0");
int hg_impl2_op16(hg_impl2 *p, int a) __asm__("FUN_0828efc0");

int hg_player::op16(int a)
{
    hg_scope s(i2.tracer, i2.ctx, 16);
    switch (__builtin_expect(hg_cfg_mode(src()->cfg()), 2)) {
    case 1:
        return hg_impl1_op16(this, a);
    case 2:
        return hg_impl2_op16(&i2, a);
    }
    return 0x80000028;
}

int hg_impl1_op17(hg_player *p, int a) __asm__("FUN_0828be20");
int hg_impl2_op17(hg_impl2 *p, int a) __asm__("FUN_0828f020");

int hg_player::op17(int a)
{
    hg_scope s(i2.tracer, i2.ctx, 17);
    switch (__builtin_expect(hg_cfg_mode(src()->cfg()), 2)) {
    case 1:
        return hg_impl1_op17(this, a);
    case 2:
        return hg_impl2_op17(&i2, a);
    }
    return 0x80000028;
}

int hg_impl1_op18(hg_player *p, int a, int b) __asm__("FUN_0828bea0");
int hg_impl2_op18(hg_impl2 *p, int a, int b) __asm__("FUN_0828f080");

int hg_player::op18(int a, int b)
{
    hg_scope s(i2.tracer, i2.ctx, 18);
    switch (__builtin_expect(hg_cfg_mode(src()->cfg()), 2)) {
    case 1:
        return hg_impl1_op18(this, a, b);
    case 2:
        return hg_impl2_op18(&i2, a, b);
    }
    return 0x80000028;
}

int hg_impl1_op19(hg_player *p, int a) __asm__("FUN_0828bf40");
int hg_impl2_op19(hg_impl2 *p, int a) __asm__("FUN_0828f0e0");

int hg_player::op19(int a)
{
    hg_scope s(i2.tracer, i2.ctx, 19);
    switch (__builtin_expect(hg_cfg_mode(src()->cfg()), 2)) {
    case 1:
        return hg_impl1_op19(this, a);
    case 2:
        return hg_impl2_op19(&i2, a);
    }
    return 0x80000028;
}

int hg_impl1_op20(hg_player *p, int a) __asm__("FUN_0828bfc0");
int hg_impl2_op20(hg_impl2 *p, int a) __asm__("FUN_0828f140");

int hg_player::op20(int a)
{
    hg_scope s(i2.tracer, i2.ctx, 20);
    switch (__builtin_expect(hg_cfg_mode(src()->cfg()), 2)) {
    case 1:
        return hg_impl1_op20(this, a);
    case 2:
        return hg_impl2_op20(&i2, a);
    }
    return 0x80000028;
}

int hg_impl1_op21(hg_player *p, int a) __asm__("FUN_0828c040");
int hg_impl2_op21(hg_impl2 *p, int a) __asm__("FUN_0828f1a0");

int hg_player::op21(int a)
{
    hg_scope s(i2.tracer, i2.ctx, 21);
    switch (__builtin_expect(hg_cfg_mode(src()->cfg()), 2)) {
    case 1:
        return hg_impl1_op21(this, a);
    case 2:
        return hg_impl2_op21(&i2, a);
    }
    return 0x80000028;
}

int hg_impl1_op22(hg_player *p, unsigned short a, int b) __asm__("FUN_0828c0a0");
int hg_impl2_op22(hg_impl2 *p, unsigned short a, int b) __asm__("FUN_0828f200");

int hg_player::op22(unsigned short a, int b)
{
    hg_scope s(i2.tracer, i2.ctx, 22);
    switch (__builtin_expect(hg_cfg_mode(src()->cfg()), 2)) {
    case 1:
        return hg_impl1_op22(this, a, b);
    case 2:
        return hg_impl2_op22(&i2, a, b);
    }
    return 0x80000028;
}

int hg_impl1_op23(hg_player *p, int a, int b) __asm__("FUN_0828c100");
int hg_impl2_op23(hg_impl2 *p, int a, int b) __asm__("FUN_0828f260");

int hg_player::op23(int a, int b)
{
    hg_scope s(i2.tracer, i2.ctx, 23);
    switch (__builtin_expect(hg_cfg_mode(src()->cfg()), 2)) {
    case 1:
        return hg_impl1_op23(this, a, b);
    case 2:
        return hg_impl2_op23(&i2, a, b);
    }
    return 0x80000028;
}

int hg_impl1_op24(hg_player *p, int a, int b, int c) __asm__("FUN_0828c1a0");
int hg_impl2_op24(hg_impl2 *p, int a, int b, int c) __asm__("FUN_0828f2c0");

int hg_player::op24(int a, int b, int c)
{
    hg_scope s(i2.tracer, i2.ctx, 24);
    switch (__builtin_expect(hg_cfg_mode(src()->cfg()), 2)) {
    case 1:
        return hg_impl1_op24(this, a, b, c);
    case 2:
        return hg_impl2_op24(&i2, a, b, c);
    }
    return 0x80000028;
}

int hg_impl1_op25(hg_player *p, int a, int b) __asm__("FUN_0828c240");
int hg_impl2_op25(hg_impl2 *p, int a, int b) __asm__("FUN_0828f320");

int hg_player::op25(int a, int b)
{
    hg_scope s(i2.tracer, i2.ctx, 25);
    switch (__builtin_expect(hg_cfg_mode(src()->cfg()), 2)) {
    case 1:
        return hg_impl1_op25(this, a, b);
    case 2:
        return hg_impl2_op25(&i2, a, b);
    }
    return 0x80000028;
}

int hg_impl1_op26(hg_player *p, int a, int b) __asm__("FUN_0828c2e0");
int hg_impl2_op26(hg_impl2 *p, int a, int b) __asm__("FUN_0828f380");

int hg_player::op26(int a, int b)
{
    hg_scope s(i2.tracer, i2.ctx, 26);
    switch (__builtin_expect(hg_cfg_mode(src()->cfg()), 2)) {
    case 1:
        return hg_impl1_op26(this, a, b);
    case 2:
        return hg_impl2_op26(&i2, a, b);
    }
    return 0x80000028;
}
