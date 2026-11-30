/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 _Znaj=0x08044fdc atexit=0x08045b1c _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include <map>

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
void dsp_iface_trace_tcf(void) __asm__("FUN_08142720");
void nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");

struct nv_place {
};
inline void *operator new(unsigned int, void *p, nv_place) { return p; }

struct NvTraceInit {
    int x0;
    int x4;
    int level;
    const int size;
    char *buf;
    NvTraceInit() : x0(1), x4(0), level(3), size(0x2000), buf((char *)_Znaj(0x2000)) {}
};

inline nv_trace *nv_trace_get(void)
{
    if (nv_trace_guard == 0) {
        new (&nv_trace_obj, nv_place()) NvTraceInit;
        nv_trace_guard = 1;
        atexit(dsp_iface_trace_tcf);
    }
    return &nv_trace_obj;
}

extern const char s_thread_name[] __asm__("s_082b34bc");
extern const char s_no_context[] __asm__("s_082b34d8");
extern const char s_not_stopped[] __asm__("s_082b3520");

int NvThreadPriority(int id) throw();
struct CDspBoot;
CDspBoot *dsp_boot_instance() __asm__("FUN_081433c0");
void *dsp_boot_state(CDspBoot *b) __asm__("FUN_08143900");
__asm__(".set _Z16NvThreadPriorityi, FUN_080a2900");

struct nv_lock {
    int d[2];
    nv_lock(void *m);
    ~nv_lock();
};

struct hc_Mutex {
    int d[2];
    hc_Mutex();
    ~hc_Mutex();
};

struct CNvThread {
    CNvThread(const char *name, int prio, int detached);
    virtual ~CNvThread();
    virtual void Run(int arg);
    virtual void Join();
    virtual void t4();
    virtual void t5();
    virtual void t6();
    virtual void t7();
    virtual void t8();
    virtual void t9();
    virtual void t10();
    virtual int ThreadProc() = 0;
    virtual void t12();
    virtual int IsSelf();
    virtual void t14();
    int d[15];
};

template <class T> struct hc_Queue {
    T *buf;
    int d[11];
    hc_Queue(unsigned n);
    ~hc_Queue();
};

struct NvDspHealthMonitorTask;

template <class T, int N> struct CNvWorkerThread : CNvThread {
    hc_Queue<T> queue;
    CNvWorkerThread(const char *name, int prio) : CNvThread(name, prio, 1), queue(N) {}
};

extern template struct CNvWorkerThread<NvDspHealthMonitorTask, 32>;

struct INvDspHealthMonitor {
    virtual int Cmd0(int arg) = 0;
    virtual int Cmd1(int arg) = 0;
    virtual int Cmd2(int *out) = 0;
    virtual int Cmd3() = 0;
    virtual int Start() = 0;
    virtual int Stop() = 0;
    virtual int h6() = 0;
    virtual int StartMode(int mode) = 0;
    virtual int h8() = 0;
    virtual ~INvDspHealthMonitor() {}
};

struct CNvDspHealthMonitorThread : CNvWorkerThread<NvDspHealthMonitorTask, 32>, INvDspHealthMonitor {
    typedef int (CNvDspHealthMonitorThread::*Handler)();
    CNvDspHealthMonitorThread();
    int ThreadProc();
    int Cmd0(int arg);
    int Cmd1(int arg);
    int Cmd2(int *out);
    int Cmd3();
    int Start();
    int Stop();
    int h6();
    int StartMode(int mode);
    int h8();
    ~CNvDspHealthMonitorThread();
    int OnCmd0();
    int OnCmd1();
    int OnCmd2();
    int OnCrash();
    int OnQuery();
    int Quit();
    Handler handlers[5];
    std::_Rb_tree<int, int, std::_Identity<int>, std::less<int> > pending;
    hc_Mutex lock;
    int running;
    int enabled;
    void *dsp;
    int x188;
};

