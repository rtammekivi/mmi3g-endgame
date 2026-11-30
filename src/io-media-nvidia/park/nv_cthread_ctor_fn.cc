/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= */
/* asmtree-syms: fprintf=0x0804557c _Stderr=0x08380678 _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
extern "C" int fprintf(void *f, const char *fmt, ...);
extern char _Stderr[];

extern const char s_fmt[] __asm__("s_082b5568");
extern const char s_file[] __asm__("s_082b5588");
extern const char s_mutex_create[] __asm__("s_082b5534");
extern const char s_mutex_destroy[] __asm__("s_082b55b4");
extern const char s_event_create[] __asm__("s_082b5678");
extern const char s_event_destroy[] __asm__("s_082b56bc");
extern unsigned nv_invalid_handle __asm__("d_082b5314");

#define NV_ASSERT(c, s, l) ((c) || (fprintf(_Stderr, s_fmt, s_file, l, s) && --*(volatile int *)0))

struct CNvThreading {
    virtual int MutexCreate(unsigned *h);
    virtual int MutexAcquire(unsigned h);
    virtual int MutexTryAcquire(unsigned h);
    virtual int MutexRelease(unsigned h);
    virtual int MutexDestroy(unsigned *h);
    virtual int EventCreate(unsigned *h, bool manual, bool set);
    virtual int EventWait(unsigned h, unsigned ms);
    virtual int EventSet(unsigned h);
    virtual int EventReset(unsigned h);
    virtual int EventDestroy(unsigned *h);
};

CNvThreading *NvThreadingGet() __asm__("FUN_08162ee0");

struct CNvMutex {
    CNvThreading *m_pThreading;
    unsigned m_uHandle;
    CNvMutex()
    {
        m_pThreading = NvThreadingGet();
        NV_ASSERT(m_pThreading->MutexCreate(&m_uHandle) == 0, s_mutex_create, 68);
    }
    ~CNvMutex() { NV_ASSERT(m_pThreading->MutexDestroy(&m_uHandle) == 0, s_mutex_destroy, 73); }
};

struct CNvEvent {
    CNvThreading *m_pThreading;
    unsigned m_uHandle;
    CNvEvent(bool manual, bool set)
    {
        m_pThreading = NvThreadingGet();
        NV_ASSERT(m_pThreading->EventCreate(&m_uHandle, manual, set) == 0, s_event_create, 122);
    }
    ~CNvEvent() { NV_ASSERT(m_pThreading->EventDestroy(&m_uHandle) == 0, s_event_destroy, 127); }
};

struct CNvThread {
    CNvThread(int name, int prio, int once);
    CNvThread(int name, bool (*fn)(void *), void *arg, int prio);
    virtual ~CNvThread();
    virtual void Start(bool bSignal);
    virtual void Stop();
    virtual void Wake();
    virtual void Lock();
    virtual void Unlock();
    virtual bool IsCurrent();
    virtual void SetPriority(int sPriority);
    virtual int GetName();
    virtual bool ThreadInit();
    virtual bool Run();
    virtual bool ThreadFini();
    virtual int IsStopRequested();
    virtual bool Wait(unsigned ms);

    CNvThreading *m_pThreading;
    unsigned m_hThread;
    bool m_bStop;
    CNvMutex m_mutex;
    CNvEvent m_wake;
    CNvEvent m_started;
    int m_bSignal;
    int m_bOnce;
    int m_sPriority;
    bool (*m_pfn)(void *);
    void *m_pArg;
    int m_name;
};

__asm__(".set _ZTV9CNvThread, 0x082b54dc");
__asm__(".global FUN_08166f40\n.set FUN_08166f40, _ZN9CNvThreadC1Eiii");
__asm__(".global FUN_08166c80\n.set FUN_08166c80, _ZN9CNvThreadC2Eiii");
__asm__(".global FUN_081674c0\n.set FUN_081674c0, _ZN9CNvThreadC1EiPFbPvES0_i");
__asm__(".global FUN_08167200\n.set FUN_08167200, _ZN9CNvThreadC2EiPFbPvES0_i");
__asm__(".global FUN_08167780\n.set FUN_08167780, _ZN9CNvThreadD2Ev");
__asm__(".global FUN_081679c0\n.set FUN_081679c0, _ZN9CNvThreadD1Ev");
__asm__(".global FUN_08167c00\n.set FUN_08167c00, _ZN9CNvThreadD0Ev");

CNvThread::CNvThread(int name, int prio, int once)
    : m_pThreading(NvThreadingGet()), m_hThread(nv_invalid_handle), m_bStop(1), m_wake(false, false),
      m_started(false, false), m_bSignal(0), m_bOnce(once), m_sPriority(prio), m_pfn(0), m_pArg(0), m_name(name)
{
}

CNvThread::CNvThread(int name, bool (*fn)(void *), void *arg, int prio)
    : m_pThreading(NvThreadingGet()), m_hThread(nv_invalid_handle), m_bStop(1), m_wake(false, false),
      m_started(false, false), m_bSignal(0), m_bOnce(0), m_sPriority(prio), m_pfn(fn), m_pArg(arg), m_name(name)
{
}

CNvThread::~CNvThread()
{
}
