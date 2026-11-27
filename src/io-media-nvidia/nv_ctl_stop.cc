/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-regmove */
struct NvSink {
    virtual int F0() = 0;
    virtual int F1() = 0;
    virtual int F2() = 0;
    virtual int F3() = 0;
    virtual int F4() = 0;
};

struct NvCtl {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual int Close() = 0;
    char pad4[8];
    char cfg[4];
    int active;
    NvSink *sink;
    char dev[1];
};

int nv_ctl_stop(void *dev) __asm__("FUN_080e2c00");
int nvctl_stop(NvCtl *c) __asm__("FUN_080cf6a0");
int nvctl_stop(NvCtl *c)
{
    c->active = 0;
    int r = nv_ctl_stop(c->dev);
    if (r < 0)
        return r;
    return 0;
}

