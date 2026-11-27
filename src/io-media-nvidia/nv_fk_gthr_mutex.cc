/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: pthread_create=0x08045090 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c */
extern "C" {
int pthread_create(void *t, void *a, void *(*f)(void *), void *arg) __attribute__((weak));
int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);
}

static inline int fk_gthread_active_p(void)
{
    return &pthread_create != 0;
}

int fk_gthread_mutex_lock(void *m) __asm__("FUN_08176940");
int fk_gthread_mutex_unlock(void *m) __asm__("FUN_08176980");

int fk_gthread_mutex_lock(void *m)
{
    if (fk_gthread_active_p())
        return pthread_mutex_lock(m);
    else
        return 0;
}

int fk_gthread_mutex_unlock(void *m)
{
    if (fk_gthread_active_p())
        return pthread_mutex_unlock(m);
    else
        return 0;
}
