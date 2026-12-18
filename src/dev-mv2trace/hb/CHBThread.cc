/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN12CHBSemaphoreC1Eii=0x08046574 */

struct sync_t {
    int count;
    unsigned owner;
};

struct pthread_cond_t {
    int count;
    unsigned owner;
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
void *hbCopy(void *d, const void *s, unsigned n) __asm__("memcpy");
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

class CHBMutex {
public:
    void lock() __asm__("FUN_080459e4");
    void unlock() __asm__("FUN_08045a3c");

private:
    sync_t m_sync;
};

class CHBSemaphore {
public:
    CHBSemaphore(int initial, int max);
    void post() __asm__("FUN_080469a4");

private:
    int m_0;
    sync_t m_mutex;
    pthread_cond_t m_cond;
    unsigned m_count;
    unsigned m_max;
    int m_waiting;
};

void CHBMutex::lock()
{
    _mutex_lock(&m_sync);
}

void CHBMutex::unlock()
{
    _mutex_unlock(&m_sync);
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

extern const char hbSemaphoreDefault[32] __asm__("d_0804e914");
void hbSemaphoreInit(CHBSemaphore *s, int shared, int initial, int max) __asm__("FUN_080466d4");

CHBSemaphore::CHBSemaphore(int initial, int max)
{
    hbCopy(this, hbSemaphoreDefault, 32);
    int f;
    if (initial != 0)
        f = 1;
    else
        f = 0;
    hbSemaphoreInit(this, f, 1, max);
}
