/* asmtree-cflags: -O0 -fomit-frame-pointer */
struct dbg {
    char pad[0x38];
    int verbose;
};

#define DBG ((volatile struct dbg *)0x08380734)
#define DBG_TIME ((long *)0x083807f8)

extern const char msg_trying[] __asm__("s_0829fe34");
extern const char msg_try_locked[] __asm__("s_0829fe6c");
extern const char msg_no_lock[] __asm__("s_0829fea8");
extern const char msg_locking[] __asm__("s_0829fecc");
extern const char msg_locked[] __asm__("s_0829fefc");
extern const char msg_unlocking[] __asm__("s_0829ff38");
extern const char msg_unlocked[] __asm__("s_0829ff5c");
extern const char msg_waiting[] __asm__("s_0829ff8c");

extern "C" {
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
int pthread_mutex_trylock(void *m) __attribute__((weak));
int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);
int pthread_cond_wait(void *c, void *m);
}

int dp_mutex_trylock(void *m, const char *name, const char *file, int line) __asm__("FUN_080770b4");
int dp_mutex_lock(void *m, const char *name, const char *file, int line) __asm__("FUN_08077228");
int dp_mutex_unlock(void *m, const char *name) __asm__("FUN_08077348");
int dp_cond_wait(void *c, const char *cname, void *m, const char *mname) __asm__("FUN_0807743c");

int dp_mutex_trylock(void *m, const char *name, const char *file, int line)
{
    int r;

    if (DBG->verbose > 8)
        printf(msg_trying, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), m, name, pthread_self());
    else
        DBG->verbose = DBG->verbose;
    r = pthread_mutex_trylock(m);
    if (r == 0) {
        if (DBG->verbose > 8)
            printf(msg_try_locked, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), name, m, pthread_self(),
                   file, line);
        else
            DBG->verbose = DBG->verbose;
    } else if (DBG->verbose > 8)
        printf(msg_no_lock, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self());
    else
        DBG->verbose = DBG->verbose;
    return r;
}

int dp_mutex_lock(void *m, const char *name, const char *file, int line)
{
    int r;

    if (DBG->verbose > 8)
        printf(msg_locking, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), m, name, pthread_self());
    else
        DBG->verbose = DBG->verbose;
    r = pthread_mutex_lock(m);
    if (DBG->verbose > 8)
        printf(msg_locked, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), name, m, pthread_self(), file,
               line);
    else
        DBG->verbose = DBG->verbose;
    return r;
}

int dp_mutex_unlock(void *m, const char *name)
{
    int r;

    if (DBG->verbose > 8)
        printf(msg_unlocking, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), m, name);
    else
        DBG->verbose = DBG->verbose;
    r = pthread_mutex_unlock(m);
    if (DBG->verbose > 8)
        printf(msg_unlocked, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), pthread_self());
    else
        DBG->verbose = DBG->verbose;
    return r;
}

int dp_cond_wait(void *c, const char *cname, void *m, const char *mname)
{
    int r;

    if (DBG->verbose > 8)
        printf(msg_waiting, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), cname, c, mname, m,
               pthread_self());
    else
        DBG->verbose = DBG->verbose;
    r = pthread_cond_wait(c, m);
    return r;
}
