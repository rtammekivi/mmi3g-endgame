/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvVdevObj {
    virtual void v0();
    virtual int release();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int busy();
    virtual int stop();
    virtual int pause();
};

struct NvVdev {
    virtual void v0();
    virtual void v1();
    virtual void run(int x);
    char pad[60];
    void *cfg;
    NvVdevObj *obj;
};

int nv_vdev_set_cfg(NvVdev *d, void *cfg) __asm__("FUN_080e2b60");
int nv_vdev_set_cfg(NvVdev *d, void *cfg)
{
    d->cfg = cfg;
    return 0;
}

int nv_vdev_close(NvVdev *d) __asm__("FUN_080e2b80");
int nv_vdev_close(NvVdev *d)
{
    if (!d->obj)
        return 0;
    int r = d->obj->busy();
    if (r)
        return r;
    d->obj->release();
    d->obj = 0;
    return 0;
}

int nv_vdev_start(NvVdev *d) __asm__("FUN_080e2bc0");
int nv_vdev_start(NvVdev *d)
{
    if (__builtin_expect(d->obj != 0, 1)) {
        d->run(0);
        return 0;
    }
    return 0x8000000a;
}

int nv_vdev_stop(NvVdev *d) __asm__("FUN_080e2c00");
int nv_vdev_stop(NvVdev *d)
{
    if (d->obj)
        return d->obj->stop();
    return 0;
}

int nv_vdev_pause(NvVdev *d) __asm__("FUN_080e2c40");
int nv_vdev_pause(NvVdev *d)
{
    if (d->obj)
        return d->obj->pause();
    return 0;
}
