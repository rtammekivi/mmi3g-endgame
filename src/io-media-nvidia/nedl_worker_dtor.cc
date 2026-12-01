/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -lsda=_ZN10NedlWorkerD2Ev=d_0837a950,_ZN10NedlWorkerD1Ev=d_0837a95e,_ZN10NedlWorkerD0Ev=d_0837a96c */
/* asmtree-syms: _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
__asm__(".set _ZN9CNvThreadD2Ev, FUN_08167780");
__asm__(".set _ZN8CNvMutexD1Ev, FUN_08165400");
__asm__(".set _ZN9NedlQueueD1Ev, FUN_080a2220");
__asm__(".set _ZTV15CNvWorkerThreadI9NedlQueueE, 0x082a5b90");
__asm__(".set _ZTV10NedlWorker, 0x082a4b2c");
__asm__(".global FUN_0809f0a0\n.set FUN_0809f0a0, _ZN10NedlWorkerD2Ev");
__asm__(".global FUN_0809f280\n.set FUN_0809f280, _ZN10NedlWorkerD1Ev");
__asm__(".global FUN_0809f460\n.set FUN_0809f460, _ZN10NedlWorkerD0Ev");

struct CNvThread {
    virtual ~CNvThread();
    virtual void t2();
    virtual void Stop();
    virtual void t4(), t5(), t6(), t7(), t8(), t9(), t10();
    virtual int Run();
    virtual void t12();
    virtual int IsStopped();
    char d[60];
};

struct CNvMutex {
    ~CNvMutex();
    int d[2];
};

struct NedlQueue {
    ~NedlQueue();
    int d[16];
};

template <class Q> struct CNvWorkerThread : CNvThread {
    Q queue;
};

struct NedlClock {
    virtual void c0();
    virtual int Unregister(int id);
};

int nedl_worker_cmd2(void *self) __asm__("FUN_0809f980");

struct NedlWorker : CNvWorkerThread<NedlQueue> {
    virtual int Run();
    virtual ~NedlWorker();
    void Quit()
    {
        if (!IsStopped()) {
            nedl_worker_cmd2(this);
            Stop();
        }
    }
    char pad80[0x74];
    CNvMutex m_mutex;
    CNvMutex m_lock;
    char pad104[16];
    NedlClock *m_clock;
    int m_clock_id;
};

NedlWorker::~NedlWorker()
{
    Quit();
    if (m_clock && m_clock_id != -1) {
        m_clock->Unregister(m_clock_id);
        m_clock_id = -1;
    }
}
