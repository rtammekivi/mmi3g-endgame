/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _Znaj=0x08044fdc _Znwj=0x08045c60 _ZdlPv=0x08045420 atexit=0x08045b1c */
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
void nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");
void nv_ipc_trace_tcf(void) __asm__("FUN_08112540");

struct nv_place {
};
inline void *operator new(unsigned int, void *p, nv_place) { return p; }

struct NvTraceInit {
    int x0;
    int x4;
    int level;
    const int size;
    char *buf;
    NvTraceInit() : x0(1), x4(0), level(3), size(0x2000), buf(new char[0x2000]) {}
};

static inline nv_trace *nv_trace_get(void)
{
    if (nv_trace_guard == 0) {
        new (&nv_trace_obj, nv_place()) NvTraceInit;
        nv_trace_guard = 1;
        atexit(nv_ipc_trace_tcf);
    }
    return &nv_trace_obj;
}
extern const char s_ipc_exists[] __asm__("s_082b1598");

struct CNvVideoIpcThread {
    CNvVideoIpcThread(int a);
    char pad[0x22c];
};
__asm__(".set _ZN17CNvVideoIpcThreadC1Ei, FUN_0810fa40");

struct INvRunnable {
    virtual int Start();
};
INvRunnable *nv_ipc_runnable(void) __asm__("FUN_0816cae0");

struct CNvVideoIpc {
    void *vt;
    CNvVideoIpcThread *thread;
    INvRunnable *run;
    int Create(int a);
};

int CNvVideoIpc::Create(int a)
{
    if (__builtin_expect(thread != 0, 0)) {
        nv_trace_print(nv_trace_get(), 1, s_ipc_exists);
        return 0x8000000a;
    }
    thread = new CNvVideoIpcThread(a);
    run = nv_ipc_runnable();
    run->Start();
    return 0;
}
__asm__(".global FUN_0810efa0\n.set FUN_0810efa0, _ZN11CNvVideoIpc6CreateEi");
