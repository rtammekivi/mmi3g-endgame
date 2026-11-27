/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __movstr_i4_even=0x0804506c __movstr_i4_odd=0x0804527c */
struct NvVidInfo {
    int x0;
    int x4;
    float f8;
    float f12;
    int mode;
    int x20;
    int x24;
    int x28;
    int pad32;
};

struct NvVidInfo2 {
    int x0;
    int x4;
    float f8;
    float f12;
    int x16;
    int x20;
};

struct NvVidObj;
struct NvVidObjVt {
    void *v0[2];
    int (*info)(NvVidObj *o, int id, NvVidInfo *info);
    void *v3[7];
    int (*f10)(NvVidObj *o, int id, int a);
    int (*f11)(NvVidObj *o, int id, int a);
    void *v12;
    int (*mode)(NvVidObj *o, int id, int a, int b);
    void *v14[2];
    int (*f16)(NvVidObj *o, int id);
};
struct NvVidObj {
    NvVidObjVt *vt;
};

struct NvVidSink;
struct NvVidSinkVt {
    void *v[9];
    int (*info)(NvVidSink *s, NvVidInfo2 *i);
};
struct NvVidSink {
    NvVidSinkVt *vt;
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

struct NvVidCfg {
    int x0;
    int mode;
    char rest[0x84];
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
    char pad4[0x168 - 4];
    int x168;
    char pad16c[0x4e0 - 0x16c];
    NvVidMode mode;
    char x4e8[8];
    NvVidCfg cfg;
    char pad[0x93c - 0x57c];
    NvVidPriv priv;
};

struct NvVidReqA {
    char pad[28];
    int x28;
    int x32;
    int x36;
    int x40;
    int pad44[5];
};

struct NvVidSize {
    int pad[3];
    int x12;
    int x16;
    float f20;
    float f24;
    int x28;
    int x32;
};

struct NvVidReq {
    NvVidCfg cfg;
    char pad[0x3fc - 0x8c];
    NvVidReqA a;
    NvVidSize size;
};

static inline bool NV_FAILED(int r) { return r < 0; }

void nv_vid_get_sink(NvVidSink **s) __asm__("FUN_081124c0");

int nv_vid_configure(NvVid *v, NvVidReq *req) __asm__("FUN_080ddc00");
int nv_vid_configure(NvVid *v, NvVidReq *req)
{
    NvVidSize *s = &req->size;
    NvVidInfo info;
    info.x0 = s->x12;
    info.x4 = s->x16;
    info.f8 = s->f20;
    info.f12 = s->f24;
    info.x20 = s->x28;
    info.x24 = s->x32;
    info.x28 = v->vt->f21(v);
    NvVidSink *sink;
    nv_vid_get_sink(&sink);
    if (sink) {
        NvVidInfo2 i2;
        i2.x0 = s->x12;
        i2.x4 = s->x16;
        i2.f8 = s->f20;
        i2.f12 = s->f24;
        i2.x16 = s->x28;
        i2.x20 = s->x32;
        sink->vt->info(sink, &i2);
    }
    switch (req->cfg.mode) {
    case 0:
    case 1:
    case 2:
        break;
    default:
        return 0x8000000f;
    }
    info.mode = req->cfg.mode;
    NvVidPriv *p = &v->priv;
    if (p->obj) {
        int r = p->obj->vt->info(p->obj, p->id, &info);
        if (r)
            return r;
    }
    int a, b;
    switch (req->a.x28) {
    case 0:
        a = 0;
        break;
    case 1:
        a = 1;
        break;
    case 2:
        a = 2;
        break;
    default:
        return 0x80000024;
    }
    switch (req->a.x32) {
    case 0:
        b = 0;
        break;
    case 1:
        b = 1;
        break;
    case 2:
        b = 2;
        break;
    default:
        return 0x80000024;
    }
    if (p->obj) {
        int r = p->obj->vt->mode(p->obj, p->id, a, b);
        if (r < 0)
            return r;
        NvVidReqA *ra = &req->a;
        if (ra->x36) {
            r = p->obj->vt->f11(p->obj, p->id, ra->x40);
            if (NV_FAILED(r))
                return r;
        }
        r = v->vt->set_mode(v, &v->mode);
        if (r < 0)
            return r;
    }
    v->cfg = req->cfg;
    NvVidPriv *q = &v->priv;
    q->x56 = 0;
    q->x60 = 0;
    q->x52 = 0;
    return 0;
}

