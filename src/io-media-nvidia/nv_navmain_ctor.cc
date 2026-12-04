/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZdlPv=0x08045420 */
__asm__(".set _ZTV5CMain, 0x082bb4e0");
__asm__(".set _ZTV5IMain, 0x082bb73c");
__asm__(".set _ZTV5CBase, 0x082bb724");
__asm__(".set _ZTVN12CNvParseFile9ICallbackE, 0x082a8c24");
__asm__(".set _ZTV11CControlCmd, 0x082bb684");
__asm__(".set _ZTV7INavCmd, 0x082bb69c");
__asm__(".set _ZTV18CControlCmdDecoder, 0x082bb684");
__asm__(".set _ZTV14CNavCmdDecoder, 0x082bb69c");
__asm__(".set _ZTV8CControl, 0x082bbc3c");
__asm__(".set _ZTVN12INvDvdNavHal9ICallbackE, 0x082bb7a0");
__asm__(".set _ZTV16CHalEventDecoder, 0x082bb990");
__asm__(".set _ZTV16CHalEventEncoder, 0x082bb9cc");
__asm__(".set _ZTVN13CBuffersFixed9ICallbackE, 0x082ab9c8");
__asm__(".set _ZTV13CBuffersFixed, 0x082b0b08");
__asm__(".set _ZTV5CPres, 0x082bb924");
__asm__(".set _ZTV5CSprm, 0x082c0aac");
__asm__(".set _ZTV5CGprm, 0x082bb66c");
__asm__(".set _ZTV6CState, 0x082bb654");
__asm__(".set _ZN9CNvThreadD2Ev, FUN_08167780");
__asm__(".set _ZN8CNvMutexD1Ev, FUN_08165400");
__asm__(".set _ZN8CNvTimerD1Ev, FUN_081661c0");
__asm__(".set _ZN8CNvTimerD2Ev, FUN_08165fe0");
__asm__(".set _ZN8CBuffersD2Ev, FUN_08105f40");
__asm__(".set _ZN5CDataD1Ev, FUN_081fcf00");
__asm__(".set _ZN7CStreamD1Ev, FUN_08182a40");
__asm__(".set _ZN8gh_QueueI6gh_E16ED1Ev, FUN_081fbc40");
__asm__(".set _ZN8gh_QueueI5gh_E8ED1Ev, FUN_081fbf20");
__asm__(".set _ZN8gh_QueueI6gh_E40ED1Ev, FUN_081fc200");
__asm__(".set _ZN8gh_QueueI6gh_E90ED1Ev, FUN_081fc560");
__asm__(".set _ZN8gh_QueueI6gh_P04ED1Ev, FUN_081fc6e0");
__asm__(".set _ZN8gh_QueueI6gh_P08ED1Ev, FUN_081fc820");

__asm__(".set _ZN9CNvThreadC2EPKcii, FUN_08166c80");
__asm__(".set _ZN9CNvThread6CreateEi, FUN_08167fa0");
__asm__(".set _Z16NvThreadPriorityi, FUN_080a2900");
__asm__(".set _ZN8CControlC1EPv, FUN_0820c7a0");
__asm__(".set _ZN5CDataC1EPv, FUN_081feaa0");
__asm__(".set _ZN5CPresC1EPv, FUN_08207140");
__asm__(".set _ZN6CStateC1EPv, FUN_08205760");
__asm__(".set _ZN7CStreamC1EiPN12CNvParseFile9ICallbackEi, FUN_081828c0");
__asm__(".set _ZN8gh_QueueI6gh_E16EC1Ej, FUN_081fbaa0");
__asm__(".set _ZN8gh_QueueI5gh_E8EC1Ej, FUN_081fbd80");
__asm__(".set _ZN8gh_QueueI6gh_E40EC1Ej, FUN_081fc060");
__asm__(".set _ZN8gh_QueueI6gh_E90EC1Ej, FUN_081fc340");
__asm__(".global FUN_081f81a0\n.set FUN_081f81a0, _ZN5CMainC2EPvii\n"
        ".global FUN_081f8940\n.set FUN_081f8940, _ZN5CMainC1EPvii");

extern const char s_main[] __asm__("s_082bb5a8");
extern const char s_thread[] __asm__("s_082bb5b4");
extern const char s_hal[] __asm__("s_082bb5c8");
extern const char s_nav[] __asm__("s_082bb5d8");
extern const char s_control[] __asm__("s_082bb5e8");
extern const char s_uop[] __asm__("s_082bb5fc");
extern const char s_wait[] __asm__("s_082bb60c");

int NvThreadPriority(int p) throw();

struct INvProfiler {
    virtual int Create(const char *name, int *id);
    virtual int Destroy(int id);
    virtual int SetCount(int id, int n);
    virtual int SetName(int id, int i, const char *name);
    virtual int Enable(int id, int on);
};

INvProfiler *nv_profiler() __asm__("FUN_080bde80");

static inline bool NV_SUCCEEDED(int r) { return r >= 0; }

#define V2(a) virtual void a##0(); virtual void a##1();
#define V4(a) V2(a##0) V2(a##1)
#define V8(a) V4(a##0) V4(a##1)
#define V16(a) V8(a##0) V8(a##1)
#define V32(a) V16(a##0) V16(a##1)

