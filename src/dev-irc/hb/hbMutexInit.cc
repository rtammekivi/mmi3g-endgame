/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
struct pthread_mutex_t;
struct pthread_mutexattr_t {
    int m_d[8];
};

extern "C" {
int pthread_mutexattr_init(pthread_mutexattr_t *attr);
int pthread_mutexattr_setrecursive(pthread_mutexattr_t *attr, int recursive);
int pthread_mutexattr_setpshared(pthread_mutexattr_t *attr, int pshared);
int pthread_mutexattr_destroy(pthread_mutexattr_t *attr);
int pthread_mutex_init(pthread_mutex_t *mutex, const pthread_mutexattr_t *attr);
int pthread_mutex_lock(pthread_mutex_t *mutex);
}

void hbAssertFailed(int line, const char *file) __asm__("FUN_0806bc78");
extern const char sourceFileMutex[] __asm__("s_08073850");
void hbMutexInit(pthread_mutex_t *mutex, int unlocked, int shared) __asm__("FUN_0806d150");

void hbMutexInit(pthread_mutex_t *mutex, int unlocked, int shared)
{
    pthread_mutexattr_t attr;
    pthread_mutexattr_init(&attr);
    pthread_mutexattr_setrecursive(&attr, 2);
    int pshared;
    if (shared)
        pshared = 1;
    else
        pshared = 0;
    pthread_mutexattr_setpshared(&attr, pshared);
    if (pthread_mutex_init(mutex, &attr) != 0)
        hbAssertFailed(51, sourceFileMutex);
    if (!unlocked)
        pthread_mutex_lock(mutex);
    pthread_mutexattr_destroy(&attr);
}
