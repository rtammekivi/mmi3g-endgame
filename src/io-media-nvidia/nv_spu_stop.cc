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
    FpsScope(FpsNotify *nn, int i, int e, int w) : n(nn), what(w), id(i)
    {
        if (n && id != -1)
            n->Notify(id, e);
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
    virtual int Enable(int id);
};

struct FpsSpu {
    char pad[0xc4];
    FpsOut *out;
    void *render;
    char pad0cc[0x4f8 - 0xcc];
    int flush;
    int x4fc;
    int pad500[3];
    int x50c;
    char pad510[0x528 - 0x510];
    int x528;
    int x52c;
    char pad530[0x54c - 0x530];
    int out_id;
    FpsNotify *notify;
    int id;
};

void fps_render_stop(void *r) __asm__("FUN_081f0000");
void fps_render_reset(void *r) __asm__("FUN_081ef560");

int fps_stop(FpsSpu *s) __asm__("FUN_081934c0");
int fps_stop(FpsSpu *s)
{
    FpsScope sc(s->notify, s->id, 2, 6);
    fps_render_stop(s->render);
    fps_render_reset(s->render);
    if (s->out)
        s->out->Enable(s->out_id);
    s->x4fc = 0;
    s->flush = 0;
    s->x50c = 0;
    s->x528 = 0;
    s->x52c = 0;
    return 0;
}
