/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c pthread_mutex_destroy=0x08045c3c pthread_mutex_init=0x08045d14 pthread_cond_init=0x0804581c pthread_cond_signal=0x08045024 pthread_cond_destroy=0x08045cb4 pthread_create=0x08045090 pthread_join=0x08045dc8 pthread_self=0x08045ba0 pthread_getschedparam=0x080454d4 pthread_setschedparam=0x08045648 sched_get_priority_min=0x08045834 sched_get_priority_max=0x080457b0 pthread_attr_init=0x080450c0 pthread_attr_destroy=0x08045078 pthread_attr_setinheritsched=0x08045600 pthread_mutexattr_init=0x08045bc4 pthread_mutexattr_setrecursive=0x08045bd0 pthread_mutexattr_destroy=0x08045288 gettimeofday=0x0804590c __udivdi3_i4=0x08045bac _Znwj=0x08045c60 _ZdlPv=0x08045420 */
#include <map>
int nv_pthread_mutex_lock(void *m) __asm__("pthread_mutex_lock");
int nv_pthread_mutex_unlock(void *m) __asm__("pthread_mutex_unlock");
int nv_pthread_mutex_destroy(void *m) __asm__("pthread_mutex_destroy");
int nv_pthread_mutex_init(void *m, void *a) __asm__("pthread_mutex_init");
int nv_pthread_cond_init(void *c, void *a) __asm__("pthread_cond_init");
int nv_pthread_cond_signal(void *c) __asm__("pthread_cond_signal");
int nv_pthread_cond_destroy(void *c) __asm__("pthread_cond_destroy");
int nv_pthread_create(int *tid, void *attr, void *(*fn)(void *), void *arg) __asm__("pthread_create");
int nv_pthread_join(int tid, void **ret) __asm__("pthread_join");
int nv_pthread_self(void) __asm__("pthread_self");
int nv_pthread_getschedparam(int tid, int *policy, void *param) __asm__("pthread_getschedparam");
int nv_pthread_setschedparam(int tid, int policy, const void *param) __asm__("pthread_setschedparam");
int nv_sched_get_priority_min(int policy) __asm__("sched_get_priority_min");
int nv_sched_get_priority_max(int policy) __asm__("sched_get_priority_max");
int nv_pthread_attr_init(void *a) __asm__("pthread_attr_init");
int nv_pthread_attr_destroy(void *a) __asm__("pthread_attr_destroy");
int nv_pthread_attr_setinheritsched(void *a, int v) __asm__("pthread_attr_setinheritsched");
int nv_pthread_mutexattr_init(void *a) __asm__("pthread_mutexattr_init");
int nv_pthread_mutexattr_setrecursive(void *a, int v) __asm__("pthread_mutexattr_setrecursive");
int nv_pthread_mutexattr_destroy(void *a) __asm__("pthread_mutexattr_destroy");

struct nv_timeval {
    long tv_sec;
    long tv_usec;
};

int nv_gettimeofday(nv_timeval *tv, void *tz) __asm__("gettimeofday");

struct nv_sched_param {
    int sched_priority;
    int sched_curpriority;
    int reserved[8];
};

struct NvMutex {
    char attr[32];
    char mutex[8];
};

struct NvTimer {
    char cond[8];
    char mutex[8];
    int thread;
    unsigned long long next;
    unsigned int period;
    int stop;
    int (*cb)(void *arg);
    void *arg;
};

struct NvThreadInfo {
    void *(*fn)(void *arg);
    void *arg;
    int tid;
    char attr[76];
    int prio;
};

struct NvStopwatch {
    char pad[24];
    unsigned start;
};

typedef std::pair<const int, NvThreadInfo *> nv_thread_pair;
typedef std::_Rb_tree<int, nv_thread_pair, std::_Select1st<nv_thread_pair>, std::less<int>, std::allocator<nv_thread_pair> > nv_thread_tree_base;

struct nv_thread_tree : nv_thread_tree_base {
    iterator lower_bound_(const int &k) __asm__("FUN_081648c0");
    iterator insert_unique_(iterator position, const value_type &v) __asm__("FUN_08164900");
    iterator find_(const int &k) __asm__("FUN_08164a20");
    size_type erase_(const int &k) __asm__("FUN_08164aa0");

    iterator find(const int &k)
    {
        return find_(k);
    }

    iterator insert_(iterator position, const value_type &x)
    {
        return insert_unique_(position, x);
    }

    NvThreadInfo *&operator[](const int &k)
    {
        iterator i = lower_bound_(k);
        if (i == end() || key_comp()(k, (*i).first))
            i = insert_(i, value_type(k, (NvThreadInfo *)0));
        return (*i).second;
    }
};

struct CNvThreadingQnx;

