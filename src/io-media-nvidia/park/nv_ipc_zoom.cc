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
void nv_trace_nop(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080acae0");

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

extern const char s_zoom[] __asm__("s_082b1b1c");
extern const char s_zoom_fmt[] __asm__("s_082b1b2c");

struct NvObj;
struct NvObjVt {
    void *v0[4];
    int (*notify)(NvObj *o, int id, int what);
    void *v5[10];
    int (*zoom)(NvObj *o, int a, int b, int c, float x, float y, float r);
};
struct NvObj {
    NvObjVt *vt;
};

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

struct NvIpcBuf {
    int x0;
    int val;
    int x8;
    int sem[2];
};

struct NvIpcBufs {
    int x0;
    NvIpcBuf *buf;
    unsigned count;
    int vals[4];
};

struct NvIpcCap;
typedef int (NvIpcCap::*NvIpcHandler)(void *in, int *res);

struct NvIpcNtf {
    char pad[32];
    NvObj *obj;
    int id;
    NvIpcHandler h[9];
};

struct NvIpcZoom {
    int x0;
    int option;
    float ratio;
};

struct NvIpcCap {
    void *vt;
    char pad4[112];
    int ipc;
    int pad120;
    NvIpcBlk blk;
    char pad188[64];
    NvIpcBufs bufs;
    char pad280[164];
    NvIpcNtf ntf;

    int Zoom(void *in, int *res) __asm__("FUN_081121c0");
};

int NvIpcCap:: Zoom(void *in, int *res)
{
    NvIpcNtf *n = &ntf;
    if (n->obj && n->id != -1)
        n->obj->vt->notify(n->obj, n->id, 8);
    *res = 0;
    nv_trace_nop(nv_trace_get(), 3, s_zoom);
    NvIpcZoom *z = (NvIpcZoom *)in;
    int option = z->option;
    float ratio = z->ratio;
    nv_trace_nop(nv_trace_get(), 3, s_zoom_fmt, option, (double)ratio);
    blk.a->vt->zoom(blk.a, 0, 0, 0, 0.0f, 0.0f, ratio);
    return 0;
}
