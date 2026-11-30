/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= */
/* asmtree-syms: fprintf=0x0804557c _Stderr=0x08380678 _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
extern "C" int fprintf(void *f, const char *fmt, ...);
extern char _Stderr[];

extern const char s_fmt[] __asm__("s_082b5568");
extern const char s_file[] __asm__("s_082b5588");
extern const char s_mutex_destroy[] __asm__("s_082b55b4");
extern const char s_timer_destroy[] __asm__("s_082b5820");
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
    virtual int SemaphoreCreate(unsigned *h, unsigned init, unsigned max);
    virtual int SemaphoreIncrement(unsigned h);
    virtual int SemaphoreDecrement(unsigned h, unsigned ms);
    virtual int SemaphoreDestroy(unsigned *h);
    virtual int TimerCreate(unsigned *h, int (*fn)(void *), void *ctx, unsigned ms, unsigned period);
    virtual int TimerDestroy(unsigned *h);
};

struct CNvMutex {
    CNvThreading *m_pThreading;
    unsigned m_uHandle;
    ~CNvMutex() { NV_ASSERT(m_pThreading->MutexDestroy(&m_uHandle) == 0, s_mutex_destroy, 73); }
};

struct CNvTimer {
    virtual void Key();
    virtual ~CNvTimer();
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

__asm__(".set _ZTV8CNvTimer, 0x082b5520");
__asm__(".global FUN_08165fe0\n.set FUN_08165fe0, _ZN8CNvTimerD2Ev");
__asm__(".global FUN_081661c0\n.set FUN_081661c0, _ZN8CNvTimerD1Ev");
__asm__(".global FUN_081663a0\n.set FUN_081663a0, _ZN8CNvTimerD0Ev");

CNvTimer::~CNvTimer()
{
    if (m_uHandle != nv_invalid_handle)
        NV_ASSERT(m_pThreading->TimerDestroy(&m_uHandle) == 0, s_timer_destroy, 210);
}
