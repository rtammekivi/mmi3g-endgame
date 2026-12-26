/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -lsda=_ZN17CNvVideoIpcThreadC2ERK13NvVideoIpcCfg=d_0837c2b6,_ZN17CNvVideoIpcThreadC1ERK13NvVideoIpcCfg=d_0837c2c8 */
/* asmtree-syms: fprintf=0x0804557c _Stderr=0x08380678 memcpy=0x0804524c _Znaj=0x08044fdc _ZdaPv=0x08045984 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
extern const char ptr_expr[] __asm__("s_082b1634");
extern const char ptr_fmt[] __asm__("s_082b163c");
extern const char ptr_file[] __asm__("s_082b165c");
extern "C" int fprintf(void *f, const char *fmt, ...);
extern "C" void *memcpy(void *d, const void *s, unsigned int n);
extern char _Stderr[];

#define NV_ASSERT(c, s, l) ((c) || (fprintf(_Stderr, ptr_fmt, ptr_file, l, s) && --*(volatile int *)0))

extern const char s_thread_name[] __asm__("s_082b160c");
extern const char s_prof_name[] __asm__("s_082b1620");
extern const char s_wait[] __asm__("s_082b1674");
extern const char s_created[] __asm__("s_082b1684");
extern const char s_destroyed[] __asm__("s_082b168c");
extern const char s_cap_acquire[] __asm__("s_082b1698");
extern const char s_cap_release[] __asm__("s_082b16ac");
extern const char s_video_enable[] __asm__("s_082b16c0");
extern const char s_video_disable[] __asm__("s_082b16cc");
extern const char s_video_select[] __asm__("s_082b16dc");
extern const char s_layer_acquire[] __asm__("s_082b16e8");
extern const char s_layer_release[] __asm__("s_082b16f8");

static inline bool NV_SUCCEEDED(int r) { return r >= 0; }

int NvThreadPriority(int p) throw();

struct CNvThread {
    CNvThread(const char *name, int prio, int x);
    virtual ~CNvThread();
    virtual void Start(int x);
    virtual void Stop();
    virtual void t4(), t5(), t6(), t7(), t8(), t9(), t10(), t11(), t12();
    virtual int IsStopped();
    char d[60];
};

template <class T> struct CNvQueue {
    CNvQueue(int n);
    ~CNvQueue();
    int d[12];
};

struct NvVideoIpcPacket;

template <class T, int N> struct CNvWorkerThread : CNvThread {
    CNvWorkerThread(const char *name, int prio) : CNvThread(name, prio, 1), queue(N) {}
    CNvQueue<T> queue;
    void StartThread() { Start(0); }
};

struct CNvMutex {
    CNvMutex();
    ~CNvMutex();
    int d[2];
};

struct CNvEvent {
    CNvEvent(int a, int b);
    ~CNvEvent();
    int d[2];
};

struct NvRef {
    virtual void r0();
    virtual int Release();
};

template <class T> struct NvRefPtr {
    T *m_pT;
    NvRefPtr() : m_pT(0) {}
    ~NvRefPtr()
    {
        T *t = m_pT;
        if (t) {
            m_pT = 0;
            t->Release();
        }
    }
    T **operator&()
    {
        NV_ASSERT(!m_pT, ptr_expr, 106);
        return &m_pT;
    }
};

struct NvBuf {
    char *p;
    ~NvBuf()
    {
        delete[] p;
        p = 0;
    }
    void set(char *n)
    {
        if (n != p) {
            if (p)
                delete[] p;
            p = n;
        }
    }
};

struct NvVideoIpcCfg {
    int a;
    int b;
    float c;
    float d;
    int e;
    int f;
    int size;
    NvBuf buf;
    int g;
    void Copy(const NvVideoIpcCfg &o)
    {
        a = o.a;
        b = o.b;
        c = o.c;
        d = o.d;
        e = o.e;
        f = o.f;
        size = o.size;
        g = o.g;
        buf.p = 0;
        if (size) {
            buf.set(new char[size]);
            memcpy(buf.p, o.buf.p, size);
        }
    }
    NvVideoIpcCfg(const NvVideoIpcCfg &o)
    {
        Copy(o);
    }
};

struct NvVideoFmt {
    int w;
    int h;
    float fps;
    float aspect;
    int x10;
    int x14;
    NvVideoFmt() : w(720), h(480), fps(30.0f), aspect(16.0f / 9.0f), x10(0), x14(0) {}
};

struct NvTracer {
    virtual int Create(const char *name, int *ctx);
    virtual int End(int ctx);
    virtual int SetCount(int ctx, int n);
    virtual int SetName(int ctx, int i, const char *name);
    virtual int Enable(int ctx, int on);
};

NvTracer *nv_profiler() __asm__("FUN_080bde80");

struct NvTraceCfg {
    int pad[8];
    NvTracer *tracer;
    int ctx;
    NvTraceCfg() : tracer(nv_profiler()), ctx(-1) {}
};

struct NvIf1;
struct NvIf2 {
    virtual int Attach(int x);
};
struct NvIf3;
NvIf1 *nv_iface_get1(void) __asm__("FUN_08096720");
NvIf2 *nv_iface_get2(void) __asm__("FUN_08096740");
NvIf3 *nv_iface_get3(void) __asm__("FUN_08096760");
int nv_obj_b_create(NvRef **out, void *arg) __asm__("FUN_0816ffc0");

struct NvVideoIpcBase {
    virtual void p0() = 0;
    virtual void p1() = 0;
    virtual void p2() = 0;
    virtual ~NvVideoIpcBase() {}
};

struct CNvVideoIpcThread : NvVideoIpcBase, private CNvWorkerThread<NvVideoIpcPacket, 32> {
    CNvVideoIpcThread(const NvVideoIpcCfg &cfg);
    virtual void p0();
    virtual void p1();
    virtual void p2();
    virtual ~CNvVideoIpcThread();
    virtual void key();
    int x74;
    NvVideoIpcCfg m_cfg;
    CNvEvent m_event;
    int m_a4;
    int m_a8;
    int m_ac;
    NvIf3 *m_if3;
    NvIf2 *m_if2;
    NvIf1 *m_if1;
    NvVideoFmt m_fmt;
    CNvMutex m_mutex;
    NvRefPtr<NvRef> m_sink;
    int m_e0;
    int m_e4, m_e8, m_ec, m_f0, m_f4, m_f8;
    int m_fc;
    int m_100;
    int m_104;
    int m_108[4];
    int m_118;
    int m_11c;
    struct NvRect { int x, y, w, h; } m_rect;
    int m_130;
    struct NvPoint { int x, y; } m_pos;
    char m_13c[0x80];
    NvTraceCfg m_trace;
    char m_1e4[0x48];
};

__asm__(".set _Z16NvThreadPriorityi, FUN_080a2900");
__asm__(".set _ZN9CNvThreadC2EPKcii, FUN_08166c80");
__asm__(".set _ZN9CNvThreadD2Ev, FUN_08167780");
__asm__(".set _ZN8CNvQueueI16NvVideoIpcPacketEC1Ei, FUN_08112820");
__asm__(".set _ZN8CNvQueueI16NvVideoIpcPacketED1Ev, FUN_081129a0");
__asm__(".set _ZN8CNvEventC1Eii, FUN_081658c0");
__asm__(".set _ZN8CNvEventD1Ev, FUN_081659a0");
__asm__(".set _ZN8CNvMutexC1Ev, FUN_08165320");
__asm__(".set _ZN8CNvMutexD1Ev, FUN_08165400");
__asm__(".set _ZTV15CNvWorkerThreadI16NvVideoIpcPacketLi32EE, 0x082b1c50");
__asm__(".set _ZTV14NvVideoIpcBase, 0x082b1c94");
__asm__(".set _ZTV17CNvVideoIpcThread, 0x082b138c");
__asm__(".global FUN_0810f420\n.set FUN_0810f420, _ZN17CNvVideoIpcThreadC2ERK13NvVideoIpcCfg\n"
        ".global FUN_0810fa40\n.set FUN_0810fa40, _ZN17CNvVideoIpcThreadC1ERK13NvVideoIpcCfg");

CNvVideoIpcThread::CNvVideoIpcThread(const NvVideoIpcCfg &cfg)
    : CNvWorkerThread<NvVideoIpcPacket, 32>(s_thread_name, NvThreadPriority(47)), m_cfg(cfg), m_event(0, 0),
      m_a4(0), m_a8(0), m_e0(1), m_e4(0), m_e8(0), m_ec(0), m_f0(0), m_f4(0),
      m_f8(0), m_fc(0), m_104(4), m_118(0), m_11c(1), m_130(1)
{
    __builtin_memset(&m_rect, 0, sizeof(m_rect));
    __builtin_memset(&m_pos, 0, sizeof(m_pos));
    if (m_trace.tracer && NV_SUCCEEDED(m_trace.tracer->Create(s_prof_name, &m_trace.ctx))) {
        m_trace.tracer->SetCount(m_trace.ctx, 11);
        m_trace.tracer->SetName(m_trace.ctx, 0, s_wait);
        m_trace.tracer->SetName(m_trace.ctx, 1, s_created);
        m_trace.tracer->SetName(m_trace.ctx, 2, s_destroyed);
        m_trace.tracer->SetName(m_trace.ctx, 3, s_cap_acquire);
        m_trace.tracer->SetName(m_trace.ctx, 4, s_cap_release);
        m_trace.tracer->SetName(m_trace.ctx, 5, s_video_enable);
        m_trace.tracer->SetName(m_trace.ctx, 6, s_video_disable);
        m_trace.tracer->SetName(m_trace.ctx, 7, s_video_select);
        m_trace.tracer->SetName(m_trace.ctx, 8, s_video_select);
        m_trace.tracer->SetName(m_trace.ctx, 9, s_layer_acquire);
        m_trace.tracer->SetName(m_trace.ctx, 10, s_layer_release);
        m_trace.tracer->Enable(m_trace.ctx, 1);
    }
    m_if1 = nv_iface_get1();
    m_if3 = nv_iface_get3();
    m_if2 = nv_iface_get2();
    m_if2->Attach(m_cfg.g);
    nv_obj_b_create(&m_sink, 0);
    StartThread();
}
