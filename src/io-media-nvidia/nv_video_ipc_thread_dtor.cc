/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -lsda=_ZN17CNvVideoIpcThreadD2Ev=d_0837c2da,_ZN17CNvVideoIpcThreadD1Ev=d_0837c2ec,_ZN17CNvVideoIpcThreadD0Ev=d_0837c2fe */
/* asmtree-syms: _ZdlPv=0x08045420 _ZdaPv=0x08045984 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
__asm__(".set _ZN9CNvThreadD2Ev, FUN_08167780");
__asm__(".set _ZN8CNvMutexD1Ev, FUN_08165400");
__asm__(".set _ZN8CNvEventD1Ev, FUN_081659a0");
__asm__(".set _ZN8CNvQueueI16NvVideoIpcPacketED1Ev, FUN_081129a0");
__asm__(".set _ZTV15CNvWorkerThreadI16NvVideoIpcPacketLi32EE, 0x082b1c50");
__asm__(".set _ZTV14NvVideoIpcBase, 0x082b1c94");
__asm__(".set _ZTV17CNvVideoIpcThread, 0x082b138c");
__asm__(".global FUN_08110060\n.set FUN_08110060, _ZN17CNvVideoIpcThreadD2Ev\n"
        ".global FUN_08110380\n.set FUN_08110380, _ZN17CNvVideoIpcThreadD1Ev\n"
        ".global FUN_081106a0\n.set FUN_081106a0, _ZN17CNvVideoIpcThreadD0Ev");

struct CNvThread {
    virtual ~CNvThread();
    virtual void t2();
    virtual void Stop();
    virtual void t4(), t5(), t6(), t7(), t8(), t9(), t10(), t11(), t12();
    virtual int IsStopped();
    char d[60];
};

template <class T> struct CNvQueue {
    ~CNvQueue();
    int d[12];
};

struct NvVideoIpcPacket;

template <class T, int N> struct CNvWorkerThread : CNvThread {
    CNvQueue<T> queue;
};

struct CNvMutex {
    ~CNvMutex();
    int d[2];
};

struct CNvEvent {
    ~CNvEvent();
    int d[14];
};

struct NvRef {
    virtual void r0();
    virtual int Release();
};

struct NvRefPtr {
    NvRef *p;
    void release()
    {
        NvRef *t = p;
        if (t) {
            p = 0;
            t->Release();
        }
    }
    ~NvRefPtr() { release(); }
};

struct NvBuf {
    char *p;
    ~NvBuf()
    {
        delete[] p;
        p = 0;
    }
};

struct NvBufOwner {
    int d[7];
    NvBuf buf;
};

struct NvTracer {
    virtual void m0();
    virtual int End(int ctx);
    virtual void m2(), m3();
    virtual int Mark(int ctx, int what);
};

struct NvTraceCfg {
    int pad[8];
    NvTracer *tracer;
    int ctx;
};

struct NvVideoIpcBase {
    virtual void p0() = 0;
    virtual void p1() = 0;
    virtual void p2() = 0;
    virtual ~NvVideoIpcBase() {}
};

struct CNvVideoIpcThread : NvVideoIpcBase, private CNvWorkerThread<NvVideoIpcPacket, 32> {
    virtual void p0();
    virtual void p1();
    virtual void p2();
    virtual ~CNvVideoIpcThread();
    virtual void key();
    void Quit()
    {
        if (!IsStopped())
            Stop();
    }
    int x74;
    NvBufOwner bufs;
    int x98;
    CNvEvent event;
    CNvMutex mutex;
    NvRefPtr sink;
    char pade0[0x1bc - 0xe0];
    NvTraceCfg trace;
};

CNvVideoIpcThread::~CNvVideoIpcThread()
{
    Quit();
    sink.release();
    NvTraceCfg *t = &trace;
    if (t->tracer && t->ctx != -1) {
        t->tracer->Mark(t->ctx, 2);
        t->tracer->End(t->ctx);
    }
    trace.ctx = -1;
}