struct CNvThreadingQnxVt {
    void *v[18];
    int (*thread_set_priority)(CNvThreadingQnx *t, int tid, int prio);
};

struct CNvThreadingQnx {
    CNvThreadingQnxVt *vt;
    char mutex[8];
    nv_thread_tree threads;
    int x24;
    int policy;
    int prio_min;
    int prio_max;
    int prio_base;
    int nv_timer_create(NvTimer **pt, int (*cb)(void *), void *arg, unsigned delay, unsigned period) __asm__("FUN_081640e0");
    int nv_timer_destroy(NvTimer **pt) __asm__("FUN_081641c0");
    int nv_thread_create(int *ptid, void *(*fn)(void *), void *arg, int prio) __asm__("FUN_08164260");
    int nv_thread_get_priority(int tid, int *out) __asm__("FUN_08164400");
    int nv_thread_set_priority(int tid, int prio) __asm__("FUN_081644a0");
    int nv_thread_join(int *ptid) __asm__("FUN_08164560");
    int nv_thread_self() __asm__("FUN_08164660");
    NvThreadInfo *lookup(int tid)
    {
        nv_pthread_mutex_lock(mutex);
        nv_thread_tree::iterator it = threads.find(tid);
        NvThreadInfo *ti;
        if (it == threads.end())
            ti = 0;
        else
            ti = (*it).second;
        nv_pthread_mutex_unlock(mutex);
        return ti;
    }
    int nv_mutex_create(NvMutex **pm, int recursive) __asm__("FUN_08164780");
    int nv_identity(int x) __asm__("FUN_08164820");
};

void *nv_timer_thread(void *arg) __asm__("FUN_08163fc0");
unsigned long long nv_get_ms(void) __asm__("FUN_08164680");

extern unsigned long long nv_last_ms __asm__("d_08382384");

int CNvThreadingQnx::nv_thread_join(int *ptid)
{
    int tid = *ptid;

    nv_pthread_mutex_lock(this->mutex);
    nv_thread_tree::iterator it = this->threads.find(tid);
    if (__builtin_expect(it == this->threads.end(), 0)) {
        nv_pthread_mutex_unlock(this->mutex);
        return 0x80000016;
    }
    NvThreadInfo *ti = (*it).second;
    nv_pthread_mutex_unlock(this->mutex);
    int r = nv_pthread_join(ti->tid, 0);
    if (__builtin_expect(r, 0))
        return 0x80000016;
    nv_pthread_attr_destroy(ti->attr);
    nv_pthread_mutex_lock(this->mutex);
    this->threads.erase_(tid);
    nv_pthread_mutex_unlock(this->mutex);
    delete ti;
    *ptid = r;
    return 0;
}

int CNvThreadingQnx::nv_thread_self()
{
    return nv_pthread_self();
}

unsigned long long nv_get_ms(void)
{
    nv_timeval tv;

    nv_gettimeofday(&tv, 0);
    unsigned long long now = (unsigned long long)(unsigned long)tv.tv_sec * 1000 + (unsigned long long)tv.tv_usec / 1000;
    if (nv_last_ms > now && nv_last_ms - now < 1000)
        now = nv_last_ms;
    nv_last_ms = now;
    return now;
}

unsigned nv_stopwatch_elapsed(NvStopwatch *s) __asm__("FUN_08164720");
unsigned nv_stopwatch_elapsed(NvStopwatch *s)
{
    unsigned long long d = nv_get_ms() - s->start;
    return d;
}

void nv_stopwatch_set(NvStopwatch *s, unsigned v) __asm__("FUN_08164740");
void nv_stopwatch_set(NvStopwatch *s, unsigned v)
{
    s->start = (unsigned)nv_get_ms() - v;
}

int CNvThreadingQnx::nv_mutex_create(NvMutex **pm, int recursive)
{
    *pm = 0;
    NvMutex *m = new NvMutex;
    if (!m)
        return 0x80000015;
    if (nv_pthread_mutexattr_init(m->attr) == 0) {
        if ((!recursive || nv_pthread_mutexattr_setrecursive(m->attr, 2) == 0) && nv_pthread_mutex_init(m->mutex, m->attr) == 0) {
            *pm = m;
            return 0;
        }
        nv_pthread_mutexattr_destroy(m->attr);
    }
    delete m;
    return 0x80000015;
}

int CNvThreadingQnx::nv_identity(int x)
{
    return x;
}

void nv_threading_dtor(CNvThreadingQnx *t) __asm__("FUN_081634e0");
extern CNvThreadingQnx nv_threading_obj __asm__("d_08382358");

void nv_threading_tcf(void) __asm__("FUN_08164840");
void nv_threading_tcf(void)
{
    nv_threading_dtor(&nv_threading_obj);
}
