/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZdaPv=0x08045984 memcpy=0x0804524c _Znaj=0x08044fdc strlen=0x08045d20 strcpy=0x08044fb8 __movstr_i4_odd=0x0804527c */
extern "C" void *memcpy(void *d, const void *s, unsigned n);
extern "C" unsigned strlen(const char *s) throw();
extern "C" char *strcpy(char *d, const char *s) throw();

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

    int m0(const gk_args * a, const char * b, int *out) __asm__("FUN_081f1fe0");
};

int gk_proxy::m0(const gk_args *const a, const char * b, int *out)
{
    gk_call m(0, out);
    m.u = *a;
    if (b) {
        m.buf = new char[strlen(b) + 1];
        strcpy(m.buf, b);
    }
    return call(&m);
}
