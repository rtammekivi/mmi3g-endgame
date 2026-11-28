/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
struct gm_Msg {
    int type;
    int arg;
};

struct gm_Target {
    virtual void v0();
    virtual void v1();
    virtual int on0();
    virtual int on1(int arg);
    virtual int post(gm_Msg *m);
};

int gm_post1(gm_Target *t, int arg) __asm__("FUN_0820c640");
int gm_post1(gm_Target *t, int arg)
{
    gm_Msg m;
    m.arg = arg;
    m.type = 1;
    return t->post(&m);
}
