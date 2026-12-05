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

extern const char s_bad_zoom[] __asm__("s_082b15cc");

struct NvRect {
    int x0;
    int y0;
    int x1;
    int y1;
};

struct NvZoomMsg {
    int x0;
    int x4;
    int x8;
    int x12;
    int x16;
    int x20;
    int x24;
    int x28;
    int x32;
    int ax;
    int ay;
    int bx;
    int by;
    int x52;
    NvRect r;
};

struct NvIpcIf {
    virtual void send(NvZoomMsg *m);
};

NvIpcIf *nv_iface_get3(void) __asm__("FUN_08096760");

struct CNvmRenderManagerIpc {
    void *vt;
    void *obj;
    void *ref;
    int f14(bool full, int ax, int ay, int bx, int by, NvRect r) __asm__("FUN_0810f300");
};

int CNvmRenderManagerIpc:: f14(bool full, int ax, int ay, int bx, int by, NvRect r)
{
    if (!full && __builtin_expect(ax == bx || ay == by, 0)) {
        nv_trace_print(nv_trace_get(), 1, s_bad_zoom);
        return 0x8000000a;
    }
    NvIpcIf *o = nv_iface_get3();
    NvZoomMsg m;

    m.x0 = 0;
    m.x8 = 0;
    m.x12 = 1;
    m.x16 = 1;
    m.x24 = 1;
    m.x32 = !full;
    m.x52 = !full;
    m.x20 = full;
    m.x28 = full;
    if (!full) {
        m.bx = bx;
        m.by = by;
        m.ax = ax;
        m.ay = ay;
        int *d = &m.r.x0;
        const int *s = &r.x0;
        d[0] = s[0];
        d[1] = s[1];
        d[2] = s[2];
        d[3] = s[3];
    }
    o->send(&m);
    return 0;
}
