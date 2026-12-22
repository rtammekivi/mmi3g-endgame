/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: pthread_mutexattr_init=0x0804c444 pthread_mutexattr_setrecursive=0x0804c4ec pthread_mutexattr_setpshared=0x0804bb30 pthread_mutex_init=0x0804cbb4 pthread_mutex_lock=0x0804c770 pthread_mutex_trylock=0x0804c94c pthread_mutexattr_destroy=0x08049a0c TimerTimeout_r=0x0804b484 */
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

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char mutexAccessFile[] __asm__("s_093d7f3c");

void hbMutexInit(CHBMutexHandle *mutex, int unlocked, int shared) __asm__("FUN_08095e44");
int hbMutexLock(CHBMutexHandle *mutex, unsigned milliseconds) __asm__("FUN_08095ef8");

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
