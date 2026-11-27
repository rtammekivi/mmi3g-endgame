/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gl_Obj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual int v6();
};

struct gl_Ctx {
    virtual void v0();
    virtual void v1();
    virtual gl_Obj *v2();
};

int gl_lock(void *p) __asm__("FUN_08266f80");
void gl_sync(void *p, void *q) __asm__("FUN_082608a0");
void gl_reset(void *p) __asm__("FUN_08261360");
int gl_conv(int v) __asm__("FUN_08202860");

int gl_ret0(void *p) __asm__("FUN_08206040");
int gl_ret0(void *p)
{
    return 0;
}

bool gl_valid_d(void *p, int v) __asm__("FUN_08206060");
bool gl_valid_d(void *p, int v)
{
    if (v == 15)
        return true;
    if ((unsigned int)(v - 1) > 7)
        return false;
    return true;
}

bool gl_valid_e(void *p, unsigned int v) __asm__("FUN_08206080");
bool gl_valid_e(void *p, unsigned int v)
{
    if (v > 2)
        return false;
    return true;
}

int gl_update(gl_Ctx *c, int flag) __asm__("FUN_082060a0");
int gl_update(gl_Ctx *c, int flag)
{
    char *p = (char *)c;
    gl_lock(p + 0x104);
    if (flag)
        gl_reset(p + 0x8c);
    gl_sync(p + 0x8c, p + 8);
    int r = gl_conv(c->v2()->v6());
    if (r)
        return r;
    return 0;
}

int gl_get1d8(void *p) __asm__("FUN_08206140");
int gl_get1d8(void *p)
{
    return *(int *)((char *)p + 0x1d8);
}
