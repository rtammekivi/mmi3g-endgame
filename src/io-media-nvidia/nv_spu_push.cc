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

struct FpsSpu {
    char pad[0xc8];
    void *render;
    char pad0cc[0x52c - 0xcc];
    int x52c;
    char pad530[0x550 - 0x530];
    FpsNotify *notify;
    int id;
};

struct FpsPkt {
    char pad[12];
    const unsigned char *data;
    unsigned short len;
    int pts;
};

int fps_free_slots(void *r, int *n) __asm__("FUN_081efe60");
int fps_feed(void *r, const unsigned char *data, unsigned short len, int pts) __asm__("FUN_081efaa0");

int fps_push(FpsSpu *s, FpsPkt *p) __asm__("FUN_08193e80");
int fps_push(FpsSpu *s, FpsPkt *p)
{
    int n = 0;
    if (__builtin_expect(fps_free_slots(s->render, &n) == 0, 1) && __builtin_expect(n != 0, 1)) {
        FpsScope sc(s->notify, s->id, 4, 6);
        if (fps_feed(s->render, p->data, p->len, p->pts) == 2)
            s->x52c = 1;
        return 0;
    }
    return 0x80000012;
}
