/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

extern "C" {
int pthread_mutex_lock(void *m);
int pthread_mutex_trylock(void *m);
int pthread_mutex_unlock(void *m);
int pthread_cond_wait(void *c, void *m);
int pthread_mutexattr_init(void *a);
int pthread_mutexattr_setpshared(void *a, int shared);
int pthread_mutexattr_destroy(void *a);
int pthread_condattr_init(void *a);
int pthread_condattr_setpshared(void *a, int shared);
int pthread_condattr_destroy(void *a);
int pthread_mutex_init(void *m, const void *a);
int pthread_mutex_destroy(void *m);
int pthread_cond_init(void *c, const void *a);
int *__get_errno_ptr();
}

unsigned long long hbDeadline(int ms) __asm__("FUN_08046b98");
int hbTimeout(unsigned long long deadline, int flags) __asm__("FUN_08046b7c");
int hbTimeoutClear() __asm__("FUN_08046bf8");
int hbErrno() __asm__("FUN_08046b44");
void hbSetErrno(int e) __asm__("FUN_08046b5c");

struct CHBSemaphore {
    int m_created;
    int m_mutex[2];
    int m_condition[2];
    int m_count;
    int m_max;
    int m_waiters;
    void create(int count, int max, bool shared) __asm__("FUN_080466d4");
    int wait(int ms) __asm__("FUN_080467f4");
};

static inline int sharing(bool shared)
{
    if (shared)
        return 1;
    return 0;
}

void CHBSemaphore::create(int count, int max, bool shared)
{
    bool ok = false;
    int available = count;
    if (max > 0) {
        if (count < 0)
            available = 0;
        if (available > max)
            available = max;
        m_max = 0;
        m_count = 0;
        m_waiters = 0;
        int mutexAttributes[8];
        int condAttributes[8];
        if (!pthread_mutexattr_init(mutexAttributes) && !pthread_condattr_init(condAttributes)
            && !pthread_mutexattr_setpshared(mutexAttributes, sharing(shared))
            && !pthread_condattr_setpshared(condAttributes, sharing(shared)))
            ok = true;
        if (ok) {
            if (pthread_mutex_init(m_mutex, mutexAttributes)) {
                ok = false;
            } else if (pthread_cond_init(m_condition, condAttributes)) {
                pthread_mutex_destroy(m_mutex);
                ok = false;
            }
        }
        if (ok) {
            m_created = 1;
            m_max = max;
            m_count = available;
        }
        pthread_condattr_destroy(condAttributes);
        pthread_mutexattr_destroy(mutexAttributes);
    }
}

int CHBSemaphore::wait(int ms)
{
    int r;
    if (ms == -1) {
        r = pthread_mutex_lock(m_mutex);
        if (r == 0) {
            do {
                if (m_count != 0)
                    break;
                m_waiters++;
                r = pthread_cond_wait(m_condition, m_mutex);
                m_waiters--;
            } while (r == 0);
            if (r == 0) {
                m_count--;
                r = pthread_mutex_unlock(m_mutex);
            } else {
                pthread_mutex_lock(m_mutex);
            }
        }
    } else if (ms <= 0) {
        r = pthread_mutex_trylock(m_mutex);
        if (r == 0) {
            if (m_count != 0)
                m_count--;
            else
                r = 11;
            int u = pthread_mutex_unlock(m_mutex);
            if (u != 0)
                r = u;
        }
    } else {
        unsigned long long deadline = hbDeadline(ms);
        r = 0;
        if (deadline == 0 || !hbTimeout(deadline, 0x2000))
            r = *__get_errno_ptr();
        if (r == 0) {
            r = pthread_mutex_lock(m_mutex);
            if (r == 0) {
                while (m_count == 0) {
                    m_waiters++;
                    r = 0;
                    if (!hbTimeout(deadline, 0x6000))
                        r = *__get_errno_ptr();
                    if (r == 0)
                        r = pthread_cond_wait(m_condition, m_mutex);
                    m_waiters--;
                    if (r != 0)
                        goto done;
                }
                m_count--;
            done:
                int waited = r;
                int u = pthread_mutex_unlock(m_mutex);
                if (u != 0 && ((r == 260) | (r == 0)) != 0)
                    r = u;
                if (waited == 22 && hbTimeoutClear() == 0 && ((r == 0) | (r == 260)) != 0)
                    r = hbErrno();
            }
        }
    }
    hbSetErrno(r);
    return r == 0;
}
