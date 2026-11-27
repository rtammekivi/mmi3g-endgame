/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
static inline bool NV_FAILED(int r) { return r < 0; }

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

int nv_ctl_open(void *dev, void *cfg) __asm__("FUN_080e2b60");
void nv_ctl_close(void *dev) __asm__("FUN_080e2b80");
int nv_ctl_start(void *dev) __asm__("FUN_080e2bc0");
int nv_ctl_flush(void *dev) __asm__("FUN_080e2c80");

int nvctl_open(NvCtl *c, NvSink *s) __asm__("FUN_080cf5c0");
int nvctl_open(NvCtl *c, NvSink *s)
{
    c->sink = s;
    if (!s)
        return 0x8000000e;
    int r = nv_ctl_open(c->dev, c->cfg);
    if (NV_FAILED(r))
        return r;
    c->active = 0;
    return 0;
}

int nvctl_close(NvCtl *c) __asm__("FUN_080cf600");
int nvctl_close(NvCtl *c)
{
    c->Close();
    nv_ctl_close(c->dev);
    c->sink = 0;
    return 0;
}

int nvctl_flush(NvCtl *c) __asm__("FUN_080cf640");
int nvctl_flush(NvCtl *c)
{
    int r = nv_ctl_flush(c->dev);
    if (r < 0)
        return r;
    return 0;
}

int nvctl_start(NvCtl *c) __asm__("FUN_080cf660");
int nvctl_start(NvCtl *c)
{
    int r = nv_ctl_start(c->dev);
    if (r < 0)
        return r;
    c->active = 1;
    return 0;
}


