/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
static inline bool NV_SUCCEEDED(int r) { return r >= 0; }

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
    char pad[64];
    NvVdevObj *obj;
};

int nv_vdev_query(NvVdev *d) __asm__("FUN_080e2d40");
int nv_vdev_query(NvVdev *d)
{
    int x;
    return NV_SUCCEEDED(d->obj->query(&x));
}
