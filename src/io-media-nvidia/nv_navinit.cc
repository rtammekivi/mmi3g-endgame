/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gm_dvd2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void *f32();
    virtual void v9();
    virtual void *f40();
};

struct gm_sub {
    virtual void v0();
    virtual void v1();
    virtual gm_dvd2 *get();
};

int gm_reset(void *p) __asm__("FUN_0820d1e0");
int gm_get_mode(void *p) __asm__("FUN_082073c0");
int gm_set_mode(void *p) __asm__("FUN_08205aa0");
int gm_sub4(void *p) __asm__("FUN_08261ca0");

struct gm_ctl {
    int x0;
    int x4;
    char sub_[4];

    gm_sub *sub() { return (gm_sub *)sub_; }
    int Reset() __asm__("FUN_0820c9a0");
};

int gm_ctl::Reset()
{
    gm_reset(this);
    gm_get_mode(sub()->get()->f32());
    gm_set_mode(sub()->get()->f40());
    return 0;
}

int gm_sub4_thunk(char *p) __asm__("FUN_0820ca20");
int gm_sub4_thunk(char *p)
{
    return gm_sub4(p + 4);
}

struct gm_Msg {
    int type;
    int arg;
};

struct gm_Target {
    virtual void v0();
    virtual void v1();
    virtual int on0();
    virtual int on1(int arg);
};

int gm_dispatch2(gm_Target *t, gm_Msg *m) __asm__("FUN_0820ca40");
int gm_dispatch2(gm_Target *t, gm_Msg *m)
{
    switch (m->type) {
    case 0:
        return t->on0();
    case 1:
        return t->on1(m->arg);
    }
    return 0x8000000b;
}
