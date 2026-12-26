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

extern const char s_fmt_s[] __asm__("s_082b1714");
extern const char s_acq_layer[] __asm__("s_082b1740");
extern const char s_err_no_unit[] __asm__("s_082b1758");
extern const char s_err_reacq[] __asm__("s_082b17a0");
extern const char s_connected[] __asm__("s_082b17dc");
extern const char s_buffer[] __asm__("s_082b1818");
extern const char s_acq_wh[] __asm__("s_082b1854");
extern const char s_err_max[] __asm__("s_082b1884");
extern const char s_fail_set[] __asm__("s_082b18c4");
extern const char s_fail_acq[] __asm__("s_082b18f4");
extern const char s_fail_conn[] __asm__("s_082b191c");

void nv_trace_nop(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080acae0");
int shm_attach(long a, long b, int *x, int *y, int *z) __asm__("FUN_08147320");
int shm_get(long a, long b, int c, unsigned n, void **out) __asm__("FUN_081476c0");
int shm_cmd(long a, long b, int c, unsigned i, int off, int w, int h, int pitch, int z, int *out) __asm__("FUN_081477c0");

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

struct NvLayerBuf {
    unsigned short w;
    unsigned short h;
    int x4;
    int x8;
    int pitch;
    int x16[4];
    int off;
    int x36;
};

struct NvIpcCap;
struct NvLayer;
struct NvLayerVt {
    void *v0;
    int (*count)(NvLayer *l, unsigned *n);
    int (*buf)(NvLayer *l, unsigned i, NvLayerBuf *b);
    int (*set)(NvLayer *l, unsigned i, int a, int b, int c);
    int (*lock)(NvLayer *l);
    int (*attach)(NvLayer *l, NvIpcCap *c);
};
struct NvLayer {
    NvLayerVt *vt;
};

struct NvSurfCfg {
    int w, h, n, x;
    NvSurfCfg() : w(-1), h(-1), n(-1), x(0) {}
};

struct NvDisp;
struct NvDispVt {
    void *v[2];
    int (*config)(NvDisp *d, NvSurfCfg c);
};
struct NvDisp {
    NvDispVt *vt;
};
NvDisp *nv_display_get(void) __asm__("FUN_0816cae0");

struct NvIpcCfg {
    int x[6];
};

struct NvIpcBlk {
    char pad[32];
    char sync[8];
    int has_a;
    int has_b;
    int acquired;
    NvObj *b;
    NvLayer *layer;
    NvObj *a;
};

struct NvIpcSt {
    NvIpcCfg cfg;
    char mutex[12];
    int busy;
    int off;
    int client;
    int memory;
    int layer_on;
    int h1;
    int h2;
};

struct NvSurf {
    int x0;
    int handle;
    int x8;
    int x12;
    int x16;
};

struct NvIpcPs {
    int id;
    NvSurf *surf;
    unsigned count;
    int handle[4];
    int mode;
    int src;
    int rect[4];
    int dst;
    int pos[2];
};

struct NvIpcNtf {
    char pad[32];
    NvObj *obj;
    int id;
};

struct NvLayerReq {
    int h1;
    int h2;
    int id;
};

struct NvIpcCap {
    char pad0[116];
    int ipc;
    int pad120;
    NvIpcBlk blk;
    NvIpcSt st;
    NvIpcPs ps;
    NvLayerBuf buf[3];
    char pad1b4[8];
    NvIpcNtf ntf;

    void Notify(int what)
    {
        NvIpcNtf *n = &ntf;
        if (n->obj && n->id != -1)
            n->obj->vt->notify(n->obj, n->id, what);
    }

    int LayerAcquire(void *in, int *res) __asm__("FUN_08110fe0");
};

int NvIpcCap::LayerAcquire(void *in, int *res)
{
    NvLayerReq *req = (NvLayerReq *)in;
    Notify(9);
    *res = 0;
    nv_trace_print(nv_trace_get(), 3, s_fmt_s, s_acq_layer);
    if (!blk.has_a) {
        nv_trace_print(nv_trace_get(), 1, s_err_no_unit);
        return 0;
    }
    if (st.layer_on) {
        nv_trace_print(nv_trace_get(), 1, s_err_reacq);
        return 0;
    }
    st.h1 = req->h1;
    st.h2 = req->h2;
    ps.id = req->id;
    NvSurfCfg c;
    NvDisp *d = nv_display_get();
    c.w = st.h1;
    c.h = st.h2;
    c.n = ps.id;
    c.x = 1;
    d->vt->config(d, c);
    blk.layer->vt->attach(blk.layer, this);
    if (st.h2 > 0) {
        *res = shm_attach(st.h1, st.h2, &st.client, &st.memory, &st.off);
        if (!*res) {
            st.layer_on = 1;
            nv_trace_nop(nv_trace_get(), 3, s_connected, st.client, st.memory, st.off);
            blk.layer->vt->count(blk.layer, &ps.count);
            for (unsigned i = 0; i < ps.count; i++) {
                blk.layer->vt->buf(blk.layer, i, &buf[i]);
                nv_trace_nop(nv_trace_get(), 3, s_buffer, i, buf[i].off, buf[i].pitch, buf[i].w, buf[i].h);
            }
            nv_trace_nop(nv_trace_get(), 3, s_acq_wh, buf[0].w, buf[0].h);
            if (ps.count > 4)
                nv_trace_print(nv_trace_get(), 1, s_err_max);
            *res = shm_get(st.h1, st.h2, ps.id, ps.count, (void **)&ps.surf);
            if (!*res) {
                for (unsigned j = 0; j < ps.count; j++) {
                    *res = shm_cmd(st.h1, st.h2, ps.id, j, buf[j].off, buf[0].w, buf[0].h, buf[j].pitch, 0, &ps.handle[j]);
                    if (*res) {
                        nv_trace_print(nv_trace_get(), 1, s_fail_set);
                        break;
                    }
                    ps.surf[j].handle = ps.handle[j];
                    blk.layer->vt->set(blk.layer, j, st.client, st.memory, ps.surf[j].x8);
                }
            } else {
                nv_trace_print(nv_trace_get(), 1, s_fail_acq);
            }
        } else {
            nv_trace_print(nv_trace_get(), 1, s_fail_conn);
        }
    }
    blk.acquired = 1;
    return 0;
}
