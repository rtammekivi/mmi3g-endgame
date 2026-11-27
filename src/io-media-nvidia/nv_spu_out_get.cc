/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct FpsNotify {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int Notify(int id, int what);
};

struct FpsScope {
    FpsNotify *n;
    int what;
    int id;
    FpsScope(FpsNotify *nn, int i, int w) : n(nn), what(w), id(i)
    {
        if (n && id != -1)
            n->Notify(id, 3);
    }
    ~FpsScope()
    {
        if (n && id != -1)
            n->Notify(id, what);
    }
};

struct FpsOut {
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
    virtual int Get(int id);
};

struct FpsSpu {
    char pad[0xc4];
    FpsOut *out;
    char pad2[0x54c - 0xc8];
    int out_id;
    FpsNotify *notify;
    int id;
};

int fps_get(FpsSpu *s) __asm__("FUN_08193660");
int fps_get(FpsSpu *s)
{
    FpsScope sc(s->notify, s->id, 6);
    if (s->out)
        return s->out->Get(s->out_id);
    return 0;
}
