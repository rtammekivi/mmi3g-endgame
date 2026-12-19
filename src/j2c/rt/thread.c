#include "gen.h"
#include "rt.h"
#include <errno.h>
#include <sched.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define RUNNING 0
#define NATIVE 1

struct J2cMonitor {
    pthread_mutex_t m;
    J2cThread *owner;
    int count;
    J2cThread *waiters;
    uint32_t next_free;
};

volatile int j2c_gc_pending;
J2cThread *j2c_threads;
static pthread_mutex_t vm_lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t gc_done = PTHREAD_COND_INITIALIZER;
static pthread_cond_t stopped = PTHREAD_COND_INITIALIZER;
static pthread_cond_t threads_done = PTHREAD_COND_INITIALIZER;
static int nrunning, nondaemon, next_id;

static pthread_mutex_t mon_lock = PTHREAD_MUTEX_INITIALIZER;
#define MCHUNK 1024
static J2cMonitor *mon_chunks[4096];
static uint32_t mon_next = 1, mon_free;

static pthread_mutex_t init_lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t init_cond = PTHREAD_COND_INITIALIZER;

static int prio_base;

static J2cMonitor *mon(uint32_t i)
{
    return &mon_chunks[i / MCHUNK][i % MCHUNK];
}

static void lock_native(J2cThread *t, pthread_mutex_t *m)
{
    if (pthread_mutex_trylock(m) == 0) return;
    j2c_enter_native(t);
    pthread_mutex_lock(m);
    j2c_leave_native(t);
}

void j2c_enter_native(J2cThread *t)
{
    char here;
    int e = errno;
    setjmp(t->regs);
    t->sp = &here;
    pthread_mutex_lock(&vm_lock);
    t->state = NATIVE;
    if (--nrunning == 0 && j2c_gc_pending) pthread_cond_signal(&stopped);
    pthread_mutex_unlock(&vm_lock);
    errno = e;
}

void j2c_leave_native(J2cThread *t)
{
    int e = errno;
    pthread_mutex_lock(&vm_lock);
    while (j2c_gc_pending) pthread_cond_wait(&gc_done, &vm_lock);
    t->state = RUNNING;
    nrunning++;
    pthread_mutex_unlock(&vm_lock);
    errno = e;
}

void j2c_safepoint(J2cThread *t)
{
    j2c_enter_native(t);
    j2c_leave_native(t);
}

int j2c_stop_world(J2cThread *t)
{
    char here;
    setjmp(t->regs);
    t->sp = &here;
    pthread_mutex_lock(&vm_lock);
    if (j2c_gc_pending) {
        t->state = NATIVE;
        nrunning--;
        if (nrunning == 0) pthread_cond_signal(&stopped);
        while (j2c_gc_pending) pthread_cond_wait(&gc_done, &vm_lock);
        t->state = RUNNING;
        nrunning++;
        pthread_mutex_unlock(&vm_lock);
        return 0;
    }
    j2c_gc_pending = 1;
    t->state = NATIVE;
    nrunning--;
    while (nrunning > 0) pthread_cond_wait(&stopped, &vm_lock);
    return 1;
}

void j2c_start_world(J2cThread *t)
{
    j2c_gc_pending = 0;
    t->state = RUNNING;
    nrunning++;
    pthread_cond_broadcast(&gc_done);
    pthread_mutex_unlock(&vm_lock);
}

const void *j2c_jni_table(void);

static void thread_setup(J2cThread *t)
{
    pthread_condattr_t ca;
    t->jni = j2c_jni_table();
    pthread_condattr_init(&ca);
#ifdef CLOCK_MONOTONIC
    pthread_condattr_setclock(&ca, CLOCK_MONOTONIC);
#endif
    pthread_mutex_init(&t->wlock, 0);
    pthread_cond_init(&t->wcond, &ca);
    pthread_condattr_destroy(&ca);
}

static int qnx_prio(int p)
{
    int q = prio_base + p - 5;
    if (q < 1) q = 1;
    if (q > 63) q = 63;
    return q;
}

