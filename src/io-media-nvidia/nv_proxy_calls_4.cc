/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZdaPv=0x08045984 memcpy=0x0804524c _Znaj=0x08044fdc strlen=0x08045d20 strcpy=0x08044fb8 __movstr_i4_odd=0x0804527c */
extern "C" void *memcpy(void *d, const void *s, unsigned n);
extern "C" unsigned strlen(const char *s);
extern "C" char *strcpy(char *d, const char *s);

struct gk_hmsf {
    unsigned char h;
    unsigned char m;
    unsigned char s;
    unsigned char f;
    gk_hmsf(const gk_hmsf &o);
    gk_hmsf &operator=(const gk_hmsf &o)
    {
        memcpy(this, &o, 4);
        return *this;
    }
};

struct gk_s24 {
    int w[6];
};

union gk_args {
    int i[33];
    unsigned short s[66];
    gk_s24 st;
};

struct gk_call {
    int id;
    gk_args u;
    char *buf;
    int *out;
    gk_call(int i, int *o)
    {
        id = i;
        out = o;
        buf = 0;
    }
    ~gk_call()
    {
        if (buf)
            delete[] buf;
    }
};

struct gk_proxy {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual int call(gk_call *c);

    int m4(int a, int *out) __asm__("FUN_081f2540");
    int m5(int a, int *out) __asm__("FUN_081f2680");
    int m6(int a, unsigned short b, int *out) __asm__("FUN_081f27c0");
    int m7(int *out) __asm__("FUN_081f2920");
    int m8(int *out) __asm__("FUN_081f2a60");
    int m9(int *out) __asm__("FUN_081f2ba0");
    int m10(int *out) __asm__("FUN_081f2ce0");
    int m11(int *out) __asm__("FUN_081f2e20");
    int m12(int a, int *out) __asm__("FUN_081f2f60");
    int m13(int *out) __asm__("FUN_081f30a0");
    int m14(int *out) __asm__("FUN_081f31e0");
    int m15(int *out) __asm__("FUN_081f3320");
    int m16(int *out) __asm__("FUN_081f3460");
    int m17(int *out) __asm__("FUN_081f35a0");
    int m18(int *out) __asm__("FUN_081f36e0");
    int m19(int *out) __asm__("FUN_081f3820");
    int m20(int *out) __asm__("FUN_081f3960");
    int m21(int a, int *out) __asm__("FUN_081f3aa0");
    int m22(int *out) __asm__("FUN_081f3be0");
    int m23(int *out) __asm__("FUN_081f3d20");
    int m24(int *out) __asm__("FUN_081f3e60");
    int m25(unsigned short a, int *out) __asm__("FUN_081f3fa0");
    int m26(int a, int *out) __asm__("FUN_081f40e0");
    int m27(int a, int b, int *out) __asm__("FUN_081f4220");
    int m28(int a, int *out) __asm__("FUN_081f4380");
};

int gk_proxy::m4(int a, int *out)
{
    gk_call m(4, out);
    m.u.i[0] = a;
    return call(&m);
}

int gk_proxy::m5(int a, int *out)
{
    gk_call m(5, out);
    m.u.i[0] = a;
    return call(&m);
}

int gk_proxy::m6(int a, unsigned short b, int *out)
{
    gk_call m(6, out);
    m.u.i[0] = a;
    m.u.s[2] = b;
    return call(&m);
}

int gk_proxy::m7(int *out)
{
    gk_call m(7, out);
    return call(&m);
}

int gk_proxy::m8(int *out)
{
    gk_call m(8, out);
    return call(&m);
}

int gk_proxy::m9(int *out)
{
    gk_call m(9, out);
    return call(&m);
}

int gk_proxy::m10(int *out)
{
    gk_call m(10, out);
    return call(&m);
}

int gk_proxy::m11(int *out)
{
    gk_call m(11, out);
    return call(&m);
}

int gk_proxy::m12(int a, int *out)
{
    gk_call m(12, out);
    m.u.i[0] = a;
    return call(&m);
}

int gk_proxy::m13(int *out)
{
    gk_call m(13, out);
    return call(&m);
}

int gk_proxy::m14(int *out)
{
    gk_call m(14, out);
    return call(&m);
}

int gk_proxy::m15(int *out)
{
    gk_call m(15, out);
    return call(&m);
}

int gk_proxy::m16(int *out)
{
    gk_call m(16, out);
    return call(&m);
}

int gk_proxy::m17(int *out)
{
    gk_call m(17, out);
    return call(&m);
}

int gk_proxy::m18(int *out)
{
    gk_call m(18, out);
    return call(&m);
}

int gk_proxy::m19(int *out)
{
    gk_call m(19, out);
    return call(&m);
}

int gk_proxy::m20(int *out)
{
    gk_call m(20, out);
    return call(&m);
}

int gk_proxy::m21(int a, int *out)
{
    gk_call m(21, out);
    m.u.i[0] = a;
    return call(&m);
}

int gk_proxy::m22(int *out)
{
    gk_call m(22, out);
    return call(&m);
}

int gk_proxy::m23(int *out)
{
    gk_call m(23, out);
    return call(&m);
}

int gk_proxy::m24(int *out)
{
    gk_call m(24, out);
    return call(&m);
}

int gk_proxy::m25(unsigned short a, int *out)
{
    gk_call m(25, out);
    m.u.s[0] = a;
    return call(&m);
}

int gk_proxy::m26(int a, int *out)
{
    gk_call m(26, out);
    m.u.i[0] = a;
    return call(&m);
}

int gk_proxy::m27(int a, int b, int *out)
{
    gk_call m(27, out);
    m.u.i[0] = a;
    m.u.i[1] = b;
    return call(&m);
}

int gk_proxy::m28(int a, int *out)
{
    gk_call m(28, out);
    m.u.i[0] = a;
    return call(&m);
}
