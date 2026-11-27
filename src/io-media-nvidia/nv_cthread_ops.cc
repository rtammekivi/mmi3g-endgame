/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: fprintf=0x0804557c gettimeofday=0x0804590c */
extern "C" int fprintf(void *f, const char *fmt, ...);

extern const char s_fmt[] __asm__("s_082b5568");
extern const char s_file[] __asm__("s_082b5588");
extern const char s_mutex_acquire[] __asm__("s_082b55e8");
extern const char s_mutex_release[] __asm__("s_082b5644");
extern const char s_false[] __asm__("s_082b56f0");
extern const char s_event_set[] __asm__("s_082b56f8");
extern const char s_prio_set[] __asm__("s_082b59b4");
extern const char s_thread_fini[] __asm__("s_082b59f8");
extern const char s_thread_init[] __asm__("s_082b5a08");
extern unsigned nv_invalid_handle __asm__("d_082b5314");

#define NV_STDERR ((void *)0x08380678)
#define NV_ASSERT(c, s, l) ((c) || (fprintf(NV_STDERR, s_fmt, s_file, l, s) && --*(volatile int *)0))

enum { RESULT_OK = 0, RESULT_TIMEOUT = 0x80000014 };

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
    virtual int ThreadCreate(unsigned *h, int (*fn)(void *), void *ctx, int prio);
    virtual int ThreadPriorityGet(unsigned h, int *prio);
    virtual int ThreadPrioritySet(unsigned h, int prio);
    virtual int ThreadDestroy(unsigned *h);
    virtual unsigned ThreadGetCurrent();
    virtual unsigned GetTimeMs();
    virtual int ThreadGetId(unsigned h);
};

struct INvThreadRegistry {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void Register(int name, int id, int prio);
    virtual void Unregister(int id);
};

INvThreadRegistry *nv_thread_registry(void) __asm__("FUN_080bde80");
CNvThreading *nv_threading_get(void) __asm__("FUN_08162ee0");

extern const char s_succeeded[] __asm__("s_082b5a18");

static inline bool IsSucceeded(int er)
{
    return er >= 0;
}

struct CNvMutex {
    CNvThreading *m_pThreading;
    unsigned m_uHandle;
};

struct CNvEvent {
    CNvThreading *m_pThreading;
    unsigned m_uHandle;
};

