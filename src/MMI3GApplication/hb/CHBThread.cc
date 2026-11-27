/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBEventC1Eii=0x08084800 _ZN8CHBEventD1Ev=0x08084844 _ZN9CHBThreadD1Ev=0x08083328 _ZdlPv=0x0807e414 _Znwj=0x0807e738 memset=0x0804b7cc __tls=0x0804a908 SyncMutexLock_r=0x0804aeb8 SyncMutexUnlock_r=0x0804a8d0 pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 pthread_cond_signal=0x08048ee4 pthread_cond_wait=0x0804c7e0 pthread_mutex_trylock=0x0804c94c pthread_join=0x0804d0a0 pthread_getschedparam=0x0804a4fc pthread_setschedparam=0x0804aba8 pthread_self=0x0804c3f0 pthread_attr_init=0x08049210 pthread_attr_destroy=0x08049088 pthread_attr_setinheritsched=0x0804aa58 pthread_attr_setschedpolicy=0x0804caf0 pthread_attr_setstacksize=0x0804b078 pthread_create=0x0804914c __get_errno_ptr=0x0804acc0 */
void hbFatal(int code, const char *fmt, ...) __asm__("FUN_08082470");
extern const char msgSetPriorityFailed[] __asm__("s_093d6364");

struct sync_t {
    int count;
    unsigned owner;
};

struct pthread_cond_t {
    int count;
    unsigned owner;
};

struct sched_param {
    int sched_priority;
    int sched_curpriority;
    int reserved[8];
};

struct pthread_attr_t {
    int flags;
    unsigned stacksize;
    void *stackaddr;
    void (*exitfunc)(void *status);
    int policy;
    sched_param param;
    unsigned guardsize;
    unsigned prealloc;
    int spare[2];
};

struct _thread_local_storage {
    int m_0[7];
    unsigned owner;
};

extern "C" {
_thread_local_storage *__tls() __attribute__((__const__));
int SyncMutexLock_r(sync_t *sync);
int SyncMutexUnlock_r(sync_t *sync);
int pthread_mutex_lock(sync_t *mutex);
int pthread_mutex_unlock(sync_t *mutex);
int pthread_cond_signal(pthread_cond_t *cond);
int pthread_cond_wait(pthread_cond_t *cond, sync_t *mutex);
int pthread_mutex_trylock(sync_t *mutex);
int pthread_join(int tid, void **status);
int pthread_getschedparam(int tid, int *policy, sched_param *param);
int pthread_setschedparam(int tid, int policy, const sched_param *param);
int pthread_self();
int pthread_attr_init(pthread_attr_t *attr);
int pthread_attr_destroy(pthread_attr_t *attr);
int pthread_attr_setinheritsched(pthread_attr_t *attr, int inherit);
int pthread_attr_setschedpolicy(pthread_attr_t *attr, int policy);
int pthread_attr_setstacksize(pthread_attr_t *attr, unsigned size);
int pthread_create(int *tid, const pthread_attr_t *attr, void *(*entry)(void *), void *arg);
int *__get_errno_ptr() __attribute__((__const__));
void *memset(void *dst, int c, unsigned n);
}

static __inline__ unsigned __attribute__((__unused__))
_mux_smp_cmpxchg(volatile unsigned *__dst, unsigned __cmp, unsigned __src)
{
    unsigned __res;

    __asm__ __volatile__(
        "mova	1f,r0;"
        ".balignw 4, 0x9;"
        "mov	#2f-1f,r1;"
        "add	#-1,r15;"
        "1:;"
        "mov.l	@%1,%0;"
        "cmp/eq	%0,%2;"
        "bf	2f;"
        "mov.l	%3,@%1;"
        "2:;"
        "add 	#1,r15;"
        : "=&r" (__res)
        : "r" (__dst), "r" (__cmp), "r" (__src)
        : "r0", "r1", "cc", "memory");
    return __res;
}

static __inline__ unsigned __attribute__((__unused__))
_mux_smp_xchg(volatile unsigned *__dst, unsigned __new)
{
    unsigned __res;

    __asm__ __volatile__(
        "mova	1f,r0;"
        ".balignw 4, 0x9;"
        "mov	#2f-1f,r1;"
        "add	#-1,r15;"
        "1:;"
        "mov.l 	@%1,%0;"
        "mov.l	%2,@%1;"
        "2:;"
        "add 	#1,r15;"
        : "=&r" (__res)
        : "r" (__dst), "r" (__new)
        : "r0", "r1", "memory");
    return __res;
}

