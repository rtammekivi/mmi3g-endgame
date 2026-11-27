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

int nv_vid_attach(NvVid *v, int a) __asm__("FUN_080dd800");
int nv_vid_attach(NvVid *v, int a)
{
    if (v->priv.obj) {
        int r = v->priv.obj->vt->open(v->priv.obj, &v->priv.id, v->xc8, a, v->x4e8);
        if (r)
            return r;
    }
    NvVidPriv *p = &v->priv;
    p->x28 = a;
    p->x48 = 0;
    return 0;
}

int nv_vid_detach(NvVid *v) __asm__("FUN_080dd880");
int nv_vid_detach(NvVid *v)
{
    int r = 0;
    NvVidPriv *p = &v->priv;
    if (p->obj)
        r = p->obj->vt->close(p->obj, p->id);
    return r;
}

int nv_vid_clear48(NvVid *v) __asm__("FUN_080dd8c0");
int nv_vid_clear48(NvVid *v)
{
    v->priv.x48 = 0;
    return 0;
}

int nv_vid_ret0a(NvVid *v) __asm__("FUN_080dd8e0");
int nv_vid_ret0a(NvVid *v)
{
    return 0;
}

int nv_vid_ret0b(NvVid *v) __asm__("FUN_080dd900");
int nv_vid_ret0b(NvVid *v)
{
    return 0;
}

int nv_vid_get28(NvVid *v) __asm__("FUN_080dd920");
int nv_vid_get28(NvVid *v)
{
    return v->priv.x28;
}

int nv_vid_get32(NvVid *v) __asm__("FUN_080dd940");
int nv_vid_get32(NvVid *v)
{
    return v->priv.x32;
}

NvVidObj *nv_vid_obj(NvVid *v) __asm__("FUN_080dd960");
NvVidObj *nv_vid_obj(NvVid *v)
{
    return v->priv.obj;
}

void *nv_vid_cfg(NvVid *v) __asm__("FUN_080dd980");
void *nv_vid_cfg(NvVid *v)
{
    return v->cfg;
}

void *nv_vid_xcc(NvVid *v) __asm__("FUN_080dd9a0");
void *nv_vid_xcc(NvVid *v)
{
    return v->xcc;
}

int nv_vid_id(NvVid *v) __asm__("FUN_080dd9c0");
int nv_vid_id(NvVid *v)
{
    return v->priv.id;
}

int nv_vid_get40(NvVid *v) __asm__("FUN_080dd9e0");
int nv_vid_get40(NvVid *v)
{
    return v->priv.x40;
}

void *nv_vid_x4e8(NvVid *v) __asm__("FUN_080dda00");
void *nv_vid_x4e8(NvVid *v)
{
    return v->x4e8;
}

int nv_vid_get48(NvVid *v) __asm__("FUN_080dda20");
int nv_vid_get48(NvVid *v)
{
    return v->priv.x48;
}
