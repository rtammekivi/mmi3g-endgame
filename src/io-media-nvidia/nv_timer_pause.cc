/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-cse-skip-blocks */
/* asmtree-syms: fprintf=0x0804557c */
extern "C" int fprintf(void *f, const char *fmt, ...);

extern const char s_fmt[] __asm__("s_082b5568");
extern const char s_file[] __asm__("s_082b5588");
extern const char s_timer_destroy[] __asm__("s_082b5820");
extern const char s_timer_resume[] __asm__("s_082b58b8");
extern unsigned nv_invalid_handle __asm__("d_082b5314");

#define NV_STDERR ((void *)0x08380678)
#define NV_ASSERT(c, s, l) ((c) || (fprintf(NV_STDERR, s_fmt, s_file, l, s) && --*(volatile int *)0))

enum { RESULT_OK = 0 };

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
    virtual int v16();
    virtual int v17();
    virtual int v18();
    virtual int v19();
    virtual int v20();
    virtual unsigned GetTimeMs();
};

struct CNvTimer {
    virtual void v0();
    virtual void v1();
    virtual int Func();

    CNvThreading *m_pThreading;
    unsigned m_uHandle;
    int m_x12;
    int m_x16;
    unsigned m_uStartTime;
    unsigned m_uPauseTime;
    unsigned m_uPeriodMs;
    unsigned m_uTimeMs;
    int m_bPaused;
};

void nv_timer_pause(CNvTimer *t, bool bPause) __asm__("FUN_081667c0");
void nv_timer_pause(CNvTimer *t, bool bPause)
{
    if (bPause) {
        if (t->m_uHandle != nv_invalid_handle) {
            NV_ASSERT(t->m_pThreading->TimerDestroy(&t->m_uHandle) == RESULT_OK, s_timer_destroy, 246);
            t->m_uPauseTime = t->m_pThreading->GetTimeMs();
            t->m_bPaused = 1;
        }
    } else if (t->m_bPaused) {
        unsigned uElapsed = t->m_uPauseTime - t->m_uStartTime;
        unsigned uRemainingTime = t->m_uTimeMs - uElapsed;

        if (uElapsed >= t->m_uTimeMs) {
            uElapsed = t->m_uTimeMs;
            uRemainingTime = 0;
        }
        t->m_uStartTime = t->m_pThreading->GetTimeMs() - uElapsed;
        t->m_bPaused = 0;
        NV_ASSERT(t->m_pThreading->TimerCreate(&t->m_uHandle, (int (*)(void *))0x08166c20, t, uRemainingTime, t->m_uPeriodMs) == RESULT_OK, s_timer_resume, 264);
    }
}