static void set_prio(pthread_t pt, int p)
{
    struct sched_param sp;
    int policy;
    if (!prio_base) return;
    if (pthread_getschedparam(pt, &policy, &sp)) return;
    sp.sched_priority = qnx_prio(p);
    pthread_setschedparam(pt, policy, &sp);
}

J2cThread *j2c_thread_main(void *top)
{
    J2cThread *t = calloc(1, sizeof *t);
    struct sched_param sp;
    int policy;
    thread_setup(t);
    t->pt = pthread_self();
    t->top = top;
    t->state = RUNNING;
    t->id = ++next_id;
    nrunning = 1;
    j2c_threads = t;
    {
        const char *pr = getenv("J2C_PRIORITIES");
        if ((!pr || atoi(pr)) && !pthread_getschedparam(t->pt, &policy, &sp)) prio_base = sp.sched_priority;
    }
    return t;
}

static jlong now_ns(void)
{
    struct timespec ts;
#ifdef CLOCK_MONOTONIC
    clock_gettime(CLOCK_MONOTONIC, &ts);
#else
    clock_gettime(CLOCK_REALTIME, &ts);
#endif
    return (jlong)ts.tv_sec * 1000000000 + ts.tv_nsec;
}

static jlong after(jlong ms, jint ns)
{
    jlong now = now_ns();
    if (ms >= 0x40000000LL * 1000 - now / 1000000) return 0;
    return now + ms * 1000000 + ns;
}

static void deadline(struct timespec *ts, jlong at)
{
    ts->tv_sec = (time_t)(at / 1000000000);
    ts->tv_nsec = (long)(at % 1000000000);
}

static void throw_interrupted(J2cThread *t)
{
    jobj e = j2c_new_InterruptedException(t);
    if (e) t->exc = e;
}

static void throw_imse(J2cThread *t)
{
    jobj e = j2c_new_IllegalMonitorStateException(t);
    if (e) t->exc = e;
}

static J2cMonitor *inflate(J2cThread *t, jobj o)
{
    uint32_t i;
    (void)t;
    pthread_mutex_lock(&mon_lock);
    i = o->lock;
    if (!i) {
        if (mon_free) {
            i = mon_free;
            mon_free = mon(i)->next_free;
        } else {
            i = mon_next++;
            if (!mon_chunks[i / MCHUNK]) {
                int k;
                if (i / MCHUNK >= sizeof mon_chunks / sizeof mon_chunks[0]) j2c_fatal("too many monitors");
                mon_chunks[i / MCHUNK] = calloc(MCHUNK, sizeof(J2cMonitor));
                for (k = 0; k < MCHUNK; k++) pthread_mutex_init(&mon_chunks[i / MCHUNK][k].m, 0);
            }
        }
        o->lock = i;
    }
    pthread_mutex_unlock(&mon_lock);
    return mon(i);
}

void j2c_monitor_free(jobj o)
{
    J2cMonitor *m = mon(o->lock);
    m->owner = 0;
    m->count = 0;
    m->waiters = 0;
    m->next_free = mon_free;
    mon_free = o->lock;
    o->lock = 0;
}

void j2c_monitor_enter(J2cThread *t, jobj o)
{
    J2cMonitor *m = o->lock ? mon(o->lock) : inflate(t, o);
    if (m->owner == t) {
        m->count++;
        return;
    }
    lock_native(t, &m->m);
    m->owner = t;
    m->count = 1;
}

void j2c_monitor_exit(J2cThread *t, jobj o)
{
    J2cMonitor *m;
    if (!o->lock || (m = mon(o->lock))->owner != t) {
        throw_imse(t);
        return;
    }
    if (--m->count == 0) {
        m->owner = 0;
        pthread_mutex_unlock(&m->m);
    }
}

int j2c_holds_lock(J2cThread *t, jobj o)
{
    return o->lock && mon(o->lock)->owner == t;
}

