/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: fprintf=0x0804557c _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 */
extern "C" int fprintf(void *f, const char *fmt, ...);
extern "C" void *node_alloc(unsigned n) __asm__("_ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj");

extern const char s_fmt[] __asm__("s_082b5568");
extern const char s_file[] __asm__("s_082b5588");
extern const char s_mutex_create[] __asm__("s_082b5534");
extern const char s_mutex_destroy[] __asm__("s_082b55b4");
extern const char s_mutex_acquire[] __asm__("s_082b55e8");
extern const char s_try[] __asm__("s_082b561c");
extern const char s_mutex_release[] __asm__("s_082b5644");
extern const char s_event_create[] __asm__("s_082b5678");
extern const char s_event_destroy[] __asm__("s_082b56bc");
extern const char s_false[] __asm__("s_082b56f0");
extern const char s_event_set[] __asm__("s_082b56f8");
extern const char s_event_reset[] __asm__("s_082b5728");
extern const char s_sem_create[] __asm__("s_082b575c");
extern const char s_sem_destroy[] __asm__("s_082b57ac");
extern const char s_sem_inc[] __asm__("s_082b57e4");
extern char d_082b54db[];
extern int nv_thread_prio __asm__("d_082b5314");

#define NV_STDERR ((void *)0x08380678)
#define NV_ASSERT(c, s, l) ((c) || (fprintf(NV_STDERR, s_fmt, s_file, l, s) && --*(volatile int *)0))

enum { RESULT_OK = 0, RESULT_FALSE = 1, RESULT_TIMEOUT = 0x80000014 };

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
};

CNvThreading *nv_threading_get(void) __asm__("FUN_08162ee0");

struct NvPair {
    int a;
    int b;
};

struct NvPairNode {
    int color;
    NvPairNode *parent;
    NvPairNode *left;
    NvPairNode *right;
    NvPair val;
};

struct CNvMutex {
    CNvThreading *m_pThreading;
    unsigned m_uHandle;
};

struct CNvAutoLock {
    CNvMutex *m_pMutex;
    int m_bUnlocked;
};

struct CNvEvent {
    CNvThreading *m_pThreading;
    unsigned m_uHandle;
};

struct CNvSemaphore {
    CNvThreading *m_pThreading;
    unsigned m_uHandle;
};

struct CNvThread {
    const void *vt;
    CNvThreading *m_pThreading;
    int m_prio;
    CNvMutex m_mutex;
    char pad20[16];
    int m_x36;
    int m_x40;
    int m_x44;
};

static inline void mutex_ctor(CNvMutex *m)
{
    m->m_pThreading = nv_threading_get();
    NV_ASSERT(m->m_pThreading->MutexCreate(&m->m_uHandle) == RESULT_OK, s_mutex_create, 68);
}

static inline void mutex_dtor(CNvMutex *m)
{
    NV_ASSERT(m->m_pThreading->MutexDestroy(&m->m_uHandle) == RESULT_OK, s_mutex_destroy, 73);
}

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

static inline void event_ctor(CNvEvent *e, bool bManual, bool bSet)
{
    e->m_pThreading = nv_threading_get();
    NV_ASSERT(e->m_pThreading->EventCreate(&e->m_uHandle, bManual, bSet) == RESULT_OK, s_event_create, 122);
}

static inline void event_dtor(CNvEvent *e)
{
    NV_ASSERT(e->m_pThreading->EventDestroy(&e->m_uHandle) == RESULT_OK, s_event_destroy, 127);
}

static inline void sem_ctor(CNvSemaphore *s, unsigned uInitCount, unsigned uMaxCount)
{
    s->m_pThreading = nv_threading_get();
    NV_ASSERT(s->m_pThreading->SemaphoreCreate(&s->m_uHandle, uInitCount, uMaxCount) == RESULT_OK, s_sem_create, 164);
}

static inline void sem_dtor(CNvSemaphore *s)
{
    NV_ASSERT(s->m_pThreading->SemaphoreDestroy(&s->m_uHandle) == RESULT_OK, s_sem_destroy, 169);
}

