/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: fprintf=0x0804557c */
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
};

struct CNvAutoLock {
    CNvMutex *m_pMutex;
    int m_bUnlocked;
};

struct CNvTimer {
    const void *vt;
    CNvThreading *m_pThreading;
    int m_prio;
    CNvMutex m_mutex;
    char pad20[16];
    int m_x36;
    int m_x40;
    int m_x44;
};

static inline void mutex_lock(CNvMutex *m)
{
    NV_ASSERT(m->m_pThreading->MutexAcquire(m->m_uHandle) == RESULT_OK, s_mutex_acquire, 78);
}

static inline void mutex_unlock(CNvMutex *m)
{
    NV_ASSERT(m->m_pThreading->MutexRelease(m->m_uHandle) == RESULT_OK, s_mutex_release, 91);
}

static inline void autolock_ctor(CNvAutoLock *l, CNvMutex *m)
{
    l->m_pMutex = m;
    l->m_bUnlocked = 0;
    mutex_lock(m);
}

static inline void autolock_dtor(CNvAutoLock *l)
{
    if (!l->m_bUnlocked)
        mutex_unlock(l->m_pMutex);
}

void nv_timer_set_callback(CNvTimer *t, int a, int b) __asm__("FUN_081665a0");
void nv_timer_set_callback(CNvTimer *t, int a, int b)
{
    CNvAutoLock l;

    autolock_ctor(&l, &t->m_mutex);
    t->m_x40 = a;
    t->m_x44 = b;
    autolock_dtor(&l);
}
