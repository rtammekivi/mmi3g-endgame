/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __movstr_i4_even=0x0804506c */
struct NvVidInfo {
    int x0;
    int x4 __attribute__((may_alias));
    float f8 __attribute__((may_alias));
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

struct NvVidMode {
    int x0;
    int x4;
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
    int x12 __attribute__((may_alias));
    int x16;
    float f20 __attribute__((may_alias));
    float f24;
    int x28;
    int x32;
};

struct NvVidReq {
    int x0;
    int mode;
    char pad[0x3fc - 8];
    NvVidReqA a;
    NvVidSize size;
    int x460, x464;
};

struct NvVid;
struct NvVidVt {
    void *v[10];
    int (*set_mode)(NvVid *v, NvVidMode *m);
    void *v11[10];
    int (*f21)(NvVid *v);
};

struct NvVid {
    NvVidVt *vt __attribute__((may_alias));
    char pad4[0x4e0 - 4];
    NvVidMode mode;
    int x4e8, x4ec;
    NvVidReq cfg;
    int x958, x95c;
    NvVidObj *obj;
    int x964;
    int id;
    int x96c;
    int x970;
    long long x974;
};

static inline bool NV_FAILED(int r) { return r < 0; }

int nv_vid_get_sink(NvVidSink **s) __asm__("FUN_081124c0");

int nv_vid_configure(NvVid *v, NvVidReq *req) __asm__("FUN_080ddc00");
int nv_vid_configure(NvVid *v, NvVidReq *req)
{
    NvVidInfo info;
    {
        int a = req->size.x12;
        int c = req->size.x28;
        float b = req->size.f20;
        info.x0 = a;
        info.x20 = c;
        info.f8 = b;
    }
    {
        int a = req->size.x16;
        float b = req->size.f24;
        int c = req->size.x32;
        info.f12 = b;
        info.x4 = a;
        info.x24 = c;
    }
    info.x28 = v->vt->f21(v);
    NvVidSink *sink;
    nv_vid_get_sink(&sink);
    if (sink) {
        NvVidInfo2 i2;
        {
        float b1 = req->size.f24;
        int a1 = req->size.x12;
        int c1 = req->size.x28;
        i2.x0 = a1;
        i2.x16 = c1;
        i2.f8 = b1;
        }
        NvVidSinkVt *svt = sink->vt;
        {
        float b2 = req->size.f20;
        int a2 = req->size.x16;
        int c2 = req->size.x32;
        i2.f12 = b2;
        i2.x4 = a2;
        i2.x20 = c2;
        }
        svt->info(sink, &i2);
    }
    switch (req->mode) {
    case 0:
        info.mode = req->mode;
        break;
    case 1:
        info.mode = req->mode;
        break;
    case 2:
        info.mode = req->mode;
        break;
    default:
        return 0x8000000f;
    }
    if (v->obj) {
        int r = v->obj->vt->info(v->obj, v->id, &info);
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
    if (v->obj) {
        int r = v->obj->vt->mode(v->obj, v->id, a, b);
        if (__builtin_expect(NV_FAILED(r), 1))
            return r;
        NvVidReqA *ra = &req->a;
        if (ra->x36) {
            r = v->obj->vt->f11(v->obj, v->id, ra->x40);
            if (NV_FAILED(r))
                return r;
        }
        r = v->vt->set_mode(v, &v->mode);
        if (NV_FAILED(r))
            return r;
    }
    v->cfg = *req;
    v->x970 = 0;
    v->x974 = 0;
    return 0;
}
