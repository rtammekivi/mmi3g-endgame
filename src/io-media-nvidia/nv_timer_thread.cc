/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: pthread_mutex_lock=0x08045c48 pthread_mutex_trylock=0x08045c90 pthread_mutex_unlock=0x08045a5c pthread_mutex_destroy=0x08045c3c pthread_mutexattr_destroy=0x08045288 _ZdlPv=0x08045420 _Znwj=0x08045c60 pthread_mutex_init=0x08045d14 pthread_cond_init=0x0804581c gettimeofday=0x0804590c pthread_cond_timedwait=0x08045de0 pthread_cond_wait=0x08045c54 pthread_cond_signal=0x08045024 pthread_cond_destroy=0x08045cb4 pthread_cond_broadcast=0x080455dc __udivdi3_i4=0x08045bac */
extern "C" int pthread_mutex_lock(void *m);
extern "C" int pthread_mutex_trylock(void *m);
extern "C" int pthread_mutex_unlock(void *m);
extern "C" int pthread_mutex_destroy(void *m);
extern "C" int pthread_mutex_init(void *m, void *a);
extern "C" int pthread_mutexattr_destroy(void *a);
extern "C" int pthread_cond_init(void *c, void *a);
extern "C" int pthread_cond_wait(void *c, void *m);
extern "C" int pthread_cond_timedwait(void *c, void *m, void *ts);
extern "C" int pthread_cond_signal(void *c);
extern "C" int pthread_cond_broadcast(void *c);
extern "C" int pthread_cond_destroy(void *c);

struct timeval_ {
    long tv_sec;
    long tv_usec;
};

struct timespec_ {
    long tv_sec;
    long tv_nsec;
};

extern "C" int gettimeofday(timeval_ *tv, void *tz);

struct NvMutex {
    char attr[32];
    char mutex[8];
};

struct NvEvent {
    char cond[8];
    char mutex[8];
    int signaled;
    int manual;
};

struct NvSem {
    char cond[8];
    char mutex[8];
    unsigned int max;
    unsigned int count;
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

unsigned long long nv_get_ms(void) __asm__("FUN_08164680");

struct CNvThreadingQnx {
    virtual int v0(NvMutex *m);
    virtual int v1(NvMutex *m);
    virtual int v2(NvMutex *m);
    virtual int v3(NvMutex *m);
    virtual int v4(NvMutex **m);
    virtual int v5(NvEvent **e, int manual, int signaled);
    virtual int v6(NvEvent *e, unsigned int ms);
    virtual int set(NvEvent *e);
    virtual int reset(NvEvent *e);
    virtual int v9();
    virtual int v10();
    virtual int v11();
    virtual int v12();
    virtual int v13();
    virtual int v14();
    virtual int v15();
    virtual int v16();
    virtual int v17();
    virtual int v18();
    virtual int v19();
    virtual int v20();
    virtual int v21();
    virtual int v22();
    virtual int v23();
    virtual int v24();
    virtual int lock(NvMutex *m, int wait);
};

static inline void nv_ms_to_ts(unsigned int ms, timespec_ *ts)
{
    timeval_ tv;
    gettimeofday(&tv, 0);
    ts->tv_sec = tv.tv_sec;
    while (ms > 1000) {
        ms -= 1000;
        ts->tv_sec++;
    }
    tv.tv_usec += ms * 1000;
    if (tv.tv_usec > 1000000) {
        tv.tv_usec -= 1000000;
        ts->tv_sec++;
    }
    ts->tv_nsec = tv.tv_usec * 1000;
}

void *nv_timer_thread(void *arg) __asm__("FUN_08163fc0");
void *nv_timer_thread(void *arg)
{
    NvTimer *t = (NvTimer *)arg;
    while (!t->stop) {
        timespec_ ts;
        unsigned long long next = t->next;
        unsigned long sec = next / 1000;
        ts.tv_sec = sec;
        ts.tv_nsec = (next - sec * 1000) * 1000000;

        pthread_mutex_lock(t->mutex);
        if (t->stop) {
            pthread_mutex_unlock(t->mutex);
            break;
        }
        int r = pthread_cond_timedwait(t->cond, t->mutex, &ts);
        pthread_mutex_unlock(t->mutex);
        if (r != 260)
            break;
        if (t->stop)
            break;
        if (!t->cb(t->arg))
            break;
        if (!t->period)
            break;
        t->next += t->period;
        unsigned long long now = nv_get_ms();
        if (now > t->next)
            t->next = now;
    }
    return 0;
}
