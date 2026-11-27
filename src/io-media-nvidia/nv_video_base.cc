/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvVidObj;
struct NvVidObjVt {
    int (*open)(NvVidObj *o, int *id, void *a, int b, void *c);
    int (*close)(NvVidObj *o, int id);
    int (*info)(NvVidObj *o, int id, void *info);
    int (*data)(NvVidObj *o, int id, int a, int b, int c, long long t, int d, int e);
    void *v4[2];
    int (*data2)(NvVidObj *o, int id, int a, int b, long long t, int c);
    int (*stop)(NvVidObj *o, int id);
    void *v8;
    int (*start)(NvVidObj *o, int id);
    int (*f10)(NvVidObj *o, int id, int a);
    int (*f11)(NvVidObj *o, int id, int a);
    void *v12;
    int (*mode)(NvVidObj *o, int id, int a, int b);
    void *v14[2];
    int (*f16)(NvVidObj *o, int id);
    int (*f17)(NvVidObj *o, int id);
};
struct NvVidObj {
    NvVidObjVt *vt;
};

struct NvVidPriv {
    int x0[7];
    int x28;
    int x32;
    NvVidObj *obj;
    int x40;
    int id;
    int x48;
    int x52;
    int x56;
    int x60;
};

struct NvVidMode {
    int x0;
    int x4;
};

struct NvVid;
struct NvVidVt {
    void *v[10];
    int (*set_mode)(NvVid *v, NvVidMode *m);
    void *v11[10];
    int (*f21)(NvVid *v);
};

struct NvVid {
    NvVidVt *vt;
    int x4;
    char base[0xc0];
    char xc8[4];
    char xcc[0x4e0 - 0xcc];
    NvVidMode mode;
    char x4e8[8];
    char cfg[0x8c];
    char pad[0x93c - 0x57c];
    NvVidPriv priv;
};

extern const long long nv_time_invalid __asm__("d_082a6a18");

static inline bool NV_FAILED(int r) { return r < 0; }

int nv_vid_base_open(void *b, int a) __asm__("FUN_080e1140");
int nv_vid_base_close(void *b) __asm__("FUN_080e1180");
int nv_vid_base_stop(void *b) __asm__("FUN_080e11c0");
int nv_vid_update_time(NvVid *v, int r, long long t) __asm__("FUN_080de0e0");

int nv_vid_unsupported(NvVid *v) __asm__("FUN_080dd680");
int nv_vid_unsupported(NvVid *v)
{
    return 0x8000000a;
}

int nv_vid_open(NvVid *v, int a, int b, int c) __asm__("FUN_080dd6a0");
int nv_vid_open(NvVid *v, int a, int b, int c)
{
    NvVidPriv *p = &v->priv;
    p->x40 = a;
    p->x32 = c;
    int r = nv_vid_base_open(v->base, b);
    if (NV_FAILED(r)) {
        p->x40 = 0;
        return r;
    }
    return 0;
}

int nv_vid_close(NvVid *v) __asm__("FUN_080dd6e0");
int nv_vid_close(NvVid *v)
{
    int r = nv_vid_base_close(v->base);
    v->priv.x40 = 0;
    return r;
}

static inline int nv_vid_stop_impl(NvVid *v)
{
    NvVidPriv *p = &v->priv;
    p->x48 = 1;
    if (p->obj)
        p->obj->vt->stop(p->obj, p->id);
    return nv_vid_base_stop(v->base);
}

int nv_vid_stop(NvVid *v) __asm__("FUN_080dd720");
int nv_vid_stop(NvVid *v)
{
    return nv_vid_stop_impl(v);
}