#define _mutex_lock(__m) (_mux_smp_cmpxchg(&(__m)->owner, 0, __tls()->owner) ? SyncMutexLock_r(__m) : 0)
#define _mutex_unlock(__m) ((_mux_smp_xchg(&(__m)->owner, 0) & 0x80000000) ? ({ __asm__ __volatile__("nop" : : : "memory"); }), SyncMutexUnlock_r((__m)) : 0)

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFileThread[] __asm__("s_093d5ffc");

class CHBMutex {
public:
    void lock() __asm__("FUN_0806b8b0");
    void unlock() __asm__("FUN_0806b908");

private:
    sync_t m_sync;
};

class CHBSemaphore {
public:
    int wait(int timeout) __asm__("FUN_080804bc");
    void post() __asm__("FUN_08080678");

private:
    int m_0;
    sync_t m_mutex;
    pthread_cond_t m_cond;
    unsigned m_count;
    unsigned m_max;
    int m_waiting;
};

class CHBEvent : public CHBSemaphore {
public:
    CHBEvent(int count, int max);
    ~CHBEvent();
};

class CHBThread;

struct CHBThreadContext;

class CHBRunnable {
public:
    virtual void fn0();
    virtual void fn1();
    virtual void fn2();
    virtual void cancel();
    void run(CHBThread *thread) __asm__("FUN_08082f50");

    CHBThreadContext *m_context;
};

struct CHBThreadStart {
    CHBEvent *m_started;
    void *m_arg;
    CHBThread *m_thread;
    void *m_entry;
};

class CHBThread {
public:
    ~CHBThread();
    int start(CHBThreadStart *args) __asm__("FUN_08080d9c");
    int setPriority(int priority) __asm__("FUN_08081058");
    int join() __asm__("FUN_08080fcc");
    void run(CHBRunnable *runnable) __asm__("FUN_08083618");
    int priority() __asm__("FUN_08081014");
    void init(void *y, void *x, int priority, int a, const int &b, int c, int d, int e, int id) __asm__("FUN_080831cc");

    char m_pad0[68];
    CHBThread *m_next;
    CHBSemaphore m_exit;
    CHBEvent *m_started;
    int m_tid;
    char m_pad70[124 - 112];
    int m_finished;
    char m_pad80[136 - 128];
    CHBMutex m_runnableLock;
    CHBRunnable *m_runnable;
    char m_pad94[168 - 148];
    unsigned short m_id;
    char m_padaa[176 - 170];
    int m_priority;
    unsigned m_stackSize;
    char m_padb8[276 - 184];
    int m_hasPriority;
    int m_slots[1];
};

class CHBThreadFactory {
public:
    virtual int allocate(const char *name);
    virtual void *stack(int id);
    virtual void *context(const char *name);
};

class CHBThreadManager {
public:
    CHBThread *find(unsigned short id) __asm__("FUN_08096200");
    CHBThread *take(unsigned short id) __asm__("FUN_0809623c");
    CHBThread **slot(unsigned short id) __asm__("FUN_08096184");
    void add(CHBThread *thread) __asm__("FUN_080961b8");
    void remove(CHBThread *thread) __asm__("FUN_080961d0");

    CHBThread *m_main;
    int m_4;
    CHBThread *m_threads;
    CHBMutex m_lock;
    int m_14;
    int m_18;
    int m_1c;
    int m_20;
    int m_24;
    CHBThreadFactory *m_28;
    int get14() const { return m_14; }
    int get18() const { return m_18; }
    int get1c() const { return m_1c; }
    int get20() const { return m_20; }
    int get24() const { return m_24; }
    CHBThreadFactory *get28() const { return m_28; }
};

inline int hbIsThreadId(unsigned short id) { return id != 0x7fff && id != 0xffff; }

extern CHBThreadManager *g_threadManager __asm__("d_09a31870");

CHBThread *hbCreateThreadObject(const char *name, int a, const int &b, int c, int d, int e, CHBThreadFactory *f) __asm__("FUN_080833f0");
int hbThreadPriority(unsigned short id) __asm__("FUN_0808380c");
CHBThread *hbCurrentThread() __asm__("FUN_08080fa0");
int hbMapPriority(int priority) __asm__("FUN_0807f618");
void *hbThreadEntry(void *arg) __asm__("FUN_08080d40");
extern int g_threadSlots __asm__("d_09a31864");
void *operator new(unsigned size);
void operator delete(void *p);
unsigned hbCreateThread(void *entry, void *arg, const char *name) __asm__("FUN_080834e8");
int hbCancelThread(unsigned short id) __asm__("FUN_080836a4");