static int wait_flag(J2cThread *t, int *flag, jlong until)
{
    struct timespec ts;
    int timed_out = 0;
    pthread_mutex_lock(&t->wlock);
    if (until) deadline(&ts, until);
    while (!*flag && !t->interrupted && !timed_out) {
        if (until) {
            int e = pthread_cond_timedwait(&t->wcond, &t->wlock, &ts);
            timed_out = e && e != EINTR;
        }
        else pthread_cond_wait(&t->wcond, &t->wlock);
    }
    pthread_mutex_unlock(&t->wlock);
    return timed_out;
}

void j2c_monitor_wait(J2cThread *t, jobj o, jlong ms, jint ns)
{
    J2cMonitor *m;
    J2cThread **w;
    int count;
    jlong until = 0;
    if (!o->lock || (m = mon(o->lock))->owner != t) {
        throw_imse(t);
        return;
    }
    if (ms < 0 || ns < 0 || ns > 999999) {
        jobj e = j2c_new_IllegalArgumentException(t);
        if (e) t->exc = e;
        return;
    }
    pthread_mutex_lock(&t->wlock);
    if (t->interrupted) {
        t->interrupted = 0;
        pthread_mutex_unlock(&t->wlock);
        throw_interrupted(t);
        return;
    }
    t->notified = 0;
    t->wait_mon = m;
    pthread_mutex_unlock(&t->wlock);
    if (ms || ns) until = after(ms, ns);
    t->wnext = 0;
    for (w = &m->waiters; *w; w = &(*w)->wnext) ;
    *w = t;
    count = m->count;
    m->owner = 0;
    m->count = 0;
    j2c_enter_native(t);
    pthread_mutex_unlock(&m->m);
    wait_flag(t, &t->notified, until);
    pthread_mutex_lock(&m->m);
    j2c_leave_native(t);
    for (w = &m->waiters; *w; w = &(*w)->wnext)
        if (*w == t) {
            *w = t->wnext;
            break;
        }
    m->owner = t;
    m->count = count;
    pthread_mutex_lock(&t->wlock);
    t->wait_mon = 0;
    if (!t->notified && t->interrupted) {
        t->interrupted = 0;
        pthread_mutex_unlock(&t->wlock);
        throw_interrupted(t);
        return;
    }
    pthread_mutex_unlock(&t->wlock);
}

void j2c_monitor_notify(J2cThread *t, jobj o, int all)
{
    J2cMonitor *m;
    if (!o->lock || (m = mon(o->lock))->owner != t) {
        throw_imse(t);
        return;
    }
    while (m->waiters) {
        J2cThread *w = m->waiters;
        m->waiters = w->wnext;
        pthread_mutex_lock(&w->wlock);
        w->notified = 1;
        pthread_cond_signal(&w->wcond);
        pthread_mutex_unlock(&w->wlock);
        if (!all) break;
    }
}

void j2c_thread_sleep(J2cThread *t, jlong ms, jint ns)
{
    int never = 0;
    if (ms < 0 || ns < 0 || ns > 999999) {
        jobj e = j2c_new_IllegalArgumentException(t);
        if (e) t->exc = e;
        return;
    }
    j2c_enter_native(t);
    if (ms || ns) wait_flag(t, &never, after(ms, ns));
    else sched_yield();
    j2c_leave_native(t);
    pthread_mutex_lock(&t->wlock);
    if (t->interrupted) {
        t->interrupted = 0;
        pthread_mutex_unlock(&t->wlock);
        throw_interrupted(t);
        return;
    }
    pthread_mutex_unlock(&t->wlock);
}

void j2c_thread_yield(J2cThread *t)
{
    j2c_enter_native(t);
    sched_yield();
    j2c_leave_native(t);
}

void j2c_thread_interrupt(J2cThread *target)
{
    pthread_mutex_lock(&target->wlock);
    target->interrupted = 1;
    pthread_cond_signal(&target->wcond);
    pthread_mutex_unlock(&target->wlock);
}

int j2c_thread_interrupted(J2cThread *target, int clear)
{
    int r;
    pthread_mutex_lock(&target->wlock);
    r = target->interrupted;
    if (clear) target->interrupted = 0;
    pthread_mutex_unlock(&target->wlock);
    return r;
}

void j2c_thread_set_priority(J2cThread *target, int p)
{
    set_prio(target->pt, p);
}

