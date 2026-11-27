/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c _ZdaPv=0x08045984 */
extern "C" int atexit(void (*f)(void));
extern "C" void *_Znaj(unsigned int n);
extern "C" void _ZdaPv(void *p);

struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");
extern char nv_mutex_obj __asm__("d_08380ee0");

void ipc_trace_tcf(void) __asm__("FUN_08112540");
void nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");
void nv_mutex_destroy(void *m) __asm__("FUN_08165400");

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

extern const char s_bad_index[] __asm__("s_082b1b58");
extern const char s_bad_msg[] __asm__("s_082b1b90");

struct NvObj;
struct NvObjVt {
    void *v0[4];
    int (*notify)(NvObj *o, int id, int what);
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

int nv_buf_wait(NvIpcBuf *b) __asm__("FUN_08147840");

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

    int Dispatch(int id, void *in, int *res) __asm__("FUN_08112300");
    int ResetBuffers() __asm__("FUN_08112380");
    int SetBuffers() __asm__("FUN_081123c0");
    int WaitBuffer(unsigned idx) __asm__("FUN_08112400");
};

int NvIpcCap:: Dispatch(int id, void *in, int *res)
{
    int r = (this->*ntf.h[id])(in, res);
    NvIpcNtf *n = &ntf;
    if (n->obj && n->id != -1)
        n->obj->vt->notify(n->obj, n->id, 0);
    return r;
}

int NvIpcCap:: ResetBuffers()
{
    if (blk.started) {
        for (unsigned i = 0; i < bufs.count; i++)
            bufs.buf[i].val = 0;
    }
    return 0;
}

int NvIpcCap:: SetBuffers()
{
    if (blk.started) {
        for (unsigned i = 0; i < bufs.count; i++)
            bufs.buf[i].val = bufs.vals[i];
    }
    return 0;
}

int NvIpcCap:: WaitBuffer(unsigned idx)
{
    if (__builtin_expect(idx <= 3, 1)) {
        nv_buf_wait(&bufs.buf[idx]);
        return 0;
    }
    nv_trace_print(nv_trace_get(), 1, s_bad_index);
    return 0x8000000a;
}

struct CNvmRenderManagerIpc {
    void *vt;
    int x4;
    int x8;
};

extern CNvmRenderManagerIpc ipc_inst __asm__("d_08381be4");
extern char ipc_inst_guard __asm__("d_08381ba8");
void ipc_ctor1(CNvmRenderManagerIpc *p) __asm__("FUN_0810ef20");
void ipc_inst_tcf(void) __asm__("FUN_081126c0");

int ipc_get_instance(CNvmRenderManagerIpc **p) __asm__("FUN_081124c0");
int ipc_get_instance(CNvmRenderManagerIpc **p)
{
    if (!p)
        return 0x8000000e;
    if (__builtin_expect(ipc_inst_guard == 0, 0)) {
        ipc_ctor1(&ipc_inst);
        ipc_inst_guard = 1;
        atexit(ipc_inst_tcf);
    }
    *p = &ipc_inst;
    return 0;
}

void ipc_trace_tcf(void)
{
    if (nv_trace_obj.buf)
        _ZdaPv(nv_trace_obj.buf);
}

void ipc_mutex_tcf(void) __asm__("FUN_08112580");
void ipc_mutex_tcf(void)
{
    nv_mutex_destroy(&nv_mutex_obj);
}

int ipc_cb(int id, void *in, int len, int *res, int rlen, NvIpcCap *self) __asm__("FUN_081125a0");
int ipc_cb(int id, void *in, int len, int *res, int rlen, NvIpcCap *self)
{
    if (id == -1)
        return 0;
    if (in && id <= 8 && self) {
        int r = (self->*self->ntf.h[id])(in, res);
        NvIpcNtf *n = &self->ntf;
        if (n->obj && n->id != -1)
            n->obj->vt->notify(n->obj, n->id, 0);
        return r;
    }
    nv_trace_print(nv_trace_get(), 1, s_bad_msg);
    return 0;
}
