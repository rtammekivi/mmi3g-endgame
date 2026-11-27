/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
static inline bool NV_FAILED(int r) { return r < 0; }

struct NvSrcOwner {
    char pad0[8];
    void *owner;
};

struct NvSrcB {
    void *vt;
    char pad4[0x78];
    NvSrcOwner o;
    char dev[0x20];
    char ev[0x4c];
    char queue[4];
};

int nv_ev_init(void *e, int x) __asm__("FUN_0819b8e0");
int nv_ev_destroy(void *e) __asm__("FUN_0819bba0");
int nv_dev_attach(void *d, void *e) __asm__("FUN_081986c0");
int nv_dev_close(void *d) __asm__("FUN_081986e0");
int nv_queue_destroy(void *q) __asm__("FUN_08106ba0");

int nv_src_b_open(NvSrcB *s, void *owner) __asm__("FUN_080e4be0");
int nv_src_b_open(NvSrcB *s, void *owner)
{
    s->o.owner = owner;
    int r = nv_ev_init(s->ev, 0);
    if (__builtin_expect(NV_FAILED(r), 1))
        return r;
    r = nv_dev_attach(s->dev, s->ev);
    if (NV_FAILED(r)) {
        nv_ev_destroy(s->ev);
        return r;
    }
    return 0;
}

int nv_src_b_close(NvSrcB *s) __asm__("FUN_080e4c60");
int nv_src_b_close(NvSrcB *s)
{
    nv_queue_destroy(s->queue);
    nv_dev_close(s->dev);
    nv_ev_destroy(s->ev);
    return 0;
}
