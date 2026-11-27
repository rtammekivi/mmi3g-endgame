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

typedef void (*FpsCb)(void);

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
    virtual void Enable(int id);
    virtual int Get(int id);
    virtual void v23();
    virtual void SetCallbacks(void *owner, FpsCb a, FpsCb b, FpsCb c, FpsCb d);
};

struct FpsSpu {
    char pad[0xc4];
    FpsOut *out;
    void *render;
    char cc[0xd8 - 0xcc];
    char d8[0x4ec - 0xd8];
    char lock[4];
    char x4f0[4];
    char x4f4[4];
    int flush;
    int x4fc;
    int pad500[2];
    int x508;
    int x50c;
    int x510;
    int pad514[2];
    int x51c;
    int pad520;
    int x524;
    int x528;
    int x52c;
    char pad530[0x54c - 0x530];
    int out_id;
    FpsNotify *notify;
    int id;
};

void *fps_render_open(FpsSpu *s, void *a, void *lock, void *b, void *c, void *d) __asm__("FUN_081ef460");
void fps_render_mode(void *r, int m) __asm__("FUN_081ef660");
void fps_render_enable(void *r, int e) __asm__("FUN_081eff20");
void fps_render_close(void *r) __asm__("FUN_081efec0");
void fps_render_stop(void *r) __asm__("FUN_081f0000");
void fps_render_reset(void *r) __asm__("FUN_081ef560");
void fps_cb_4260(void) __asm__("fps_cb_4260");
void fps_cb_4280(void) __asm__("fps_cb_4280");
void fps_cb_42a0(void) __asm__("fps_cb_42a0");
void fps_cb_42c0(void) __asm__("FUN_081942c0");
__asm__(".set fps_cb_4260, FUN_081940a0 + 0x1c0");
__asm__(".set fps_cb_4280, FUN_081940a0 + 0x1e0");
__asm__(".set fps_cb_42a0, FUN_081940a0 + 0x200");

int fps_open(FpsSpu *s) __asm__("FUN_08193160");
int fps_open(FpsSpu *s)
{
    FpsScope sc(s->notify, s->id, 0, 6);
    s->render = fps_render_open(s, s->cc, s->lock, s->x4f0, s->x4f4, s->d8);
    if (s->out)
        s->out->SetCallbacks(s, fps_cb_4260, fps_cb_4280, fps_cb_42a0, fps_cb_42c0);
    fps_render_mode(s->render, 2);
    fps_render_enable(s->render, 1);
    s->x4fc = 0;
    s->x508 = 0;
    s->x50c = 0;
    s->x510 = 0;
    s->flush = 0;
    s->x51c = 0;
    s->x524 = 0;
    s->x528 = 0;
    s->x52c = 0;
    return 0;
}

int fps_close(FpsSpu *s) __asm__("FUN_08193360");
int fps_close(FpsSpu *s)
{
    FpsScope sc(s->notify, s->id, 1, 6);
    if (s->out)
        s->out->SetCallbacks(s, 0, 0, 0, 0);
    fps_render_close(s->render);
    return 0;
}

int fps_stop(FpsSpu *s) __asm__("FUN_081934c0");
int fps_stop(FpsSpu *s)
{
    FpsScope sc(s->notify, s->id, 2, 6);
    fps_render_stop(s->render);
    fps_render_reset(s->render);
    if (s->out)
        s->out->Enable(s->out_id);
    s->flush = 0;
    s->x4fc = 0;
    s->x50c = 0;
    s->x528 = 0;
    s->x52c = 0;
    return 0;
}

int fps_get(FpsSpu *s) __asm__("FUN_08193660");
int fps_get(FpsSpu *s)
{
    FpsScope sc(s->notify, s->id, 3, 6);
    if (s->out)
        return s->out->Get(s->out_id);
    return 0;
}
