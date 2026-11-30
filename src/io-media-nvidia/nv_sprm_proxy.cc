/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
union sp_args {
    int i[3];
};

struct sp_msg {
    unsigned id;
    sp_args u;
};

struct sp_request {
    unsigned id;
    sp_request();
    sp_request(unsigned i);
};

sp_request::sp_request()
{
}

sp_request::sp_request(unsigned i) : id(i)
{
}

extern "C" void FUN_08261860(void) __attribute__((alias("_ZN10sp_requestC1Ev")));

struct sp_proxy {
    virtual void d0();
    virtual void d1();
    virtual int f0() __asm__("FUN_082618c0");
    virtual int f1() __asm__("FUN_082618e0");
    virtual int f2() __asm__("FUN_08261900");
    virtual int f3() __asm__("FUN_08261920");
    virtual int f4() __asm__("FUN_08261940");
    virtual int f5() __asm__("FUN_08261960");
    virtual int f6() __asm__("FUN_08261980");
    virtual int f7() __asm__("FUN_082619a0");
    virtual int f8() __asm__("FUN_082619c0");
    virtual int f9() __asm__("FUN_082619e0");
    virtual int f10() __asm__("FUN_08261a00");
    virtual int f11() __asm__("FUN_08261a20");
    virtual int f12() __asm__("FUN_08261a40");
    virtual int f13() __asm__("FUN_08261a60");
    virtual int f14() __asm__("FUN_08261a80");
    virtual int f15(int a) __asm__("FUN_08261aa0");
    virtual int f16(int a) __asm__("FUN_08261ac0");
    virtual int f17(int a) __asm__("FUN_08261ae0");
    virtual int f18(int a) __asm__("FUN_08261b00");
    virtual int f19(int a) __asm__("FUN_08261b20");
    virtual int f20(int a) __asm__("FUN_08261b40");
    virtual int f21(int a, int b) __asm__("FUN_08261b60");
    virtual int f22(int a, int b) __asm__("FUN_08261b80");
    virtual int f23() __asm__("FUN_08261ba0");
    virtual int f24(int a) __asm__("FUN_08261bc0");
    virtual int f25(int a, int b, int c) __asm__("FUN_08261be0");
    virtual int f26(int a) __asm__("FUN_08261c20");
    virtual int f27(int a, int b) __asm__("FUN_08261c40");
    virtual int f28(int a, int b) __asm__("FUN_08261c60");
    virtual int f29(int a, int b) __asm__("FUN_08261c80");
    virtual int call(sp_msg *m);
};

int sp_proxy::f0()
{
    sp_msg m;
    m.id = 0;
    return call(&m);
}

int sp_proxy::f1()
{
    sp_msg m;
    m.id = 1;
    return call(&m);
}

int sp_proxy::f2()
{
    sp_msg m;
    m.id = 2;
    return call(&m);
}

int sp_proxy::f3()
{
    sp_msg m;
    m.id = 3;
    return call(&m);
}

int sp_proxy::f4()
{
    sp_msg m;
    m.id = 4;
    return call(&m);
}

int sp_proxy::f5()
{
    sp_msg m;
    m.id = 5;
    return call(&m);
}

int sp_proxy::f6()
{
    sp_msg m;
    m.id = 6;
    return call(&m);
}

int sp_proxy::f7()
{
    sp_msg m;
    m.id = 7;
    return call(&m);
}

int sp_proxy::f8()
{
    sp_msg m;
    m.id = 8;
    return call(&m);
}

int sp_proxy::f9()
{
    sp_msg m;
    m.id = 9;
    return call(&m);
}

int sp_proxy::f10()
{
    sp_msg m;
    m.id = 10;
    return call(&m);
}

int sp_proxy::f11()
{
    sp_msg m;
    m.id = 11;
    return call(&m);
}

int sp_proxy::f12()
{
    sp_msg m;
    m.id = 12;
    return call(&m);
}

int sp_proxy::f13()
{
    sp_msg m;
    m.id = 13;
    return call(&m);
}

int sp_proxy::f14()
{
    sp_msg m;
    m.id = 14;
    return call(&m);
}

int sp_proxy::f15(int a)
{
    sp_msg m;
    m.u.i[0] = a;
    m.id = 15;
    return call(&m);
}

int sp_proxy::f16(int a)
{
    sp_msg m;
    m.u.i[0] = a;
    m.id = 16;
    return call(&m);
}

int sp_proxy::f17(int a)
{
    sp_msg m;
    m.u.i[0] = a;
    m.id = 17;
    return call(&m);
}

int sp_proxy::f18(int a)
{
    sp_msg m;
    m.u.i[0] = a;
    m.id = 18;
    return call(&m);
}