static inline void thread_ctor(CNvThread *t, int a, int b)
{
    t->vt = d_082b54db + 77;
    t->m_pThreading = nv_threading_get();
    t->m_prio = nv_thread_prio;
    mutex_ctor(&t->m_mutex);
    t->m_x36 = 0;
    t->m_x40 = a;
    t->m_x44 = b;
}

NvPairNode *pair_create_node(void *t, const NvPair *v) __asm__("FUN_08165260");
NvPairNode *pair_create_node(void *t, const NvPair *v)
{
    NvPairNode *p = (NvPairNode *)node_alloc(sizeof(NvPairNode));

    {
        NvPair *q = &p->val;

        if (q != 0)
            *q = *v;
    }
    return p;
}

void nv_mutex_ctor2(CNvMutex *m) __asm__("FUN_081652a0");
void nv_mutex_ctor2(CNvMutex *m)
{
    mutex_ctor(m);
}

void nv_mutex_ctor(CNvMutex *m) __asm__("FUN_08165320");
void nv_mutex_ctor(CNvMutex *m)
{
    mutex_ctor(m);
}

void nv_mutex_dtor2(CNvMutex *m) __asm__("FUN_081653a0");
void nv_mutex_dtor2(CNvMutex *m)
{
    mutex_dtor(m);
}

void nv_mutex_dtor(CNvMutex *m) __asm__("FUN_08165400");
void nv_mutex_dtor(CNvMutex *m)
{
    mutex_dtor(m);
}

void nv_mutex_lock(CNvMutex *m) __asm__("FUN_08165460");
void nv_mutex_lock(CNvMutex *m)
{
    mutex_lock(m);
}

bool nv_mutex_trylock(CNvMutex *m) __asm__("FUN_081654c0");
bool nv_mutex_trylock(CNvMutex *m)
{
    int er = m->m_pThreading->MutexTryAcquire(m->m_uHandle);

    NV_ASSERT(er == RESULT_OK || er == RESULT_FALSE, s_try, 84);
    return er == RESULT_OK;
}

void nv_mutex_unlock(CNvMutex *m) __asm__("FUN_08165540");
void nv_mutex_unlock(CNvMutex *m)
{
    mutex_unlock(m);
}

unsigned nv_mutex_handle(CNvMutex *m) __asm__("FUN_081655a0");
unsigned nv_mutex_handle(CNvMutex *m)
{
    return m->m_uHandle;
}

void nv_autolock_ctor2(CNvAutoLock *l, CNvMutex *m) __asm__("FUN_081655c0");
void nv_autolock_ctor2(CNvAutoLock *l, CNvMutex *m)
{
    autolock_ctor(l, m);
}

void nv_autolock_ctor(CNvAutoLock *l, CNvMutex *m) __asm__("FUN_08165640");
void nv_autolock_ctor(CNvAutoLock *l, CNvMutex *m)
{
    autolock_ctor(l, m);
}

void nv_autolock_dtor2(CNvAutoLock *l) __asm__("FUN_081656c0");
void nv_autolock_dtor2(CNvAutoLock *l)
{
    autolock_dtor(l);
}

void nv_autolock_dtor(CNvAutoLock *l) __asm__("FUN_08165740");
void nv_autolock_dtor(CNvAutoLock *l)
{
    autolock_dtor(l);
}

void nv_autolock_unlock(CNvAutoLock *l) __asm__("FUN_081657c0");
void nv_autolock_unlock(CNvAutoLock *l)
{
    mutex_unlock(l->m_pMutex);
    l->m_bUnlocked = 1;
}

void nv_event_ctor2(CNvEvent *e, bool bManual, bool bSet) __asm__("FUN_08165840");
void nv_event_ctor2(CNvEvent *e, bool bManual, bool bSet)
{
    event_ctor(e, bManual, bSet);
}

void nv_event_ctor(CNvEvent *e, bool bManual, bool bSet) __asm__("FUN_081658c0");
void nv_event_ctor(CNvEvent *e, bool bManual, bool bSet)
{
    event_ctor(e, bManual, bSet);
}

