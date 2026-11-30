/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: fprintf=0x0804557c */
extern "C" int fprintf(void *f, const char *fmt, ...);

extern const char s_fmt[] __asm__("s_082b5568");
extern const char s_file[] __asm__("s_082b5588");
extern const char s_mutex_acquire[] __asm__("s_082b55e8");
extern const char s_mutex_release[] __asm__("s_082b5644");
extern const char s_false[] __asm__("s_082b56f0");
extern const char s_event_set[] __asm__("s_082b56f8");
extern const char s_thread_create[] __asm__("s_082b5924");
extern const char s_thread_destroy[] __asm__("s_082b597c");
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
    virtual int Register(int name, int id, int prio);
    virtual int Unregister(int id);
};

INvThreadRegistry *nv_thread_registry(void) __asm__("FUN_080bde80");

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

void nv_thread_autolock_ctor2(CNvThreadAutoLock *l, CNvThread *t) __asm__("FUN_08167e40");
void nv_thread_autolock_ctor2(CNvThreadAutoLock *l, CNvThread *t)
{
    thread_autolock_ctor(l, t);
}

void nv_thread_autolock_ctor(CNvThreadAutoLock *l, CNvThread *t) __asm__("FUN_08167e60");
void nv_thread_autolock_ctor(CNvThreadAutoLock *l, CNvThread *t)
{
    thread_autolock_ctor(l, t);
}

void nv_thread_autolock_dtor2(CNvThreadAutoLock *l) __asm__("FUN_08167e80");
void nv_thread_autolock_dtor2(CNvThreadAutoLock *l)
{
    thread_autolock_dtor(l);
}

void nv_thread_autolock_dtor(CNvThreadAutoLock *l) __asm__("FUN_08167ec0");
void nv_thread_autolock_dtor(CNvThreadAutoLock *l)
{
    thread_autolock_dtor(l);
}

void nv_thread_autolock_unlock(CNvThreadAutoLock *l) __asm__("FUN_08167f00");
void nv_thread_autolock_unlock(CNvThreadAutoLock *l)
{
    l->m_pThread->Unlock();
    l->m_bUnlocked = 1;
}

bool nv_thread_init(CNvThread *t)
{
    return true;
}

bool nv_thread_run(CNvThread *t) __asm__("FUN_08167f40");
bool nv_thread_run(CNvThread *t)
{
    if (t->m_pfn)
        return t->m_pfn(t->m_pArg);
    return false;
}

bool nv_thread_fini(CNvThread *t)
{
    return true;
}

void nv_thread_start(CNvThread *t, bool bSignal) __asm__("FUN_08167fa0");
void nv_thread_start(CNvThread *t, bool bSignal)
{
    if (t->m_hThread != nv_invalid_handle)
        return;
    t->m_bStop = 0;
    t->m_bSignal = bSignal;
    NV_ASSERT(t->m_pThreading->ThreadCreate(&t->m_hThread, (int (*)(void *))0x08168400, t, t->m_sPriority) == RESULT_OK, s_thread_create, 389);
    nv_thread_registry()->Register(t->m_name, t->m_pThreading->ThreadGetId(t->m_hThread), t->m_sPriority);
    if (bSignal)
        event_wait(&t->m_started, (unsigned)-1);
}

void nv_thread_stop(CNvThread *t) __asm__("FUN_081680e0");
void nv_thread_stop(CNvThread *t)
{
    if (t->m_hThread == nv_invalid_handle)
        return;
    nv_thread_registry()->Unregister(t->m_pThreading->ThreadGetId(t->m_hThread));
    t->m_bStop = 1;
    t->Wake();
    unsigned *h = &t->m_hThread;
    NV_ASSERT(t->m_pThreading->ThreadDestroy(h) == RESULT_OK, s_thread_destroy, 405);
}
