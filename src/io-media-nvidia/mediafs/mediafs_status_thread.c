/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: __udivdi3_i4=0x08045bac */
#include "mediafs.h"

extern const char s_2wire[] __asm__("s_08296560");
extern const char s_lock_failed[] __asm__("s_08296588");
extern const char s_wait_failed[] __asm__("s_08296810");
extern const char s_clock_failed[] __asm__("s_08296844");
extern const char s_timedwait_failed[] __asm__("s_08296864");
extern const char s_arm_failed[] __asm__("s_08296898");

int pthread_mutex_lock(struct pthread_mutex *m);
int pthread_mutex_unlock(struct pthread_mutex *m);
int pthread_cond_wait(struct pthread_cond *c, struct pthread_mutex *m);
int pthread_cond_timedwait(struct pthread_cond *c, struct pthread_mutex *m, const struct timespec *t);
int clock_gettime(int id, struct timespec *ts);

void mfs_log(const char *mod, int level, const char *fmt, ...) __asm__("FUN_0807c420");
int mfs_tick(struct mfs *m) __asm__("FUN_08046000");
unsigned short mfs_poll(struct mfs *m, unsigned short mask) __asm__("FUN_08046180");
int mfs_resume(struct mfs *m) __asm__("FUN_080466a0");
void mfs_seek(struct mfs *m, int off) __asm__("FUN_08046740");
void mfs_update_size(struct mfs *m) __asm__("FUN_080467e0");
void mfs_nop() __asm__("FUN_08046840");
int mfs_check_gone(struct mfs *m) __asm__("FUN_08046860");
void FUN_0807ba00(int h);
void FUN_0807ba40(int h);
int FUN_0807e480(int h);
int FUN_0807e620(int h);
int FUN_0807e720(int h);
int FUN_0807e6e0(int h, char **bufs);
int FUN_0807db00(int h, char **bufs);
int FUN_0807b580(int h, int cmd, void *buf, int len);

void *mfs_status_thread(void *arg) __asm__("FUN_08046920");

void *mfs_status_thread(void *arg)
{
    struct mfs *m = arg;
    struct timespec ts;
    int rescan = 0;
    int err;
    unsigned long long ns;
    long long d;
    unsigned st;

    if ((err = pthread_mutex_lock(&m->mutex)) != 0) {
        mfs_log(s_2wire, 2, s_lock_failed, err);
        mfs_seek(m, err);
        return 0;
    }
    while (m->h) {
        if (m->state == 0) {
            if ((err = pthread_cond_wait(&m->cond, &m->mutex)) != 0) {
                mfs_log(s_2wire, 2, s_wait_failed, err);
                mfs_seek(m, err);
                pthread_mutex_unlock(&m->mutex);
                return 0;
            }
            continue;
        }
        if (m->info.attr & 1) {
            if ((err = clock_gettime(0, &ts)) != 0) {
                mfs_log(s_2wire, 2, s_clock_failed, err);
                mfs_seek(m, err);
                pthread_mutex_unlock(&m->mutex);
                return 0;
            }
            ns = ts.tv_nsec + 100000000LL;
            ts.tv_nsec = ns % 1000000000;
            ts.tv_sec += ns / 1000000000;
            if ((err = pthread_cond_timedwait(&m->cond, &m->mutex, &ts)) != 0 && err != 260) {
                mfs_log(s_2wire, 2, s_timedwait_failed, err);
                mfs_seek(m, err);
                pthread_mutex_unlock(&m->mutex);
                return 0;
            }
        } else {
            if (!(m->flags & 0x80) && (err = pthread_cond_wait(&m->cond, &m->mutex)) != 0) {
                mfs_log(s_2wire, 2, s_wait_failed, err);
                mfs_seek(m, err);
                pthread_mutex_unlock(&m->mutex);
                return 0;
            }
            if ((m->flags & 0x80) && (err = pthread_cond_timedwait(&m->cond, &m->mutex, &m->ts)) != 0 && err != 260) {
                mfs_log(s_2wire, 2, s_timedwait_failed, err);
                mfs_seek(m, err);
                pthread_mutex_unlock(&m->mutex);
                return 0;
            }
        }
        if (!m->h)
            break;
        if (m->state > 1) {
            FUN_0807ba00(m->h);
            if (mfs_check_gone(m) == 0) {
                if (m->flags & 0x40) {
                    if (FUN_0807e480(m->x34)) {
                        st = m->state;
                        mfs_poll(m, 0xffff);
                        if ((st == 4 || st == 2) && (st = m->state) == 1) {
                            mfs_nop(m);
                            FUN_0807b580(m->h, st, &m->xb0, 8);
                            FUN_0807b580(m->h, 5, 0, 0);
                        }
                        FUN_0807b580(m->h, 4, &m->xb0, 24);
                    }
                    if (FUN_0807e620(m->x34)) {
                        mfs_resume(m);
                        mfs_poll(m, 0xffff);
                        m->st.size = m->xf8;
                        FUN_0807b580(m->h, 2, &m->st, 32);
                        m->pos = m->st.size;
                        FUN_0807b580(m->h, 1, &m->xb0, 8);
                        FUN_0807b580(m->h, 5, &m->xb0, 8);
                        FUN_0807b580(m->h, 4, &m->xb0, 24);
                    }
                }
                if (FUN_0807e720(m->x34)) {
                    mfs_nop(m);
                    if (m->flags & 0x100)
                        m->xb0 = (unsigned)m->info.x44;
                    FUN_0807b580(m->h, 3, &m->xb0, 8);
                    if (m->flags & 8) {
                        m->flags &= ~0x10;
                        if (FUN_0807db00(m->x34, m->ptra)) {
                            m->flags |= 0x10;
                            FUN_0807b580(m->h, 14, &m->st.size, 8);
                        } else {
                            rescan = 1;
                        }
                    }
                    mfs_poll(m, 0xffff);
                    mfs_update_size(m);
                }
                if (m->flags & 8) {
                    if (FUN_0807e6e0(m->x34, m->ptra)) {
                        m->flags |= 0x10;
                        FUN_0807b580(m->h, 14, &m->st.size, 8);
                    } else if ((*(unsigned *)&m->flags & 0x90) == 0x80) {
                        FUN_0807b580(m->h, 14, &m->st.size, 8);
                    }
                }
                mfs_poll(m, 0xffff);
                if (m->notify) {
                    d = m->st.size - m->pos;
                    if (d >= (unsigned)m->notify || -d >= (unsigned)m->notify) {
                        FUN_0807b580(m->h, 2, &m->st, 32);
                        m->pos = m->st.size;
                    }
                }
            }
            FUN_0807ba40(m->h);
        } else if ((m->flags & 0x80) && mfs_check_gone(m) == 0 && (m->flags & 8)) {
            if (FUN_0807e6e0(m->x34, m->ptra)) {
                m->flags |= 0x10;
                FUN_0807b580(m->h, 14, &m->st.size, 8);
            } else if (!(m->flags & 0x10)) {
                FUN_0807b580(m->h, 14, &m->st.size, 8);
            }
        }
        m->flags &= ~0x80;
        if (rescan) {
            if (mfs_tick(m) == -1) {
                mfs_log(s_2wire, 2, s_arm_failed);
                mfs_seek(m, 5);
                pthread_mutex_unlock(&m->mutex);
                return 0;
            }
            rescan = 0;
        }
    }

    pthread_mutex_unlock(&m->mutex);
    return 0;
}
