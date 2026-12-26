/* asmtree-syms: _ZTV10CSemaphore=0x08095e00 _ZN10CSemaphoreC1Ev=0x08081b94 _ZN10CSemaphoreD1Ev=0x08081bf0 _ZN10CSemaphoreD0Ev=0x08081c38 _ZTV6CMutex=0x08096094 _ZN6CMutexC1EPKc=0x08081f10 _ZN6CMutexC1Ei=0x08081f74 _ZN6CMutexD1Ev=0x08081ffc _ZN6CMutexD0Ev=0x08082050 */
#include <errno.h>
#include <pthread.h>
#include <string.h>
#include <time.h>
#include "CIOSObject.h"
#include "CSemaphore.h"
#include "CTrace.h"

void sleepMs(unsigned ms) __asm__("FUN_080822f8");

CSemaphore::CSemaphore()
{
    init();
    int r = sem_init(&mSem, 0, 0);
    if (r != 0)
        debugErr("CSemaphore::sem_init() error (%s)\n", strerror(r));
}

CSemaphore::~CSemaphore()
{
    int r = sem_destroy(&mSem);
    if (r != 0)
        debugErr("CSemaphore::sem_destroy() error (%s)\n", strerror(r));
}

int CSemaphore::post()
{
    int r = sem_post(&mSem);
    if (r == 0)
        return 0;
    debugErr("CSemaphore::post() error (%s)\n", strerror(errno));
    return r;
}

void CMutex::lock(int id)
{
    int r = pthread_mutex_trylock((pthread_mutex_t *)mMutex);
    switch (r) {
    case 0:
        mOwner = pthread_self();
        break;
    case EBUSY:
        if (mOwner == pthread_self()) {
            debugCrit("CMutex::lock(), %s error: id=0x%08x tries to relock a mutex from thread=%ld\n",
                      mName, id, mOwner);
            break;
        }
    case EAGAIN: {
        int self = pthread_self();
        if (timedLock(mMutex, id, self) == 0)
            mOwner = self;
        else
            debugErr("CMutex::pthread_mutex_lock(), %s error=%s for id=0x%08x in thread=%ld locked by %ld\n",
                     strerror(r), mName, id, self, mOwner);
        break;
    }
    default:
        debugCrit("CMutex::trylock(), %s error: result=%ld for id=0x%08x by thread=%ld\n",
                  mName, r, id, mOwner);
        break;
    }
}

CMutex::CMutex(const char *name)
    : mName(name)
{
    init();
    mOwner = 0;
    int r = pthread_mutex_init((pthread_mutex_t *)mMutex, 0);
    if (r != 0)
        debugErr("CMutex::pthread_mutex_init(), %s error (%s)\n", mName, strerror(r));
}

CMutex::CMutex(int type)
{
    pthread_mutexattr_t a;
    init();
    mOwner = 0;
    pthread_mutexattr_init(&a);
    pthread_mutexattr_settype(&a, type);
    int r = pthread_mutex_init((pthread_mutex_t *)mMutex, &a);
    if (r != 0)
        debugErr("CMutex::pthread_mutex_init(), %s error (%s)\n", mName, strerror(r));
}

CMutex::~CMutex()
{
    int r = pthread_mutex_destroy((pthread_mutex_t *)mMutex);
    if (r != 0)
        debugErr("CMutex::pthread_mutex_destroy(), %s error (%s)\n", mName, strerror(r));
}

void CMutex::unlock()
{
    int r = pthread_mutex_unlock((pthread_mutex_t *)mMutex);
    if (r != 0)
        debugErr("CMutex::pthread_mutex_unlock(), %s error (%s)\n", mName, strerror(r));
    mOwner = 0;
}

void sleepMs(unsigned ms)
{
    struct timespec ts;
    ts.tv_sec = ms / 1000;
    ts.tv_nsec = (ms % 1000) * 1000000;
    while (nanosleep(&ts, 0) == -1 && errno == EINTR)
        ;
}
