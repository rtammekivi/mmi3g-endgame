/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gl_State {
    int a;
    int b;
    unsigned char on;
    char pad9[3];
    int w[2];
    int c;
    int d;
};

struct gl_Ctl {
    virtual void v0();
    virtual void v1();
    virtual int attach(int a, unsigned char c, void *cmd, gl_State *st);
    virtual int detach();
};

struct gl_Sink {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual gl_Ctl *ctl();
};

struct gl_Src {
    virtual void d1();
    virtual void d0();
    virtual gl_Sink *get();
    int v;
};

struct gl_Base3 {
    virtual void d1();
};

struct gl_Base {
    virtual void d1();
};

struct gl_Dev : gl_Base, gl_Src, gl_Base3 {
    char cmd[12];
    gl_State st;
};

int gl_dev_stop(gl_Dev *d) __asm__("FUN_08208600");

void gl_dev_attach(gl_Dev *d, int a, unsigned char c) __asm__("FUN_08207340");
void gl_dev_attach(gl_Dev *d, int a, unsigned char c)
{
    d->st.c = 100;
    d->st.d = 100;
    d->st.on = d->st.b = d->st.a = 0x10000;
    d->get()->ctl()->attach(a, c, d->cmd, &d->st);
}

void gl_dev_detach(gl_Dev *d) __asm__("FUN_082073c0");
void gl_dev_detach(gl_Dev *d)
{
    gl_dev_stop(d);
    d->get()->ctl()->detach();
}

unsigned char gl_dev_on(gl_Dev *d) __asm__("FUN_08207400");
unsigned char gl_dev_on(gl_Dev *d)
{
    return d->st.on;
}

gl_State *gl_dev_state(gl_Dev *d) __asm__("FUN_08207420");
gl_State *gl_dev_state(gl_Dev *d)
{
    return &d->st;
}