__asm__(".set _ZN7nv_lockC1EPv, FUN_08165640");
__asm__(".set _ZN7nv_lockD1Ev, FUN_08165740");
__asm__(".set _ZN8hc_MutexC1Ev, FUN_08165320");
__asm__(".set _ZN8hc_MutexD1Ev, FUN_08165400");
__asm__(".set _ZN9CNvThreadC2EPKcii, FUN_08166c80");
__asm__(".set _ZN9CNvThreadD2Ev, FUN_08167780");
__asm__(".set _ZN8hc_QueueI22NvDspHealthMonitorTaskEC1Ej, FUN_08142900");
__asm__(".set _ZN8hc_QueueI22NvDspHealthMonitorTaskED1Ev, FUN_08142a80");
__asm__(".set _ZNSt8_Rb_treeIiiSt9_IdentityIiESt4lessIiESaIiEE8_M_eraseEPSt13_Rb_tree_nodeIiE, FUN_08142bc0");
__asm__(".set _ZN25CNvDspHealthMonitorThread6OnCmd0Ev, FUN_08142260");
__asm__(".set _ZN25CNvDspHealthMonitorThread6OnCmd1Ev, FUN_08142280");
__asm__(".set _ZN25CNvDspHealthMonitorThread6OnCmd2Ev, FUN_081422a0");
__asm__(".set _ZN25CNvDspHealthMonitorThread7OnCrashEv, FUN_081422c0");
__asm__(".set _ZN25CNvDspHealthMonitorThread7OnQueryEv, FUN_081423c0");
__asm__(".set _ZN25CNvDspHealthMonitorThread4QuitEv, FUN_081424e0");
__asm__(".set _ZTV15CNvWorkerThreadI22NvDspHealthMonitorTaskLi32EE, 0x082b3718");
__asm__(".set _ZTV19INvDspHealthMonitor, 0x082b375c");
__asm__(".set _ZTV25CNvDspHealthMonitorThread, 0x082b3420");
__asm__(".global FUN_08140d60\n.set FUN_08140d60, _ZN25CNvDspHealthMonitorThreadC1Ev");
__asm__(".global FUN_081410e0\n.set FUN_081410e0, _ZN25CNvDspHealthMonitorThreadD2Ev");
__asm__(".global FUN_081413a0\n.set FUN_081413a0, _ZN25CNvDspHealthMonitorThreadD1Ev");
__asm__(".global FUN_08141660\n.set FUN_08141660, _ZN25CNvDspHealthMonitorThreadD0Ev");
__asm__(".global FUN_08141940\n.set FUN_08141940, _ZN25CNvDspHealthMonitorThread5StartEv");
__asm__(".global FUN_08141a40\n.set FUN_08141a40, _ZN25CNvDspHealthMonitorThread4StopEv");

CNvDspHealthMonitorThread::CNvDspHealthMonitorThread()
    : CNvWorkerThread<NvDspHealthMonitorTask, 32>(s_thread_name, NvThreadPriority(46))
{
    running = 0;
    enabled = 1;
    dsp = 0;
    x188 = 0;
    handlers[0] = &CNvDspHealthMonitorThread::OnCmd0;
    handlers[1] = &CNvDspHealthMonitorThread::OnCmd1;
    handlers[2] = &CNvDspHealthMonitorThread::OnCmd2;
    handlers[3] = &CNvDspHealthMonitorThread::OnCrash;
    handlers[4] = &CNvDspHealthMonitorThread::OnQuery;
    CDspBoot *b = dsp_boot_instance();
    if (!b)
        nv_trace_print(nv_trace_get(), 1, s_no_context);
    else
        dsp = dsp_boot_state(b);

}

CNvDspHealthMonitorThread::~CNvDspHealthMonitorThread()
{
    if (running)
        nv_trace_print(nv_trace_get(), 1, s_not_stopped);
}

int CNvDspHealthMonitorThread::Start()
{
    nv_lock l(&lock);
    if (!running) {
        Run(0);
        running = 1;
        enabled = 1;
    }
    return 0;
}

int CNvDspHealthMonitorThread::Stop()
{
    nv_lock l(&lock);
    if (running) {
        if (IsSelf() == 0) {
            Quit();
            Join();
        }
        running = 0;
    }
    return 0;
}
