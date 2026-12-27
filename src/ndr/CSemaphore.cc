/* asmtree-syms: _ZTV10CSemaphore=0x08095e00 _ZN10CSemaphoreC1Ev=0x08081b94 _ZN10CSemaphoreD1Ev=0x08081bf0 _ZN10CSemaphoreD0Ev=0x08081c38 */
/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop -funswitch-loops -fweb */
#include <errno.h>
#include <pthread.h>
#include <string.h>
#include <sys/neutrino.h>
#include <time.h>
#include "CSemaphore.h"
#include "CTrace.h"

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

int CSemaphore::wait(int id)
{
    errno = 0;
    if (sem_trywait(&mSem) == 0)
        return 0;
    switch (errno) {
    case EDEADLK:
        debugCrit("CSemaphore::sem_trywait for id=0x%08x would cause a deadlock on thread=%ld\n", id, pthread_self());
        return -1;
    case EINVAL:
        debugCrit("CSemaphore::sem_trywait invalid semaphore for id=0x%08x on thread=%ld\n", id, pthread_self());
        return -1;
    case EAGAIN:
        debugInfo("CSemaphore::sem_trywait semaphore already locked for id=0x%08x on thread=%ld\n", id, pthread_self());
        break;
    case ENOTSUP:
        debugCrit("CSemaphore::sem_trywait not supported for id=0x%08x on thread=%ld\n", id, pthread_self());
        return -1;
    case EINTR:
        debugInfo("CSemaphore::sem_trywait interrupted for id=0x%08x on thread=%ld\n", id, pthread_self());
        break;
    }
    int r;
    do {
        unsigned long long ns = 5000000000ULL;
        int e;
        do
            e = TimerTimeout(CLOCK_MONOTONIC, _NTO_TIMEOUT_SEM, 0, &ns, 0);
        while (e == -1 && errno == EINTR);
        do
            r = sem_wait(&mSem);
        while (r == -1 && errno == EINTR);
        if (r == -1 && errno == ETIMEDOUT) {
            debugErr("CSemaphore::sem_wait() interrupted for a sign of life for id=0x%08x in thread=%ld after %ld s\n",
                     id, pthread_self(), 5);
        }
    } while (r == -1 && errno == ETIMEDOUT);
    if (r == -1) {
        debugCrit("CSemaphore::sem_wait for id=0x%08x with error (%s) on thread=%ld\n", id, strerror(errno),
                  pthread_self());
        return -1;
    }
    return 0;
}

int CSemaphore::post()
{
    int r = sem_post(&mSem);
    if (r == 0)
        return 0;
    debugErr("CSemaphore::post() error (%s)\n", strerror(errno));
    return r;
}
