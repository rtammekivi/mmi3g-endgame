/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= */
/* asmtree-syms: _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
__asm__(".set _ZN9CNvThreadD2Ev, FUN_08167780");
__asm__(".set _ZN11SpyCmdQueueD1Ev, FUN_0816d280");
__asm__(".set _ZTV15CNvWorkerThreadI11SpyCmdQueueE, 0x082b5e6c");
__asm__(".set _ZTV18CNvSpyServerThread, 0x082b5a98");
__asm__(".set _ZTV13INvSerializer, 0x082b5f3c");
__asm__(".global FUN_0816a6e0\n.set FUN_0816a6e0, _ZN18CNvSpyServerThreadD2Ev");
__asm__(".global FUN_0816a880\n.set FUN_0816a880, _ZN18CNvSpyServerThreadD1Ev");
__asm__(".global FUN_0816aa20\n.set FUN_0816aa20, _ZN18CNvSpyServerThreadD0Ev");

struct CNvThread {
    virtual ~CNvThread();
    virtual void t2();
    virtual void Stop();
    virtual void t4();
    virtual void t5();
    virtual void t6();
    virtual void t7();
    virtual void t8();
    virtual void t9();
    virtual void t10();
    virtual void t11();
    virtual void t12();
    virtual int t13();
    char d[60];
};

struct SpyCmdQueue {
    ~SpyCmdQueue();
    int d[13];
};

template <class Q> struct CNvWorkerThread : CNvThread {
    Q queue;
    void Shutdown()
    {
        if (!t13())
            Stop();
    }
};

struct INvRelease {
    virtual void r0();
    virtual void r1();
    virtual void r2();
    virtual void r3();
    virtual void r4();
    virtual int Release();
};

struct INvSerializer {
    virtual void s0() = 0;
    ~INvSerializer() {}
};

struct CNvSerializer : INvSerializer {
    void s0();
};

struct CNvSpyServerThread : CNvWorkerThread<SpyCmdQueue> {
    ~CNvSpyServerThread();
    char pad[68];
    INvRelease *m_p;
    char pad2[4];
    CNvSerializer m_ser;
};

CNvSpyServerThread::~CNvSpyServerThread()
{
    Shutdown();
    if (m_p)
        m_p->Release();
}
