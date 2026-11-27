/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */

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

int nv_vid_unsupported_c(NvVid *v) __asm__("FUN_080ddec0");
int nv_vid_unsupported_c(NvVid *v)
{
    return 0x8000000c;
}

int nv_vid_set_mode(NvVid *v, NvVidMode *m) __asm__("FUN_080ddee0");
int nv_vid_set_mode(NvVid *v, NvVidMode *m)
{
    v->mode = *m;
    switch (v->mode.x0) {
    case 0:
        v->x168 = 0;
        break;
    case 1:
        v->x168 = 1;
        break;
    case 2:
        v->x168 = 2;
        break;
    case 3:
        v->x168 = 3;
        break;
    default:
        return 0x8000000f;
    }
    return 0;
}

int nv_vid_f11(NvVid *v, int a) __asm__("FUN_080ddfa0");
int nv_vid_f11(NvVid *v, int a)
{
    NvVidPriv *p = &v->priv;
    int r = 0;
    if (p->obj)
        r = p->obj->vt->f11(p->obj, p->id, a);
    return r;
}

int nv_vid_f16(NvVid *v) __asm__("FUN_080ddfe0");
int nv_vid_f16(NvVid *v)
{
    NvVidPriv *p = &v->priv;
    if (p->obj)
        return p->obj->vt->f16(p->obj, p->id);
    return 0;
}

int nv_vid_get_id(NvVid *v, int *id) __asm__("FUN_080de020");
int nv_vid_get_id(NvVid *v, int *id)
{
    *id = v->priv.id;
    return 0;
}

int nv_vid_f10(NvVid *v, int a) __asm__("FUN_080de040");
int nv_vid_f10(NvVid *v, int a)
{
    NvVidPriv *p = &v->priv;
    int r = 0;
    if (p->obj)
        r = p->obj->vt->f10(p->obj, p->id, a);
    return r;
}
