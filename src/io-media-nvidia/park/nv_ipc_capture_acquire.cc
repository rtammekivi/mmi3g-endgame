/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: fprintf=0x0804557c _Stderr=0x08380678 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _Znaj=0x08044fdc atexit=0x08045b1c */
extern "C" int atexit(void (*f)(void));
extern "C" void *_Znaj(unsigned int n);
extern "C" int fprintf(void *f, const char *fmt, ...);
extern char _Stderr[];

extern const char nv_ptr_fmt[] __asm__("s_082b163c");
extern const char nv_ptr_file[] __asm__("s_082b165c");
extern const char s_m_pt[] __asm__("s_082b1738");
#define NV_ASSERT(c, s, l) ((c) || (fprintf(_Stderr, nv_ptr_fmt, nv_ptr_file, l, s) && --*(volatile int *)0))

struct Lock {
    int d[2];
    Lock(void *m);
    ~Lock();
};
__asm__(".set _ZN4LockC1EPv, FUN_08165640");
__asm__(".set _ZN4LockD1Ev, FUN_08165740");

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

inline void *operator new(unsigned int, void *p) { return p; }

struct NvTraceInit {
    int x0;
    int x4;
    int level;
    const int size;
    char *buf;
    NvTraceInit() : x0(1), x4(0), level(3), size(0x2000), buf((char *)_Znaj(0x2000)) {}
};

static inline nv_trace *nv_trace_get(void)
{
    if (nv_trace_guard == 0) {
        new (&nv_trace_obj) NvTraceInit;
        nv_trace_guard = 1;
        atexit(ipc_trace_tcf);
    }
    return &nv_trace_obj;
}

extern const char s_fmt_s[] __asm__("s_082b1714");
extern const char s_acquiring[] __asm__("s_082b1718");
extern const char s_dot[] __asm__("d_082b1540");

struct NvObj;
struct NvObjVt {
    int (*open)(NvObj *o, void *p);
    void *v[3];
    int (*notify)(NvObj *o, int id, int what);
};
struct NvObj {
    NvObjVt *vt;
};

struct NvSrc;
struct NvSrcVt {
    int (*open)(NvSrc *s, const char *path, int a, int b, int ipc, int x, void *cfg);
};
struct NvSrc {
    NvSrcVt *vt;
};

struct NvSink;
struct NvSinkVt {
    void *v[5];
    int (*set)(NvSink *s, int what, int on);
};
struct NvSink {
    NvSinkVt *vt;
};

template <class T> struct NvPtr {
    T *m_pT;
    T *operator->()
    {
        NV_ASSERT(m_pT, s_m_pt, 133);
        return m_pT;
    }
};

struct NvDisp;
struct NvDispVt {
    void *v[5];
    int (*v5)(NvDisp *d, int busy);
};
struct NvDisp {
    NvDispVt *vt;
};
NvDisp *nv_display_get(void) __asm__("FUN_0816cae0");

struct NvIpcCfg {
    int x[6];
};

struct NvIpcBlk {
    int x0;
    char pad[28];
    char sync[8];
    int has_a;
    int has_b;
    int pad48;
    NvObj *b;
    void *layer;
    NvSrc *a;
};

struct NvIpcSt {
    NvIpcCfg cfg;
    char mutex[8];
    NvPtr<NvSink> sink;
    int busy;
};

struct NvCapCfg {
    int x0;
    int x4;
    int x8;
    int busy;
    int x16;
    int x20;
    int x24;
    int x28;
    int x32;
    int x36[4];
    int x52;
    int x56[4];
    NvCapCfg(int b)
    {
        x52 = 0;
        x0 = 0;
        x8 = 1;
        busy = b;
        x16 = 0;
        x20 = 1;
        x24 = 0;
        x28 = 1;
        x32 = 0;
    }
};

struct NvIpcNtf {
    char pad[32];
    NvObj *obj;
    int id;
};

struct NvIpcCap {
    char pad0[120];
    int ipc;
    NvIpcBlk blk;
    NvIpcSt st;
    char padx[0x1bc - 0xe4];
    NvIpcNtf ntf;

    void Notify(int what)
    {
        NvIpcNtf *n = &ntf;
        if (n->obj && n->id != -1)
            n->obj->vt->notify(n->obj, n->id, what);
    }

    int AcquireCaptureUnit(void *in, int *res) __asm__("FUN_08110ce0");
};

int NvIpcCap:: AcquireCaptureUnit(void *in, int *res)
{
    register int z0 __asm__("r0");
    register int z1 __asm__("r0");
    Notify(3);
    *res = 0;
    nv_trace_print(nv_trace_get(), 3, s_fmt_s, s_acquiring);
    __asm__ volatile ("" : "=r" (z0));
    NvDisp *d = nv_display_get();
    d->vt->v5(d, st.busy);
    NvIpcBlk *b = &blk;
    if (!b->has_a) {
        Lock l(st.mutex);
        NvIpcCfg cc;
        NvCapCfg c(st.busy);
        b->b->vt->open(b->b, &c);
        __asm__ ("" : : "r" (z0));
        __asm__ volatile ("" : "=r" (z1));
        b->a->vt->open(b->a, s_dot, 0, 1, ipc, blk.x0, &c);
        NvSink *k = st.sink.operator->();
        k->vt->set(k, 6, st.busy != 0);
        b->has_a = 1;
        __asm__ ("" : : "r" (z1));
    }
    return 0;
}
