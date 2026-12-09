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
            n->Notify(id, 5);
    }
    ~FpsScope()
    {
        if (n && id != -1)
            n->Notify(id, what);
    }
};

struct FpsArea {
    int a;
    int b;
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
    virtual int Set(int id, FpsArea *area);
};

struct FpsCur {
    int valid;
    int a;
    int b;
    int c;
    int d;
    int e;
    char pad18[44 - 24];
    int x2c;
};

struct FpsBc {
    int x0;
    int x4;
    FpsOut *out;
    void *render;
};

struct FpsSpu {
    char pad[0xbc];
    FpsBc bc;
    char pad2[0x4fc - 0xcc];
    FpsCur cur;
    char pad530[0x54c - 0x52c];
    int out_id;
    FpsNotify *notify;
    int id;
};

void fps_render_area(void *r, int b) __asm__("FUN_081f00a0");
int fps_update(FpsSpu *s) __asm__("FUN_08194840");

int fps_set_out(FpsSpu *s, int id, int a, int b, int c) __asm__("FUN_081937c0");
int fps_set_out(FpsSpu *s, const int id, int a, int b, int c)
{
    FpsScope sc(s->notify, s->id, 6);
    FpsCur *cur = &s->cur;
    FpsArea area = { a, b };
    cur->x2c = 0;
    FpsBc *bc = &s->bc;
    { int z_; __asm__ volatile ("" : "=z" (z_)); }
    if (bc->out)
        bc->out->Set(id, &area);
    s->out_id = id;
    fps_render_area(bc->render, b);
    cur->c = c;
    return fps_update(s);
}

