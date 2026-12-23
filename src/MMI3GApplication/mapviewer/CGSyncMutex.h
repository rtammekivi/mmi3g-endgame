#ifndef CGSYNCMUTEX_H
#define CGSYNCMUTEX_H

struct sync_t {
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

class CGSyncMutex {
public:
    CGSyncMutex();
    ~CGSyncMutex();
    void lock() { _mutex_lock(&m_sync); }
    void unlock() { _mutex_unlock(&m_sync); }

private:
    sync_t m_sync;
};

class CGSyncMutexLock {
public:
    CGSyncMutexLock(CGSyncMutex *mutex) : m_mutex(mutex) { m_mutex->lock(); }
    ~CGSyncMutexLock() { m_mutex->unlock(); }

private:
    CGSyncMutex *m_mutex;
};

#endif
