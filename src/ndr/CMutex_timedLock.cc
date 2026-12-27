/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop -fweb */
#include <errno.h>
#include <pthread.h>
#include <sys/neutrino.h>
#include <time.h>
#include "CIOSObject.h"
#include "CTrace.h"

void sleepMs(unsigned ms) __asm__("FUN_080822f8");

int CMutex::timedLock(void *m, int id, int thread)
{
    int r;
    unsigned long long ns;
    unsigned timeout = 200;
    do {
        while (1) {
            ns = timeout * 1000000;
            TimerTimeout_r(CLOCK_MONOTONIC, _NTO_TIMEOUT_MUTEX, 0, &ns, 0);
            r = pthread_mutex_lock((pthread_mutex_t *)m);
            if (r != EAGAIN)
                break;
            sleepMs(1);
        }
        if (r != ETIMEDOUT)
            break;
        debugErr("CMutex::pthread_mutex_lock(), %s timeout error for id=0x%08x in thread=%ld locked by %ld\n", mName, id,
                 thread, mOwner);
    } while (1);
    TimerTimeout_r(CLOCK_MONOTONIC, 0, 0, 0, 0);
    return r;
}