void nv_event_dtor2(CNvEvent *e) __asm__("FUN_08165940");
void nv_event_dtor2(CNvEvent *e)
{
    event_dtor(e);
}

void nv_event_dtor(CNvEvent *e) __asm__("FUN_081659a0");
void nv_event_dtor(CNvEvent *e)
{
    event_dtor(e);
}

bool nv_event_wait(CNvEvent *e, unsigned ms) __asm__("FUN_08165a00");
bool nv_event_wait(CNvEvent *e, unsigned ms)
{
    int er = e->m_pThreading->EventWait(e->m_uHandle, ms);

    if (er == RESULT_OK)
        return true;
    if (er == (int)RESULT_TIMEOUT)
        return false;
    NV_ASSERT(false, s_false, 139);
    return false;
}

void nv_event_set(CNvEvent *e) __asm__("FUN_08165a80");
void nv_event_set(CNvEvent *e)
{
    NV_ASSERT(e->m_pThreading->EventSet(e->m_uHandle) == RESULT_OK, s_event_set, 148);
}

void nv_event_reset(CNvEvent *e) __asm__("FUN_08165ae0");
void nv_event_reset(CNvEvent *e)
{
    NV_ASSERT(e->m_pThreading->EventReset(e->m_uHandle) == RESULT_OK, s_event_reset, 153);
}

unsigned nv_event_handle(CNvEvent *e) __asm__("FUN_08165b40");
unsigned nv_event_handle(CNvEvent *e)
{
    return e->m_uHandle;
}

void nv_sem_ctor2(CNvSemaphore *s, unsigned uInitCount, unsigned uMaxCount) __asm__("FUN_08165b60");
void nv_sem_ctor2(CNvSemaphore *s, unsigned uInitCount, unsigned uMaxCount)
{
    sem_ctor(s, uInitCount, uMaxCount);
}

void nv_sem_ctor(CNvSemaphore *s, unsigned uInitCount, unsigned uMaxCount) __asm__("FUN_08165c00");
void nv_sem_ctor(CNvSemaphore *s, unsigned uInitCount, unsigned uMaxCount)
{
    sem_ctor(s, uInitCount, uMaxCount);
}

void nv_sem_dtor2(CNvSemaphore *s) __asm__("FUN_08165ca0");
void nv_sem_dtor2(CNvSemaphore *s)
{
    sem_dtor(s);
}

void nv_sem_dtor(CNvSemaphore *s) __asm__("FUN_08165d00");
void nv_sem_dtor(CNvSemaphore *s)
{
    sem_dtor(s);
}

void nv_sem_signal(CNvSemaphore *s) __asm__("FUN_08165d60");
void nv_sem_signal(CNvSemaphore *s)
{
    NV_ASSERT(s->m_pThreading->SemaphoreIncrement(s->m_uHandle) == RESULT_OK, s_sem_inc, 174);
}

bool nv_sem_wait(CNvSemaphore *s, unsigned ms) __asm__("FUN_08165dc0");
bool nv_sem_wait(CNvSemaphore *s, unsigned ms)
{
    int er = s->m_pThreading->SemaphoreDecrement(s->m_uHandle, ms);

    if (er == RESULT_OK)
        return true;
    if (er == (int)RESULT_TIMEOUT)
        return false;
    NV_ASSERT(false, s_false, 186);
    return false;
}

unsigned nv_sem_handle(CNvSemaphore *s) __asm__("FUN_08165e40");
unsigned nv_sem_handle(CNvSemaphore *s)
{
    return s->m_uHandle;
}

void nv_thread_ctor2(CNvThread *t, int a, int b) __asm__("FUN_08165e60");
void nv_thread_ctor2(CNvThread *t, int a, int b)
{
    thread_ctor(t, a, b);
}

void nv_thread_ctor(CNvThread *t, int a, int b) __asm__("FUN_08165f20");
void nv_thread_ctor(CNvThread *t, int a, int b)
{
    thread_ctor(t, a, b);
}
