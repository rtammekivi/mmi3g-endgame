/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= */
/* asmtree-syms: memset=0x08045954 _Znwj=0x08045c60 _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
extern "C" void *memset(void *, int, unsigned) throw();

extern const char s_thread_name[] __asm__("s_082b5bc4");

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

struct pv_ent;

template <class T, int N> struct CNvWorkerThread : CNvThread {
    hc_Queue<T> queue;
    CNvWorkerThread(const char *name, int prio) : CNvThread(name, prio, 1), queue(N) {}
};

extern template struct CNvWorkerThread<pv_ent, 32>;

#include "nv_buffer.h"

struct INvSerializer {
    virtual void s0() = 0;
    virtual void s1() = 0;
    virtual ~INvSerializer() {}
};

struct CNvBinarySerializer : virtual INvSerializer {
    void s0();
    void s1();
};

struct SpyEnt {
    int id;
    int n;
    char data[64];
};

struct SpyTable {
    int err;
    SpyEnt ent[32];
    SpyTable() : err(0)
    {
        for (unsigned i = 0; i < 32; i++) {
            ent[i].id = -1;
            ent[i].n = 0;
            memset(ent[i].data, 0, sizeof(ent[i].data));
        }
    }
};

struct CNvSpyServerThread;
typedef int (CNvSpyServerThread::*SpyHandler)(void *);

struct CNvSpyServerThread : CNvWorkerThread<pv_ent, 32> {
    CNvSpyServerThread(int a, int b, int c);
    virtual void key();
    ~CNvSpyServerThread();
    int ThreadProc();
    int h0(void *);
    int h1(void *);
    int h2(void *);
    int h3(void *);
    int h4(void *);
    int h5(void *);
    int h6(void *);
    int h7(void *);
    SpyHandler m_h[8];
    int m_a;
    int m_b;
    union {
        CNvBuffer *m_buf;
    };
    int m_c;
    CNvBinarySerializer m_ser;
    SpyTable m_tab;
};

__asm__(".set _ZN9CNvThreadC2EPKcii, FUN_08166c80");
__asm__(".set _ZN9CNvThreadD2Ev, FUN_08167780");
__asm__(".set _ZN8hc_QueueI6pv_entEC1Ej, FUN_0816d120");
__asm__(".set _ZN8hc_QueueI6pv_entED1Ev, FUN_0816d280");
__asm__(".set _ZN9CNvBufferC1EjPv, FUN_0817eb60");
__asm__(".set _ZTV15CNvWorkerThreadI6pv_entLi32EE, 0x082b5e6c");
__asm__(".set _ZTV18CNvSpyServerThread, 0x082b5a98");
__asm__(".set _ZTV19CNvBinarySerializer, 0x082b7f4c - 24");
__asm__(".set _ZTV13INvSerializer, 0x082b5f44 - 8");
__asm__(".set _ZN18CNvSpyServerThread2h0EPv, _Z11nv_spy_pingP12NvSpyHandler");
__asm__(".set _ZN18CNvSpyServerThread2h1EPv, FUN_0816abe0");
__asm__(".set _ZN18CNvSpyServerThread2h2EPv, FUN_0816b1e0");
__asm__(".set _ZN18CNvSpyServerThread2h3EPv, FUN_0816b2c0");
__asm__(".set _ZN18CNvSpyServerThread2h4EPv, FUN_0816bfa0");
__asm__(".set _ZN18CNvSpyServerThread2h5EPv, FUN_0816c080");
__asm__(".set _ZN18CNvSpyServerThread2h6EPv, FUN_0816c120");
__asm__(".set _ZN18CNvSpyServerThread2h7EPv, FUN_0816c160");
__asm__(".global FUN_0816a160\n.set FUN_0816a160, _ZN18CNvSpyServerThreadC2Eiii\n"
        ".global FUN_0816a420\n.set FUN_0816a420, _ZN18CNvSpyServerThreadC1Eiii\n"
        ".global FUN_0816a6e0\n.set FUN_0816a6e0, _ZN18CNvSpyServerThreadD2Ev\n"
        ".global FUN_0816a880\n.set FUN_0816a880, _ZN18CNvSpyServerThreadD1Ev\n"
        ".global FUN_0816aa20\n.set FUN_0816aa20, _ZN18CNvSpyServerThreadD0Ev");

CNvSpyServerThread::CNvSpyServerThread(int a, int b, int c)
    : CNvWorkerThread<pv_ent, 32>(s_thread_name, NvThreadPriority(44)), m_a(a), m_b(b), m_c(c)
{
    m_h[0] = &CNvSpyServerThread::h0;
    m_h[1] = &CNvSpyServerThread::h1;
    m_h[2] = &CNvSpyServerThread::h2;
    m_h[3] = &CNvSpyServerThread::h3;
    m_h[4] = &CNvSpyServerThread::h4;
    m_h[5] = &CNvSpyServerThread::h5;
    m_h[6] = &CNvSpyServerThread::h6;
    m_h[7] = &CNvSpyServerThread::h7;
    m_buf = new CNvBuffer(0x2000, 0);
    Begin();
}

CNvSpyServerThread::~CNvSpyServerThread()
{
    StopWait();
    delete m_buf;
}
