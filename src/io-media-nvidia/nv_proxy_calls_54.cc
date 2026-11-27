/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZdaPv=0x08045984 memcpy=0x0804524c */
extern "C" void *memcpy(void *d, const void *s, unsigned n);

struct gg_hmsf {
    unsigned char h;
    unsigned char m;
    unsigned char s;
    unsigned char f;
    gg_hmsf(const gg_hmsf &o);
    gg_hmsf &operator=(const gg_hmsf &o)
    {
        memcpy(this, &o, 4);
        return *this;
    }
};

struct gg_s24 {
    int w[6];
};

union gg_args {
    int i[33];
    unsigned short s[66];
    gg_s24 st;
};

struct gg_call {
    int id;
    gg_args u;
    char *buf;
    int *out;
    gg_call(int i, int *o)
    {
        id = i;
        out = o;
        buf = 0;
    }
    ~gg_call()
    {
        if (buf)
            delete[] buf;
    }
};

struct gg_proxy {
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
    virtual int call(gg_call *c);

    int m54(int a, int *out) __asm__("FUN_081f6680");
    int m55(int *out) __asm__("FUN_081f67c0");
    int m56(int *out) __asm__("FUN_081f6900");
    int m57(int *out) __asm__("FUN_081f6a40");
    int m58(int *out) __asm__("FUN_081f6b80");
    int m59(int *out) __asm__("FUN_081f6cc0");
    int m60(int *out) __asm__("FUN_081f6e00");
    int m61(int *out) __asm__("FUN_081f6f40");
    int m62(unsigned short a, int *out) __asm__("FUN_081f7080");
    int m63(int a, int *out) __asm__("FUN_081f71c0");
    int m64(int a, int b, int *out) __asm__("FUN_081f7300");
};

int gg_proxy::m54(int a, int *out)
{
    gg_call m(54, out);
    m.u.i[0] = a;
    return call(&m);
}

int gg_proxy::m55(int *out)
{
    gg_call m(55, out);
    return call(&m);
}

int gg_proxy::m56(int *out)
{
    gg_call m(56, out);
    return call(&m);
}

int gg_proxy::m57(int *out)
{
    gg_call m(57, out);
    return call(&m);
}

int gg_proxy::m58(int *out)
{
    gg_call m(58, out);
    return call(&m);
}

int gg_proxy::m59(int *out)
{
    gg_call m(59, out);
    return call(&m);
}

int gg_proxy::m60(int *out)
{
    gg_call m(60, out);
    return call(&m);
}

int gg_proxy::m61(int *out)
{
    gg_call m(61, out);
    return call(&m);
}

int gg_proxy::m62(unsigned short a, int *out)
{
    gg_call m(62, out);
    m.u.s[0] = a;
    return call(&m);
}

int gg_proxy::m63(int a, int *out)
{
    gg_call m(63, out);
    m.u.i[0] = a;
    return call(&m);
}

int gg_proxy::m64(int a, int b, int *out)
{
    gg_call m(64, out);
    m.u.i[0] = a;
    m.u.i[1] = b;
    return call(&m);
}
