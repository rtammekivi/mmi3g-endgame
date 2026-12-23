/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

extern "C" {
int pthread_mutex_lock(void *m);
int pthread_mutex_trylock(void *m);
int pthread_mutex_unlock(void *m);
int pthread_cond_wait(void *c, void *m);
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
    int wait(int ms) __asm__("FUN_080467f4");
};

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
