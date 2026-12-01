/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: fprintf=0x0804557c __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
extern "C" int fprintf(void *f, const char *fmt, ...);

extern const char s_m_pt[] __asm__("s_082b0fc4");
extern const char s_assert[] __asm__("s_082b0ec4");
extern const char s_nvptr_h[] __asm__("s_082b0f14");

#define NV_STDERR ((void *)0x08380678)

template <class T> struct NvPtr {
    T *m_pT;
    T *operator->()
    {
        (m_pT) || (fprintf(NV_STDERR, s_assert, s_nvptr_h, 0x85, s_m_pt) && --*(volatile int *)0);
        return m_pT;
    }
};

template <class T> struct NvRelPtr {
    union { T *m_pT; };
    T *operator->()
    {
        (m_pT) || (fprintf(NV_STDERR, s_assert, s_nvptr_h, 0x85, s_m_pt) && --*(volatile int *)0);
        return m_pT;
    }
    void release()
    {
        T *p = m_pT;
        if (p) {
            m_pT = 0;
            p->Release();
        }
    }
};

struct cd_tracer {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual int Log(int ctx, int code);
};

struct cd_scope {
    cd_tracer *t;
    int code;
    int ctx;
    cd_scope(cd_tracer *tr, int c, int id) : code(11), ctx(c)
    {
        *(int *)&t = (int)tr;
        if (t && ctx != -1)
            t->Log(ctx, id);
    }
    ~cd_scope()
    {
        if (t && ctx != -1)
            t->Log(ctx, code);
    }
};

struct cd_ctl {
    virtual void v0();
    virtual int Release();
    virtual void v2(); virtual void v3(); virtual void v4();
    virtual int Stop();
};

struct cd_sink {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual int Detach(void *cb);
};

int cd_enc_close(char *p) __asm__("FUN_080e04c0");

struct NvCdda {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual int Close();
    char pad4[16];
    char cb[8];
    union { int x28; };
    NvPtr<cd_sink> sink;
    NvRelPtr<cd_ctl> ctl;
    char enc[0x10c - 40];
    cd_tracer *tracer;
    int ctx;
    int uninit() __asm__("FUN_0810a820");
};

int NvCdda::uninit()
{
    cd_scope s(tracer, ctx, 1);
    Close();
    cd_enc_close(enc);
    if (__builtin_expect(ctl.m_pT != 0, 1)) {
        ctl->Stop();
        ctl.release();
    }
    sink->Detach(cb);
    x28 = 0;
    return 0;
}
