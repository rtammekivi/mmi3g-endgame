/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include <vector>

extern const char s_thread_name[] __asm__("s_082b5b5c");
extern const char s_localhost[] __asm__("s_082b5b78");

struct INvRefCount {
    virtual int AddRef() = 0;
    virtual int Release() = 0;
    virtual ~INvRefCount() {}
};

struct INvSocket : virtual INvRefCount {
    virtual int Create(int domain, int type, int protocol) = 0;
    virtual int Close() = 0;
    virtual int s6() = 0;
    virtual int s7() = 0;
    virtual int Connect(int port, unsigned addr, int retries) = 0;
    virtual int s9() = 0;
    virtual int s10() = 0;
    virtual int s11() = 0;
    virtual int s12() = 0;
    virtual int s13() = 0;
    virtual int s14() = 0;
    virtual int s15() = 0;
    virtual int s16() = 0;
    virtual int s17() = 0;
    virtual int s18() = 0;
    virtual int s19() = 0;
    virtual int s20() = 0;
    virtual int s21() = 0;
    virtual int s22() = 0;
    virtual int s23() = 0;
    virtual int s24() = 0;
    virtual int s25() = 0;
    virtual int s26() = 0;
    virtual int s27() = 0;
    virtual int s28() = 0;
    virtual int SetNoDelay(int on) = 0;
};

int nv_socket_create_instance(INvSocket **out) __asm__("FUN_0816fe80");
int nv_socket_inet_addr(unsigned *out, const char *str) __asm__("FUN_0816e8c0");

struct hc_Mutex {
    int d[2];
    hc_Mutex();
    ~hc_Mutex();
};

int NvThreadPriority(int id) throw();
__asm__(".set _Z16NvThreadPriorityi, FUN_080a2900");

struct CNvThread {
    CNvThread(const char *name, int prio, int detached);
    virtual ~CNvThread();
    virtual void Start(int arg);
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
    void Begin() { Start(0); }
    void StopWait()
    {
        if (IsSelf() == 0)
            Join();
    }
    int d[15];
};

template <class T> struct hc_Queue {
    T *buf;
    int d[11];
    hc_Queue(unsigned n);
    ~hc_Queue();
};

struct NvSpyRequestListenerPacket;

template <class T, int N> struct CNvWorkerThread : CNvThread {
    hc_Queue<T> queue;
    CNvWorkerThread(const char *name, int prio) : CNvThread(name, prio, 1), queue(N) {}
};

extern template struct CNvWorkerThread<NvSpyRequestListenerPacket, 32>;

struct NvSpyRect {
    int x;
    int y;
    int w;
    int h;
    NvSpyRect() : x(-1), y(-1), w(-1), h(0) {}
};

struct NvSpyMode {
    int on;
    int paused;
    int value;
    NvSpyMode() : on(0), paused(0), value(-1) {}
};

struct NvSpyInfo {
    int a;
    int b;
    int c;
    int d;
    int e;
    NvSpyInfo() : a(-1), b(0), c(0), d(-1), e(0) {}
};

struct NvSpyStats {
    int a;
    int b;
    int c;
    char d;
    int e;
    NvSpyStats() : a(0), b(0), c(0), d(0), e(0) {}
};

struct CNvSpyRequestListenerThread : CNvWorkerThread<NvSpyRequestListenerPacket, 32> {
    CNvSpyRequestListenerThread();
    int ThreadProc();
    ~CNvSpyRequestListenerThread();
    int x112;
    int m_bQuit;
    INvSocket *m_pSocket;
    std::vector<void *> m_clients;
    hc_Mutex m_mutex;
    NvSpyRect m_rect;
    NvSpyMode m_mode;
    NvSpyInfo m_info;
    NvSpyStats m_stats;
};

__asm__(".set _ZN8hc_MutexC1Ev, FUN_08165320");
__asm__(".set _ZN8hc_MutexD1Ev, FUN_08165400");
__asm__(".set _ZN9CNvThreadC2EPKcii, FUN_08166c80");
__asm__(".set _ZN8hc_QueueI26NvSpyRequestListenerPacketEC1Ej, FUN_0816cbc0");
__asm__(".set _ZN9CNvThreadD2Ev, FUN_08167780");
__asm__(".set _ZN8hc_QueueI26NvSpyRequestListenerPacketED1Ev, FUN_0816cd40");
__asm__(".set _ZTV15CNvWorkerThreadI26NvSpyRequestListenerPacketLi32EE, 0x082b5eb0");
__asm__(".set _ZTV27CNvSpyRequestListenerThread, 0x082b5adc");
__asm__(".global FUN_08168de0\n.set FUN_08168de0, _ZN27CNvSpyRequestListenerThreadC1Ev");
__asm__(".global FUN_08169020\n.set FUN_08169020, _ZN27CNvSpyRequestListenerThreadD2Ev");
__asm__(".global FUN_081692c0\n.set FUN_081692c0, _ZN27CNvSpyRequestListenerThreadD1Ev");
__asm__(".global FUN_08169560\n.set FUN_08169560, _ZN27CNvSpyRequestListenerThreadD0Ev");

CNvSpyRequestListenerThread::CNvSpyRequestListenerThread()
    : CNvWorkerThread<NvSpyRequestListenerPacket, 32>(s_thread_name, NvThreadPriority(45)), x112(0), m_bQuit(0)
{
    nv_socket_create_instance(&m_pSocket);
    Begin();
}

CNvSpyRequestListenerThread::~CNvSpyRequestListenerThread()
{
    m_bQuit = 1;
    INvSocket *s;
    nv_socket_create_instance(&s);
    if (s) {
        s->Create(1, 2, 0);
        s->SetNoDelay(1);
        unsigned addr = 0;
        nv_socket_inet_addr(&addr, s_localhost);
        s->Connect(0x8110, addr, 2);
        s->Close();
        s->Release();
    }
    StopWait();
    m_pSocket->Release();
}
