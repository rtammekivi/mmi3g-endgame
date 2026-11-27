/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c */
extern "C" int atexit(void (*f)(void));
extern "C" void *_Znaj(unsigned int n);

struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");

void ipc_trace_tcf(void) __asm__("FUN_08112540");
void nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");

static inline nv_trace *nv_trace_get(void)
{
    if (nv_trace_guard == 0) {
        nv_trace *t = &nv_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        nv_trace_guard = 1;
        atexit(ipc_trace_tcf);
    }
    return &nv_trace_obj;
}

extern const char s_ipc_name[] __asm__("s_082b1708");
extern const char s_fmt_s[] __asm__("s_082b1714");
extern const char s_source_count[] __asm__("s_082b19e8");

struct NvObj;
struct NvObjVt {
    void *v0;
    int (*start)(NvObj *o);
    int (*stop)(NvObj *o);
    void *v3;
    int (*notify)(NvObj *o, int id, int what);

};
struct NvObj {
    NvObjVt *vt;
};

struct NvLayer;
struct NvLayerVt {
    void *v[4];
    int (*lock)(NvLayer *l);
    int (*enable)(NvLayer *l, int on);
};
struct NvLayer {
    NvLayerVt *vt;
};

struct NvDisp;
struct NvDispVt {
    void *v[3];
    int (*v3)(NvDisp *d);
    void *v4[2];
    int (*v6)(NvDisp *d);
    int (*v7)(NvDisp *d);
    int (*v8)(NvDisp *d);
};
struct NvDisp {
    NvDispVt *vt;
};
NvDisp *nv_display_get(void) __asm__("FUN_0816cae0");

struct Lock {
    int d[2];
};
void lock_ctor(Lock *l, void *m) __asm__("FUN_08165640");
void lock_dtor(Lock *l) __asm__("FUN_08165740");

struct NvIpcCfg {
    int x[6];
};

struct NvIpcBlk {
    char pad[32];
    char sync[8];
    int has_a;
    int has_b;
    int pad48;
    NvObj *b;
    NvLayer *layer;
    NvObj *a;
};

struct NvIpcSt {
    NvIpcCfg cfg;
    char mutex[12];
    int busy;
    int pad40[3];
    int layer_on;
    long h1;
    long h2;
};

struct NvRect {
    int x, y, w, h;
};

struct NvPoint {
    int x, y;
};

struct NvIpcPs {
    int id;
    int pad4[6];
    int mode;
    int src;
    NvRect rect;
    int dst;
    NvPoint pos;
};

struct NvIpcCap;
struct NvInRect {
    long x, y, w, h;
};

struct NvInPoint {
    long x, y;
};

struct NvIpcIn {
    int x0, x4;
    int mode;
    int src;
    NvInRect rect;
    int dst;
    NvInPoint pos;
};
typedef int (NvIpcCap::*NvIpcHandler)(void *in, int *res);

struct NvIpcNtf {
    char pad[32];
    NvObj *obj;
    int id;
    NvIpcHandler t1[3];
};

struct NvIpcCap {
    char pad0[116];
    int ipc;
    int pad120;
    NvIpcBlk blk;
    NvIpcSt st;
    NvIpcPs ps;
    char pad316[128];
    NvIpcNtf ntf;
    NvIpcHandler t2[6];

    void Notify(int what)
    {
        NvIpcNtf *n = &ntf;
        if (n->obj && n->id != -1)
            n->obj->vt->notify(n->obj, n->id, what);
    }

    int Init() __asm__("FUN_081109c0");
    int Close() __asm__("FUN_08110ac0");
    int SetConfig(NvIpcCfg *c) __asm__("FUN_08110be0");
    void Log(const char *s) __asm__("FUN_08110c40");
    int AcquireCaptureUnit(void *in, int *res) __asm__("FUN_08110ce0");
    int ReleaseCaptureUnit(void *in, int *res) __asm__("FUN_08111880");
    int GetSourceCount(void *in, int *res) __asm__("FUN_08111a80");
    int CaptureEnable(void *in, int *res) __asm__("FUN_08111b20");
    int CaptureDisable(void *in, int *res) __asm__("FUN_08111d40");
    int H2c(void *in, int *res) __asm__("FUN_08111f20");
    int H2d(void *in, int *res) __asm__("FUN_081121c0");
    int LayerAcquire(void *in, int *res) __asm__("FUN_08110fe0");
    int LayerRelease(void *in, int *res) __asm__("FUN_08111640");
    int SetParams(NvIpcIn *p) __asm__("FUN_08111e40");
};
extern const char s_releasing_layer[] __asm__("s_082b1950");
extern const char s_layer_release_fmt[] __asm__("s_082b1968");
extern const char s_layer_disconnect[] __asm__("s_082b19a4");
extern const char s_releasing_unit[] __asm__("s_082b19c8");
extern const char s_enabling[] __asm__("s_082b1a0c");
extern const char s_enable_fmt[] __asm__("s_082b1a24");
extern const char s_err_no_unit[] __asm__("s_082b1a3c");
extern const char s_err_no_layer[] __asm__("s_082b1a8c");
extern const char s_disabling[] __asm__("s_082b1ac8");

