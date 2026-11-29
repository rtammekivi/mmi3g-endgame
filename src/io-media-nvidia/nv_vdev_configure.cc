/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvVdevObj {
    virtual void v0();
    virtual int release();
    virtual void v2();
    virtual void v3();
    virtual int open(void *cfg);
    virtual int busy();
    virtual int stop();
    virtual int pause();
    virtual int configure(void *a);
    virtual int query(int *out);
};

struct NvVdev {
    virtual void v0();
    virtual void v1();
    virtual void run(int x);
    char pad[60];
    void *cfg;
    NvVdevObj *obj;
    int configure(int *a) __asm__("FUN_080e2c80");
};

int nv_vdev_obj_create(int type, NvVdevObj **out) __asm__("FUN_081136c0");

int NvVdev::configure(int *a)
{
    int r;
    if (obj) {
        r = obj->busy();
        if (r)
            return r;
        obj->release();
        obj = 0;
    }
    r = nv_vdev_obj_create(*a, &obj);
    if (__builtin_expect(r != 0, 1))
        return r;
    r = obj->configure(a);
    if (r)
        goto fail;
    r = obj->open(cfg);
    if (r)
        goto fail;
    r = obj->configure(a);
    if (r == 0)
        return 0;
fail:
    obj->release();
    obj = 0;
    return r;
}
