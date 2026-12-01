/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: fprintf=0x0804557c __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
extern "C" int fprintf(void *f, const char *fmt, ...);

extern const char s_fmt[] __asm__("s_082b5568");
extern const char s_file[] __asm__("s_082b5588");
extern const char s_mutex_acquire[] __asm__("s_082b55e8");
extern const char s_mutex_release[] __asm__("s_082b5644");

#define NV_STDERR ((void *)0x08380678)
#define NV_ASSERT(c, s, l) ((c) || (fprintf(NV_STDERR, s_fmt, s_file, l, s) && --*(volatile int *)0))

enum { RESULT_OK = 0 };

struct CNvThreading {
    virtual int MutexCreate(unsigned *h);
    virtual int MutexAcquire(unsigned h);
    virtual int MutexTryAcquire(unsigned h);
    virtual int MutexRelease(unsigned h);
};

struct CNvMutex {
    CNvThreading *m_pThreading;
    unsigned long m_uHandle;

    void Lock() { NV_ASSERT(m_pThreading->MutexAcquire(m_uHandle) == RESULT_OK, s_mutex_acquire, 78); }
    void Unlock() { NV_ASSERT(m_pThreading->MutexRelease(m_uHandle) == RESULT_OK, s_mutex_release, 91); }
};

struct CNvAutoLock {
    CNvMutex *m_pMutex;
    int m_bUnlocked;

    CNvAutoLock(CNvMutex *m) : m_pMutex(m), m_bUnlocked(0) { m->Lock(); }
    ~CNvAutoLock()
    {
        if (!m_bUnlocked)
            m_pMutex->Unlock();
    }
};

struct CNvTimer {
    virtual void v0();
    virtual void v1();
    virtual int Func();

    CNvThreading *m_pThreading;
    unsigned m_uHandle;
    CNvMutex m_mutex;
    unsigned m_uStartTime;
    unsigned m_uPauseTime;
    unsigned m_uPeriodMs;
    unsigned m_uTimeMs;
    int m_bPaused;
};

struct CNvCallbackTimer : CNvTimer {
    virtual void key();
    int Func();

    int (*m_pfn)(void *);
    void *m_pCtx;
};

int CNvCallbackTimer::Func()
{
    CNvAutoLock l(&m_mutex);

    if (m_pfn)
        return m_pfn(m_pCtx);
    return 0;
}

__asm__(".global FUN_081669c0\n.set FUN_081669c0, _ZN16CNvCallbackTimer4FuncEv");
