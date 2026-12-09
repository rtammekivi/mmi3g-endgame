/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c fprintf=0x0804557c */
extern "C" int atexit(void (*f)(void));
extern "C" void *_Znaj(unsigned int n);
extern "C" int fprintf(void *f, const char *fmt, ...);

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
    if (__builtin_expect(nv_trace_guard == 0, 0)) {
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

extern const char s_pal[] __asm__("s_082b1ae4");
extern const char s_ntsc[] __asm__("s_082b1ae8");
extern const char s_switch_fmt[] __asm__("s_082b1af0");
extern const char s_m_pt[] __asm__("s_082b1738");
extern const char s_assert[] __asm__("s_082b163c");
extern const char s_nvptr_h[] __asm__("s_082b165c");

#define NV_STDERR ((void *)0x08380678)

template <class T> struct NvPtr {
    T *m_pT;
    T *operator->()
    {
        (m_pT) || (fprintf(NV_STDERR, s_assert, s_nvptr_h, 0x85, s_m_pt) && --*(volatile int *)0);
        return m_pT;
    }
};

struct NvIpcCapCfg {
    int x0;
    int pal;
    int changed;
    int src;
    long x16;
    int x20;
    int x24;
    int x28;
    int x32;
    int x36;
    int x40;
    int x44;
    int x48;
    int x52;
    int x56;
    int x60;
    int x64;
    int x68;
};

struct NvObj;
struct NvObjVt {
    int (*configure)(NvObj *o, NvIpcCapCfg *c);
    int (*start)(NvObj *o);
    int (*stop)(NvObj *o);
    void *v3;
    int (*notify)(NvObj *o, int id, int what);
};
struct NvObj {
    NvObjVt *vt;
};

struct NvDev;
struct NvDevVt {
    void *v[5];
    int (*set)(NvDev *d, int what, int on, int src);
};
struct NvDev {
    NvDevVt *vt;
};

struct NvDisp;
struct NvDispVt {
    void *v[10];
    int (*source)(NvDisp *d, int src);
};
struct NvDisp {
    NvDispVt *vt;
};
NvDisp *nv_display_get(void) __asm__("FUN_0816cae0");

struct NvIpcBlk {
    char pad[32];
    char sync[8];
    int has_a;
    int has_b;
    int started;
    NvObj *b;
    int pad56;
    NvObj *a;
};

struct NvIpcSt {
    int cfg[6];
    int mutex[2];
    NvPtr<NvDev> dev;
    int busy;
};

struct NvIpcCap;
typedef int (NvIpcCap::*NvIpcHandler)(void *in, int *res);

struct NvIpcNtf {
    char pad[32];
    NvObj *obj;
    int id;
    NvIpcHandler h[9];
};

struct NvIpcIn {
    int x0, src, format, x12, x16, x20, x24, x28, x32, x36, x40;
};

struct NvIpcCap {
    void *vt;
    char pad4[112];
    int ipc;
    int pad120;
    NvIpcBlk blk;
    NvIpcSt st;
    char pad228[216];
    NvIpcNtf ntf;

    int SetParams(NvIpcIn *p) __asm__("FUN_08111e40");
    int SwitchSource(void *in, int *res) __asm__("FUN_08111f20");
};

int NvIpcCap:: SwitchSource(void *in_, int *res)
{
    NvIpcIn *in = (NvIpcIn *)in_;
    NvIpcNtf *n = &ntf;
    if (n->obj && n->id != -1)
        n->obj->vt->notify(n->obj, n->id, 7);
    *res = 0;
    bool changed = st.busy != in->src;
    int r = SetParams(in);
    if (!changed && !r)
        return 0;
    NvIpcBlk *b = &blk;
    if (b->has_b && changed)
        b->b->vt->stop(b->b);
    st.busy = in->src;
    nv_trace_print(nv_trace_get(), 3, s_switch_fmt, st.busy, in->format == 2 ? s_pal : s_ntsc);
    st.dev->vt->set(st.dev.m_pT, 6, st.busy != 0, st.busy);
    NvDisp *d = nv_display_get();
    d->vt->source(d, st.busy);
    NvIpcCapCfg c;
    register int off __asm__("r3") = 0;
    if ((st.busy == 0)) {
        c.pal = in->format == 2;
        off = 1;
    }
    c.x0 = off;
    __asm__ volatile ("" : : "r" (off));
    c.src = st.busy;
    c.changed = changed;
    c.x20 = 1;
    c.x16 = off;
    c.x24 = off;
    c.x28 = 1;
    c.x32 = 0;
    c.x52 = 0;
    c.x0 = st.busy == 0;
    if (in->x12 == 0 && c.x0 > 0) {
        c.x48 = in->x28;
        c.x20 = st.busy;
        c.x36 = in->x16;
        c.x40 = in->x20;
        c.x44 = in->x24;
        c.x32 = 1;
    }
    if (in->x32 == 0 && st.busy == 0) {
        c.x64 = in->x36;
        c.x52 = 1;
        { int z_; __asm__ volatile ("" : "=z" (z_)); }
        c.x56 = 0;
        c.x60 = 0;
        c.x28 = 0;
        c.x68 = in->x40;
    }
    b->b->vt->configure(b->b, &c);
    if (b->has_b && changed)
        b->b->vt->start(b->b);
    return 0;
}