static void unlink_thread(J2cThread *t)
{
    J2cThread **p;
    pthread_mutex_lock(&vm_lock);
    for (p = &j2c_threads; *p; p = &(*p)->next)
        if (*p == t) {
            *p = t->next;
            break;
        }
    if (!t->daemon && t != j2c_main_thread) {
        nondaemon--;
        pthread_cond_broadcast(&threads_done);
    }
    pthread_mutex_unlock(&vm_lock);
}

void j2c_thread_end(J2cThread *t)
{
    j2c_enter_native(t);
    unlink_thread(t);
}

void j2c_wait_nondaemon(J2cThread *t)
{
    j2c_enter_native(t);
    pthread_mutex_lock(&vm_lock);
    while (nondaemon > 0) pthread_cond_wait(&threads_done, &vm_lock);
    pthread_mutex_unlock(&vm_lock);
    j2c_leave_native(t);
}

static void *thread_start(void *arg)
{
    J2cThread *t = arg;
    char top;
    pthread_mutex_lock(&vm_lock);
    t->top = &top;
    t->sp = &top;
    pthread_mutex_unlock(&vm_lock);
    j2c_leave_native(t);
    if (t->body) t->body(t);
    else j2c_thread_run(t);
    j2c_thread_end(t);
    pthread_mutex_destroy(&t->wlock);
    pthread_cond_destroy(&t->wcond);
    free(t->jlocal);
    free(t);
    return 0;
}

static size_t stack_size(void)
{
    const char *s = getenv("J2C_STACK_KB");
    return (size_t)(s ? atoi(s) : 256) << 10;
}

J2cThread *j2c_thread_start(J2cThread *t, jobj jthread, int daemon, int prio)
{
    return j2c_thread_spawn(t, jthread, 0, daemon, prio);
}

J2cThread *j2c_thread_spawn(J2cThread *t, jobj jthread, void (*body)(J2cThread *), int daemon, int prio)
{
    J2cThread *n = calloc(1, sizeof *n);
    pthread_attr_t a;
    int r;
    thread_setup(n);
    n->body = body;
    n->jthread = jthread;
    n->daemon = daemon;
    n->state = NATIVE;
    pthread_mutex_lock(&vm_lock);
    n->id = ++next_id;
    n->next = j2c_threads;
    j2c_threads = n;
    if (!daemon) nondaemon++;
    pthread_mutex_unlock(&vm_lock);
    pthread_attr_init(&a);
    pthread_attr_setstacksize(&a, stack_size());
    pthread_attr_setdetachstate(&a, PTHREAD_CREATE_DETACHED);
    if (prio_base) {
        struct sched_param sp;
        int policy;
        pthread_getschedparam(pthread_self(), &policy, &sp);
        sp.sched_priority = qnx_prio(prio);
        pthread_attr_setinheritsched(&a, PTHREAD_EXPLICIT_SCHED);
        pthread_attr_setschedpolicy(&a, policy);
        pthread_attr_setschedparam(&a, &sp);
    }
    r = pthread_create(&n->pt, &a, thread_start, n);
    pthread_attr_destroy(&a);
    (void)t;
    if (r) {
        unlink_thread(n);
        free(n);
        return 0;
    }
    return n;
}

int j2c_init_begin(J2cThread *t, J2cClass *c)
{
    int st;
    j2c_enter_native(t);
    pthread_mutex_lock(&init_lock);
    while (c->init_state == 1 && c->init_thread != t) pthread_cond_wait(&init_cond, &init_lock);
    st = c->init_state;
    if (st == 0) {
        c->init_state = 1;
        c->init_thread = t;
    }
    pthread_mutex_unlock(&init_lock);
    j2c_leave_native(t);
    return st;
}

void j2c_init_end(J2cThread *t, J2cClass *c, int st)
{
    j2c_enter_native(t);
    pthread_mutex_lock(&init_lock);
    c->init_state = st;
    c->init_thread = 0;
    pthread_cond_broadcast(&init_cond);
    pthread_mutex_unlock(&init_lock);
    j2c_leave_native(t);
}