struct CNvThread {
    virtual void v0();
    virtual void v1();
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
    int m_bStop;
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

struct CNvThreadAutoLock {
    CNvThread *m_pThread;
    int m_bUnlocked;
};

static inline void mutex_lock(CNvMutex *m)
{
    NV_ASSERT(m->m_pThreading->MutexAcquire(m->m_uHandle) == RESULT_OK, s_mutex_acquire, 78);
}

static inline void mutex_unlock(CNvMutex *m)
{
    NV_ASSERT(m->m_pThreading->MutexRelease(m->m_uHandle) == RESULT_OK, s_mutex_release, 91);
}

static inline bool event_wait(CNvEvent *e, unsigned ms)
{
    int er = e->m_pThreading->EventWait(e->m_uHandle, ms);

    if (er == RESULT_OK)
        return true;
    if (er == (int)RESULT_TIMEOUT)
        return false;
    NV_ASSERT(false, s_false, 139);
    return false;
}

static inline void event_set(CNvEvent *e)
{
    NV_ASSERT(e->m_pThreading->EventSet(e->m_uHandle) == RESULT_OK, s_event_set, 148);
}

static inline void thread_autolock_ctor(CNvThreadAutoLock *l, CNvThread *t)
{
    l->m_pThread = t;
    l->m_bUnlocked = 0;
    t->Lock();
}

static inline void thread_autolock_dtor(CNvThreadAutoLock *l)
{
    if (!l->m_bUnlocked)
        l->m_pThread->Unlock();
}

void nv_thread_wake(CNvThread *t) __asm__("FUN_081681c0");
void nv_thread_wake(CNvThread *t)
{
    if (t->m_hThread != nv_invalid_handle)
        event_set(&t->m_wake);
}

void nv_thread_lock(CNvThread *t) __asm__("FUN_08168260");
void nv_thread_lock(CNvThread *t)
{
    mutex_lock(&t->m_mutex);
}

void nv_thread_unlock(CNvThread *t) __asm__("FUN_081682c0");
void nv_thread_unlock(CNvThread *t)
{
    mutex_unlock(&t->m_mutex);
}

bool nv_thread_is_current(CNvThread *t) __asm__("FUN_08168320");
bool nv_thread_is_current(CNvThread *t)
{
    return t->m_pThreading->ThreadGetCurrent() == t->m_hThread;
}

void nv_thread_set_priority(CNvThread *t, int sPriority) __asm__("FUN_08168340");
void nv_thread_set_priority(CNvThread *t, int sPriority)
{
    t->m_sPriority = sPriority;
    if (t->m_hThread != nv_invalid_handle)
        NV_ASSERT(t->m_pThreading->ThreadPrioritySet(t->m_hThread, sPriority) == RESULT_OK, s_prio_set, 437);
}

int nv_thread_get_name(CNvThread *t)
{
    return t->m_name;
}

int nv_thread_func_wrapper(CNvThread *t) __asm__("FUN_08168420");

int nv_thread_func_static(void *p)
{
    return nv_thread_func_wrapper((CNvThread *)p);
}

int nv_thread_func_wrapper(CNvThread *t)
{
    NV_ASSERT(t->ThreadInit(), s_thread_init, 454);
    if (t->m_bSignal)
        event_set(&t->m_started);
    if (t->m_bOnce) {
        mutex_lock(&t->m_mutex);
        t->Run();
        mutex_unlock(&t->m_mutex);
    } else {
        while (!t->IsStopRequested()) {
            mutex_lock(&t->m_mutex);
            bool r = t->Run();
            mutex_unlock(&t->m_mutex);
            if (!r && !t->IsStopRequested())
                t->Wait((unsigned)-1);
        }
    }
    NV_ASSERT(t->ThreadFini(), s_thread_fini, 478);
    return 0;
}

int nv_thread_is_stop_requested(CNvThread *t) __asm__("FUN_08168700");
int nv_thread_is_stop_requested(CNvThread *t)
{
    return t->m_bStop;
}

bool nv_thread_wait(CNvThread *t, unsigned ms) __asm__("FUN_08168720");
bool nv_thread_wait(CNvThread *t, unsigned ms)
{
    return event_wait(&t->m_wake, ms);
}

unsigned nv_thread_handle(CNvThread *t)
{
    return t->m_hThread;
}

struct CNvThreadPriorityBoost {
    unsigned m_hThread;
    int m_sOld;
};

static inline void prio_boost_ctor(CNvThreadPriorityBoost *b, int sDelta)
{
    CNvThreading *p = nv_threading_get();

    b->m_hThread = p->ThreadGetCurrent();
    if (b->m_hThread != nv_invalid_handle) {
        int er = p->ThreadPriorityGet(b->m_hThread, &b->m_sOld);

        NV_ASSERT(IsSucceeded(er), s_succeeded, 506);
        er = p->ThreadPrioritySet(b->m_hThread, b->m_sOld + sDelta);
        NV_ASSERT(IsSucceeded(er), s_succeeded, 509);
    }
}

static inline void prio_boost_dtor(CNvThreadPriorityBoost *b)
{
    if (b->m_hThread != nv_invalid_handle) {
        int er = nv_threading_get()->ThreadPrioritySet(b->m_hThread, b->m_sOld);

        NV_ASSERT(IsSucceeded(er), s_succeeded, 517);
    }
}

void nv_prio_boost_ctor2(CNvThreadPriorityBoost *b, int sDelta)
{
    prio_boost_ctor(b, sDelta);
}

void nv_prio_boost_ctor(CNvThreadPriorityBoost *b, int sDelta)
{
    prio_boost_ctor(b, sDelta);
}

void nv_prio_boost_dtor2(CNvThreadPriorityBoost *b)
{
    prio_boost_dtor(b);
}

void nv_prio_boost_dtor(CNvThreadPriorityBoost *b)
{
    prio_boost_dtor(b);
}

struct nv_timeval {
    long tv_sec;
    long tv_usec;
};

extern "C" int gettimeofday(nv_timeval *tv, void *tz);

unsigned long long nv_time_us(void) __asm__("FUN_08168b40");
unsigned long long nv_time_us(void)
{
    nv_timeval tv;

    gettimeofday(&tv, 0);
    return (unsigned long long)(unsigned long)tv.tv_sec * 1000000 + tv.tv_usec;
}
