/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */

struct CHBMutexHandle;

struct CHBMutexAttributes {
    int m_data[8];
};

extern "C" {
int pthread_mutexattr_init(CHBMutexAttributes *attributes);
int pthread_mutexattr_setrecursive(CHBMutexAttributes *attributes, int recursive);
int pthread_mutexattr_setpshared(CHBMutexAttributes *attributes, int shared);
int pthread_mutex_init(CHBMutexHandle *mutex, const CHBMutexAttributes *attributes);
int pthread_mutex_lock(CHBMutexHandle *mutex);
int pthread_mutex_trylock(CHBMutexHandle *mutex);
int pthread_mutexattr_destroy(CHBMutexAttributes *attributes);
int TimerTimeout_r(int clock, int flags, const void *notify, const unsigned long long *time, unsigned long long *remaining);
}

enum { PROCESS_PRIVATE, PROCESS_SHARED };
enum { RECURSIVE_DISABLE = 2, CLOCK_MONOTONIC = 2, TIMEOUT_MUTEX = 0x2000, WAIT_FOREVER = -1 };

void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");
extern const char mutexAccessFile[] __asm__("s_08078314");

void hbMutexInit(CHBMutexHandle *mutex, int unlocked, int shared) __asm__("FUN_0805e558");

void hbMutexInit(CHBMutexHandle *mutex, int unlocked, int shared)
{
    CHBMutexAttributes attributes;
    pthread_mutexattr_init(&attributes);
    pthread_mutexattr_setrecursive(&attributes, RECURSIVE_DISABLE);
    int sharing;
    if (shared)
        sharing = PROCESS_SHARED;
    else
        sharing = PROCESS_PRIVATE;
    pthread_mutexattr_setpshared(&attributes, sharing);
    if (pthread_mutex_init(mutex, &attributes) != 0)
        hbAssertFailed(51, mutexAccessFile);
    if (!unlocked)
        pthread_mutex_lock(mutex);
    pthread_mutexattr_destroy(&attributes);
}

int hbMutexLock(CHBMutexHandle *mutex, unsigned milliseconds)
{
    int locked = 0;
    if (milliseconds == WAIT_FOREVER) {
        locked = pthread_mutex_lock(mutex) == 0;
    } else if (milliseconds == 0) {
        locked = pthread_mutex_trylock(mutex) == 0;
    } else {
        unsigned long long time = (unsigned long long)milliseconds * 1000000;
        if (TimerTimeout_r(CLOCK_MONOTONIC, TIMEOUT_MUTEX, 0, &time, 0) >= 0) {
            locked = pthread_mutex_lock(mutex) == 0;
            time = 0;
            TimerTimeout_r(CLOCK_MONOTONIC, 0, 0, &time, 0);
        }
    }
    return locked;
}