struct CNvMutex {
    ~CNvMutex();
    int d[2];
};

struct CNvTimer {
    virtual ~CNvTimer();
    virtual void t0();
    int d[11];
};

struct CBase {
    virtual void b0();
    virtual void b1();
    virtual ~CBase() {}
    int c4;
};

struct CNvThread {
    CNvThread(const char *name, int prio, int x);
    virtual ~CNvThread();
    virtual void Create(int x);
    virtual void Stop();
    virtual void t0(), t1(), t2(), t3(), t4(), t5(), t6(), t7(), t8(), t9(), t10();
    char pad[0x3c];
};

struct IMain {
    virtual void m0();
    virtual ~IMain() {}
    V16(ma) V4(mb) virtual void mc();
};

struct CNvParseFile {
    struct ICallback {
        virtual void c0();
        virtual ~ICallback() {}
    };
};

struct CBuffers {
    virtual ~CBuffers();
    char pad[0x50];
};

struct CBuffersFixed : CBuffers {
    struct ICallback {
        virtual ~ICallback() {}
        virtual int Notify();
    };
    virtual void FixedKey();
};

template <class T> struct gh_Queue {
    gh_Queue(unsigned n);
    ~gh_Queue();
    int d[12];
};
struct gh_E16;
struct gh_E8;
struct gh_E40;
struct gh_E90;
struct gh_P04;
struct gh_P08;

struct CControlCmd {
    virtual void k0();
    virtual ~CControlCmd() {}
    virtual void k1();
};

struct CControlCmdDecoder : CControlCmd {
};

struct INavCmd {
    virtual void n0();
    virtual ~INavCmd() {}
    V16(na) V8(nb) V4(nc) virtual void nd();
};

struct CNavCmdDecoder : INavCmd {
    virtual void n1();
};

struct CControl : CControlCmdDecoder, CNavCmdDecoder, CBase, CNvTimer {
    CControl(void *o);
    V32(ca)
    char pad[0xe4 - 0x40];
};

struct CData {
    CData(void *o);
    virtual ~CData();
    char pad[0x15f4c - 4];
};

struct INvDvdNavHal {
    struct ICallback {
        virtual void h0();
        virtual ~ICallback() {}
        V8(ha) virtual void hb();
    };
};

struct CHalEventDecoder : INvDvdNavHal::ICallback, CBase {
    virtual void d0();
};

struct CHalEventEncoder : INvDvdNavHal::ICallback, CBase {
    virtual void e0();
};

struct CPres : CHalEventDecoder, CBuffersFixed::ICallback {
    CPres(void *o);
    virtual void p0();
    CHalEventEncoder enc;
    char pad1c[88 - 28];
    CNvMutex mutex;
    char pad60[0x2a4 - 96];
    gh_Queue<gh_P04> q04;
    gh_Queue<gh_P08> q08;
    char pad304[0x398 - 0x304];
    CBuffersFixed bufs;
    char pad3ec[0x3f8 - 0x3ec];
};

struct CSprm : CControlCmd, CBase {
    virtual void s0();
    char pad[0x40 - 12];
    CNvTimer timer;
    CNvMutex mutex;
};

struct CGprm : CBase {
    virtual void g0();
    char pad[0x88 - 8];
    CNvTimer timer;
    CNvMutex mutex;
};

struct CState : CBase {
    CState(void *o);
    virtual void st0();
    char pad[0x8c - 8];
    CSprm sprm;
    CGprm gprm;
};

struct CUopBase {
    virtual void u0();
};

struct CUop : virtual CUopBase {
    CUop(void *o);
    virtual ~CUop();
    int d[7];
};

struct CStream {
    CStream(int a, CNvParseFile::ICallback *cb, int size);
    ~CStream();
    int d[15];
};

struct CMain : IMain, CNvThread, CNvParseFile::ICallback {
    virtual void x0(), x1();
    ~CMain();
    gh_Queue<gh_E16> q16;
    gh_Queue<gh_E8> q8;
    gh_Queue<gh_E40> q40;
    gh_Queue<gh_E90> q90;
    int x108, x10c;
    CControl control;
    CData data;
    CPres pres;
    CState state;
    char pad166fc[0x167a0 - 0x166fc];
    CUop uop;
    CStream stream;
    int x167fc, x16800;
    INvProfiler *m_prof;
    int m_ctx;
    CMain(void *o, int b, int c);
};

CMain::CMain(void *const o, int b, int c)
    : CNvThread(s_main, NvThreadPriority(5), 0), q16(8), q8(8), q40(0x208), q90(8), x108(b), x10c(c), control(o),
      data(o), pres(o), state(o), uop(o), stream(0, this, 0x800)
{
    m_prof = nv_profiler();
    m_ctx = -1;
    if (m_prof) {
        if (NV_SUCCEEDED(m_prof->Create(s_thread, &m_ctx))) {
            m_prof->SetCount(m_ctx, 5);
            m_prof->SetName(m_ctx, 0, s_hal);
            m_prof->SetName(m_ctx, 1, s_nav);
            m_prof->SetName(m_ctx, 2, s_control);
            m_prof->SetName(m_ctx, 3, s_uop);
            m_prof->SetName(m_ctx, 4, s_wait);
            m_prof->Enable(m_ctx, 4);
        }
    }
    Create(0);
}
