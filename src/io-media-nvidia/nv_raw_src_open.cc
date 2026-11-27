/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
static inline bool NV_FAILED(int r) { return r < 0; }

struct NvRsObj;
struct NvRsObjVt {
    void *v[8];
    int (*release)(NvRsObj *o);
};
struct NvRsObj {
    NvRsObjVt *vt;
};

struct NvRsPriv {
    int x0[4];
    int arg;
    NvRsObj *obj;
};

struct NvRawSrc {
    char x0[124];
    NvRsPriv p;
    char ev[0x170 - 148];
    char q[4];
};

NvRsObj *nv_rs_create(void *p) __asm__("FUN_081137a0");
int nv_ev_init(void *e, int x) __asm__("FUN_0819b8e0");
int nv_ev_destroy(void *e) __asm__("FUN_0819bba0");
int nv_queue_init(void *q, int size) __asm__("FUN_08106b80");
int nv_queue_destroy(void *q) __asm__("FUN_08106ba0");

int nv_rs_open(NvRawSrc *s, int arg) __asm__("FUN_080e9120");
int nv_rs_open(NvRawSrc *s, int arg)
{
    NvRsPriv *p = &s->p;
    p->arg = arg;
    p->obj = nv_rs_create(&s->p.x0[1]);
    if (__builtin_expect(!p->obj, 0))
        return 0x80000010;
    int r = nv_ev_init(s->ev, 0);
    if (NV_FAILED(r)) {
        p->obj->vt->release(p->obj);
        p->obj = 0;
        return r;
    }
    r = nv_queue_init(s->q, 0x1000);
    if (NV_FAILED(r)) {
        nv_ev_destroy(s->ev);
        p->obj->vt->release(p->obj);
        p->obj = 0;
        return r;
    }
    return 0;
}

int nv_rs_close(NvRawSrc *s) __asm__("FUN_080e9200");
int nv_rs_close(NvRawSrc *s)
{
    nv_ev_destroy(s->ev);
    NvRsPriv *p = &s->p;
    if (p->obj) {
        p->obj->vt->release(p->obj);
        p->obj = 0;
    }
    nv_queue_destroy(s->q);
    return 0;
}