void nv_trace_nop(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080acae0");
int ipc_layer_release(long h1, long h2, int id) __asm__("FUN_08147760");
int ipc_layer_disconnect(long h1, long h2) __asm__("FUN_08147580");

struct NvIpcLayerReq {
    int dev;
    int disp;
    int layer;
};

int NvIpcCap:: LayerRelease(void *in, int *res)
{
    NvIpcLayerReq *req = (NvIpcLayerReq *)in;
    Notify(10);
    *res = 0;
    nv_trace_print(nv_trace_get(), 3, s_fmt_s, s_releasing_layer);
    nv_trace_nop(nv_trace_get(), 3, s_layer_release_fmt, req->dev, req->disp, req->layer);
    NvIpcBlk *b = &blk;
    if (b->has_b) {
        b->b->vt->stop(b->b);
        b->has_b = 0;
    }
    NvIpcSt *s = &st;
    if (s->layer_on) {
        s->layer_on = 0;
        nv_trace_nop(nv_trace_get(), 3, s_layer_disconnect);
        b->layer->vt->lock(b->layer);
        *res = ipc_layer_release(s->h1, s->h2, ps.id);
        *res = ipc_layer_disconnect(s->h1, s->h2);
        b->layer->vt->enable(b->layer, 0);
    }
    NvDisp *d = nv_display_get();
    d->vt->v3(d);
    d->vt->v8(d);
    return 0;
}

int NvIpcCap:: ReleaseCaptureUnit(void *in, int *res)
{
    Notify(4);
    *res = 0;
    nv_trace_print(nv_trace_get(), 3, s_fmt_s, s_releasing_unit);
    NvIpcBlk *b = &blk;
    if (b->has_b) {
        b->b->vt->stop(b->b);
        b->has_b = 0;
    }
    if (b->has_a) {
        b->a->vt->start(b->a);
        b->has_a = 0;
    }
    NvIpcSt *s = &st;
    if (s->layer_on) {
        s->layer_on = 0;
        nv_trace_nop(nv_trace_get(), 3, s_layer_disconnect);
        b->layer->vt->lock(b->layer);
        *res = ipc_layer_release(s->h1, s->h2, ps.id);
        *res = ipc_layer_disconnect(s->h1, s->h2);
        b->layer->vt->enable(b->layer, 0);
    }
    NvDisp *d = nv_display_get();
    d->vt->v8(d);
    d->vt->v6(d);
    return 0;
}

int NvIpcCap:: GetSourceCount(void *in, int *res)
{

    res[0] = 0;
    nv_trace_nop(nv_trace_get(), 3, s_source_count);
    res[1] = 2;
    return 0;
}

int NvIpcCap:: CaptureEnable(void *in, int *res)
{
    Notify(5);
    *res = 0;
    nv_trace_print(nv_trace_get(), 3, s_fmt_s, s_enabling);
    nv_trace_nop(nv_trace_get(), 3, s_enable_fmt);
    NvIpcBlk *b = &blk;
    if (!b->has_a) {
        nv_trace_print(nv_trace_get(), 1, s_err_no_unit);
        return 0;
    }
    if (!st.layer_on) {
        nv_trace_print(nv_trace_get(), 1, s_err_no_layer);
        return 0;
    }
    if (!b->has_b) {
        b->b->vt->start(b->b);
        b->has_b = 1;
    }
    NvDisp *d = nv_display_get();
    d->vt->v7(d);
    return 0;
}

int NvIpcCap:: CaptureDisable(void *in, int *res)
{
    Notify(6);
    *res = 0;
    nv_trace_print(nv_trace_get(), 3, s_fmt_s, s_disabling);
    NvIpcBlk *b = &blk;
    if (b->has_b) {
        b->b->vt->stop(b->b);
        b->has_b = 0;
    }
    NvDisp *d = nv_display_get();
    d->vt->v8(d);
    return 0;
}

int NvIpcCap:: SetParams(NvIpcIn *p)
{
    int changed = 0;
    if (p->mode != ps.mode) {
        ps.mode = p->mode;
        changed = 1;
    }
    if (!st.busy) {
        if (p->src != ps.src || p->dst != ps.dst) {
            ps.src = p->src;
            changed = 1;
            ps.dst = p->dst;
        }
        if (!p->src) {
            if (p->rect.x != ps.rect.x || p->rect.y != ps.rect.y || p->rect.w != ps.rect.w || p->rect.h != ps.rect.h) {
                changed = 1;
                ps.rect.x = p->rect.x;
                ps.rect.y = p->rect.y;
                ps.rect.w = p->rect.w;
                ps.rect.h = p->rect.h;
            }
        }
        if (!p->dst) {
            if (p->pos.x != ps.pos.x || p->pos.y != ps.pos.y) {
                ps.pos.x = p->pos.x;
                ps.pos.y = p->pos.y;
                changed = 1;
            }
        }
    }
    return changed;
}