unsigned hbCreateThread(void *entry, void *arg, const char *name)
{
    unsigned id = 0x7fff;
    CHBThreadManager *mgr = g_threadManager;
    if (mgr != 0) {
        CHBThread *thread = hbCreateThreadObject(name, mgr->get1c(), mgr->get18(), mgr->get20(), mgr->get14(), mgr->get24(), mgr->get28());
        if (thread != 0) {
            CHBEvent started(0, 0);
            CHBThreadStart args;
            args.m_arg = arg;
            args.m_entry = entry;
            args.m_thread = thread;
            args.m_started = &started;
            thread->m_started = &started;
            mgr->m_lock.lock();
            bool known = mgr->find(thread->m_id) != 0;
            if (!known)
                mgr->add(thread);
            mgr->m_lock.unlock();
            if (!known && thread->start(&args) != 0) {
                id = thread->m_id;
                started.wait(-1);
            } else {
                mgr->m_lock.lock();
                mgr->remove(thread);
                mgr->m_lock.unlock();
                delete thread;
            }
        }
    }
    return id;
}

void CHBThread::run(CHBRunnable *runnable)
{
    m_runnable = runnable;
    CHBEvent *started = m_started;
    m_started = 0;
    if (started != 0)
        started->post();
    if (m_hasPriority != 0) {
        if (setPriority(m_priority) == 0)
            hbFatal(0, msgSetPriorityFailed);
    }
    runnable->run(this);
    m_finished = 1;
    m_exit.wait(-1);
    m_runnable = 0;
}

int hbCancelThread(unsigned short id)
{
    int result = 0;
    CHBThreadManager *mgr = g_threadManager;
    if (hbIsThreadId(id) && mgr != 0) {
        mgr->m_lock.lock();
        CHBThread *thread = mgr->take(id);
        mgr->m_lock.unlock();
        if (thread != 0) {
            thread->m_runnableLock.lock();
            if (thread->m_runnable != 0)
                thread->m_runnable->cancel();
            thread->m_runnableLock.unlock();
            thread->m_exit.post();
            result = thread->join();
            if (result != 0) {
                delete thread;
            } else {
                mgr->m_lock.lock();
                mgr->add(thread);
                mgr->m_lock.unlock();
            }
        }
    }
    return result;
}

void CHBMutex::lock()
{
    _mutex_lock(&m_sync);
}

void CHBMutex::unlock()
{
    _mutex_unlock(&m_sync);
}

unsigned long long hbDeadline(int ms) __asm__("FUN_08080a58");
int hbTimeoutAt(unsigned long long deadline, int flags) __asm__("FUN_08080a3c");
int hbTimeoutPending() __asm__("FUN_08080ab8");
int hbErrno() __asm__("FUN_08080a04");
void hbSetErrno(int err) __asm__("FUN_08080a1c");

int CHBSemaphore::wait(int timeout)
{
    int err;
    if (timeout == -1) {
        err = pthread_mutex_lock(&m_mutex);
        if (err == 0) {
            while (m_count == 0) {
                m_waiting++;
                err = pthread_cond_wait(&m_cond, &m_mutex);
                m_waiting--;
                if (err != 0)
                    break;
            }
            if (err == 0) {
                m_count--;
                err = pthread_mutex_unlock(&m_mutex);
            } else
                pthread_mutex_lock(&m_mutex);
        }
    } else if (timeout <= 0) {
        err = pthread_mutex_trylock(&m_mutex);
        if (err == 0) {
            if (m_count != 0)
                m_count--;
            else
                err = 11;
            int rc = pthread_mutex_unlock(&m_mutex);
            if (rc != 0)
                err = rc;
        }
    } else {
        unsigned long long deadline = hbDeadline(timeout);
        if (deadline == 0 || !hbTimeoutAt(deadline, 0x2000)) {
            err = *__get_errno_ptr();
            if (err != 0)
                goto done;
        }
        err = pthread_mutex_lock(&m_mutex);
        if (err != 0)
            goto done;
        while (m_count == 0) {
            m_waiting++;
            if (hbTimeoutAt(deadline, 0x6000) || (err = *__get_errno_ptr()) == 0)
                err = pthread_cond_wait(&m_cond, &m_mutex);
            m_waiting--;
            if (err != 0)
                goto unlock;
        }
        m_count--;
    unlock:
        int result = err;
        int rc = pthread_mutex_unlock(&m_mutex);
        if (rc != 0) {
            int replace = err == 260 || err == 0;
            if (replace)
                err = rc;
        }
        if (result == 22 && !hbTimeoutPending()) {
            int replace = err == 0 || err == 260;
            if (replace)
                err = hbErrno();
        }
    }
done:
    hbSetErrno(err);
    return err == 0;
}

