/* cflags: -gcc=3.4 -O3 -fno-regmove -fdelayed-branch -fno-strict-aliasing -falign-functions=2 -falign-jumps=1 -falign-loops=1 -falign-labels=1 -fno-exceptions -fno-rtti -fno-inline-functions -fno-gcse -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZTV9CNdrMutex=0x0992f188 _ZN9CNdrMutexC1EPKc=0x08f5687c _ZN9CNdrMutexC1Ei=0x08f568e0 _ZN9CNdrMutexD1Ev=0x08f56968 _ZN9CNdrMutexD0Ev=0x08f569bc _ZdlPv=0x0807e414 pthread_mutex_init=0x0804cbb4 pthread_mutexattr_init=0x0804c444 pthread_mutexattr_settype=0x0804b9fc pthread_mutex_destroy=0x0804c6c8 pthread_mutex_lock=0x0804c770 pthread_mutex_trylock=0x0804c94c pthread_mutex_unlock=0x0804bd28 pthread_self=0x0804c3f0 TimerTimeout_r=0x0804b484 strerror=0x080491bc */
#include "CNdrMutex.h"
#include "ndrTrace.h"

struct pthread_mutexattr_t {
    int m_data[8];
};

struct sigevent;

extern "C" {
int pthread_mutex_init(pthread_mutex_t *mutex, const pthread_mutexattr_t *attributes);
int pthread_mutexattr_init(pthread_mutexattr_t *attributes);
int pthread_mutexattr_settype(pthread_mutexattr_t *attributes, int type);
int pthread_mutex_destroy(pthread_mutex_t *mutex);
int pthread_mutex_lock(pthread_mutex_t *mutex);
int pthread_mutex_trylock(pthread_mutex_t *mutex);
int pthread_mutex_unlock(pthread_mutex_t *mutex);
int pthread_self();
int TimerTimeout_r(int clock, int flags, const sigevent *notify, const unsigned long long *time, unsigned long long *remaining);
char *strerror(int error);
}

void ndrSleep(unsigned milliseconds) __asm__("FUN_08f58888");

enum { CLOCK_MONOTONIC = 2, NTO_TIMEOUT_MUTEX = 0x2000 };
enum { EAGAIN = 11, EBUSY = 16, ETIMEDOUT = 260 };

extern const char sInitError[] __asm__("s_0992f198");
extern const char sDestroyError[] __asm__("s_0992f1c8");
extern const char sTimeoutError[] __asm__("s_0992f1f8");
extern const char sTryLockError[] __asm__("s_0992f254");
extern const char sLockError[] __asm__("s_0992f29c");
extern const char sRelockError[] __asm__("s_0992f2f4");
extern const char sUnlockError[] __asm__("s_0992f344");

CNdrMutex::CNdrMutex(const char *name) : m_name(name)
{
    init();
    m_owner = 0;
    int error = pthread_mutex_init(&m_mutex, 0);
    if (error != 0)
        ndrTraceError(sInitError, m_name, strerror(error));
}

CNdrMutex::CNdrMutex(int type)
{
    pthread_mutexattr_t attributes;
    init();
    m_owner = 0;
    pthread_mutexattr_init(&attributes);
    pthread_mutexattr_settype(&attributes, type);
    int error = pthread_mutex_init(&m_mutex, &attributes);
    if (error != 0)
        ndrTraceError(sInitError, m_name, strerror(error));
}

CNdrMutex::~CNdrMutex()
{
    int error = pthread_mutex_destroy(&m_mutex);
    if (error != 0)
        ndrTraceError(sDestroyError, m_name, strerror(error));
}

void CNdrMutex::unlock()
{
    int error = pthread_mutex_unlock(&m_mutex);
    if (error != 0)
        ndrTraceError(sUnlockError, m_name, strerror(error));
    m_owner = 0;
}