int sp_proxy::f19(int a)
{
    sp_msg m;
    m.u.i[0] = a;
    m.id = 19;
    return call(&m);
}

int sp_proxy::f20(int a)
{
    sp_msg m;
    m.u.i[0] = a;
    m.id = 20;
    return call(&m);
}

int sp_proxy::f21(int a, int b)
{
    sp_msg m;
    m.u.i[0] = a;
    m.u.i[1] = b;
    m.id = 21;
    return call(&m);
}

int sp_proxy::f22(int a, int b)
{
    sp_msg m;
    m.u.i[0] = a;
    m.u.i[1] = b;
    m.id = 22;
    return call(&m);
}

int sp_proxy::f23()
{
    sp_msg m;
    m.id = 23;
    return call(&m);
}

int sp_proxy::f24(int a)
{
    sp_msg m;
    m.u.i[0] = a;
    m.id = 24;
    return call(&m);
}

int sp_proxy::f25(int a, int b, int c)
{
    sp_msg m;
    m.u.i[0] = a;
    m.u.i[1] = b;
    m.u.i[2] = c;
    m.id = 25;
    return call(&m);
}

int sp_proxy::f26(int a)
{
    sp_msg m;
    m.u.i[0] = a;
    m.id = 26;
    return call(&m);
}

int sp_proxy::f27(int a, int b)
{
    sp_msg m;
    m.u.i[0] = a;
    m.u.i[1] = b;
    m.id = 27;
    return call(&m);
}

int sp_proxy::f28(int a, int b)
{
    sp_msg m;
    m.u.i[0] = a;
    m.u.i[1] = b;
    m.id = 28;
    return call(&m);
}

int sp_proxy::f29(int a, int b)
{
    sp_msg m;
    m.u.i[0] = a;
    m.u.i[1] = b;
    m.id = 29;
    return call(&m);
}

struct sp_stub {
    virtual void d0();
    virtual void d1();
    virtual int f0() = 0;
    virtual int f1() = 0;
    virtual int f2() = 0;
    virtual int f3() = 0;
    virtual int f4() = 0;
    virtual int f5() = 0;
    virtual int f6() = 0;
    virtual int f7() = 0;
    virtual int f8() = 0;
    virtual int f9() = 0;
    virtual int f10() = 0;
    virtual int f11() = 0;
    virtual int f12() = 0;
    virtual int f13() = 0;
    virtual int f14() = 0;
    virtual int f15(int) = 0;
    virtual int f16(int) = 0;
    virtual int f17(int) = 0;
    virtual int f18(int) = 0;
    virtual int f19(int) = 0;
    virtual int f20(int) = 0;
    virtual int f21(int, int) = 0;
    virtual int f22(int, int) = 0;
    virtual int f23() = 0;
    virtual int f24(int) = 0;
    virtual int f25(int, int, int) = 0;
    virtual int f26(int) = 0;
    virtual int f27(int, int) = 0;
    virtual int f28(int, int) = 0;
    virtual int f29(int, int) = 0;
    virtual int call(sp_msg *m) __asm__("FUN_08261ca0");
};

int sp_stub::call(sp_msg *m)
{
    switch (m->id) {
    case 0:
        return f0();
    case 1:
        return f1();
    case 2:
        return f2();
    case 3:
        return f3();
    case 4:
        return f4();
    case 5:
        return f5();
    case 6:
        return f6();
    case 7:
        return f7();
    case 8:
        return f8();
    case 9:
        return f9();
    case 10:
        return f10();
    case 11:
        return f11();
    case 12:
        return f12();
    case 13:
        return f13();
    case 14:
        return f14();
    case 15:
        return f15(m->u.i[0]);
    case 16:
        return f16(m->u.i[0]);
    case 17:
        return f17(m->u.i[0]);
    case 18:
        return f18(m->u.i[0]);
    case 19:
        return f19(m->u.i[0]);
    case 20:
        return f20(m->u.i[0]);
    case 21:
        return f21(m->u.i[0], m->u.i[1]);
    case 22:
        return f22(m->u.i[0], m->u.i[1]);
    case 23:
        return f23();
    case 24:
        return f24(m->u.i[0]);
    case 25:
        return f25(m->u.i[0], m->u.i[1], m->u.i[2]);
    case 26:
        return f26(m->u.i[0]);
    case 27:
        return f27(m->u.i[0], m->u.i[1]);
    case 28:
        return f28(m->u.i[0], m->u.i[1]);
    case 29:
        return f29(m->u.i[0], m->u.i[1]);
    }
    return (int)0x80000044;
}