void CHBSemaphore::post()
{
    if (pthread_mutex_lock(&m_mutex) == 0) {
        int signal = 0;
        if (m_count < m_max) {
            m_count++;
            if (m_waiting != 0)
                signal = 1;
        }
        pthread_mutex_unlock(&m_mutex);
        if (signal) {
            pthread_cond_signal(&m_cond);
            signal = 0;
        }
    }
}

int CHBThread::join()
{
    int err;
    do
        err = pthread_join(m_tid, 0);
    while (err == 4);
    int ok = err == 0;
    if (ok)
        m_tid = 0;
    *__get_errno_ptr() = err;
    return ok;
}

int CHBThread::setPriority(int priority)
{
    int ok = 0;
    sched_param param;
    int policy;
    if (pthread_getschedparam(m_tid, &policy, &param) != 0)
        hbAssertFailed(227, sourceFileThread);
    else {
        param.sched_priority = (unsigned char)priority;
        if (pthread_setschedparam(m_tid, policy, &param) != 0)
            hbAssertFailed(234, sourceFileThread);
        else
            ok = 1;
    }
    return ok;
}

int CHBThread::start(CHBThreadStart *args)
{
    pthread_attr_t attr;
    sched_param param;
    int policy;
    int err = pthread_getschedparam(pthread_self(), &policy, &param);
    pthread_attr_init(&attr);
    if (err == 0 && (err = pthread_attr_setinheritsched(&attr, 2)) == 0 && (err = pthread_attr_setschedpolicy(&attr, 2)) == 0) {
        attr.param.sched_priority = m_priority;
        if (param.sched_priority > m_priority) {
            attr.param.sched_priority = param.sched_priority;
            m_hasPriority = 1;
        }
        if ((err = pthread_attr_setstacksize(&attr, m_stackSize)) == 0) {
            do
                err = pthread_create(&m_tid, &attr, hbThreadEntry, args);
            while (err == 4);
        }
    }
    pthread_attr_destroy(&attr);
    *__get_errno_ptr() = err;
    return err == 0;
}

void CHBRunnable::run(CHBThread *thread)
{
    m_context = thread ? (CHBThreadContext *)((char *)thread + 216) : 0;
    fn2();
    m_context = 0;
}

void CHBThreadManager::add(CHBThread *thread)
{
    thread->m_next = m_threads;
    m_threads = thread;
}

void CHBThreadManager::remove(CHBThread *thread)
{
    CHBThread **p = slot(thread->m_id);
    if (*p == thread)
        *p = (*p)->m_next;
}

CHBThread *CHBThreadManager::find(unsigned short id)
{
    CHBThread *thread = *slot(id);
    if (thread == 0) {
        if (m_main->m_id == id)
            thread = m_main;
    }
    return thread;
}

int hbThreadPriority(unsigned short id)
{
    int priority = -1;
    if (id == 0xffff) {
        CHBThread *thread = hbCurrentThread();
        if (thread != 0)
            priority = thread->priority();
    } else {
        CHBThreadManager *mgr = g_threadManager;
        if (mgr != 0) {
            mgr->m_lock.lock();
            CHBThread *thread = mgr->find(id);
            if (thread != 0)
                priority = thread->priority();
            mgr->m_lock.unlock();
        }
    }
    return priority;
}

static inline int hbHasSlots(int x)
{
    if (x != 0)
        return 1;
    return 0;
}

CHBThread *hbCreateThreadObject(const char *name, int a, const int &b, int c, int d, int e, CHBThreadFactory *f)
{
    CHBThread *thread = 0;
    int slots = g_threadSlots;
    int id = f->allocate(name);
    if (id != 0x7fff) {
        void *x = f->stack(id);
        if (x != 0) {
            void *y = f->context(name);
            int n = slots - hbHasSlots(slots);
            thread = (CHBThread *)operator new(sizeof(CHBThread) + n * sizeof(int));
            if (thread != 0) {
                int priority = hbMapPriority(a);
                if (priority != 0x7fffffff) {
                    thread->init(y, x, priority, a, b, c, d, e, id);
                    memset(thread->m_slots, 0, (n + 1) * sizeof(int));
                } else {
                    operator delete(thread);
                    thread = 0;
                }
            }
        }
    }
    return thread;
}
