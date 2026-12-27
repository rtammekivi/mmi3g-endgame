/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: memset=0x0804b7cc */
enum { NoTask = 0x7fff, MaxTimeout = 0xccccccb, MillisecondsPerTick = 10, WaitForever = -1 };
enum { SemaphoreFree = 25, SemaphoreTaken = 27 };
enum { ChannelFree = 19, ChannelTaken = 21 };
enum { AccessFree = 23, AccessTaken = 24 };

typedef struct {
    int m_handle[2];
} SSemaphore;

typedef struct {
    int m_state[2];
} STaskLock;

typedef struct {
    SSemaphore *m_semaphore;
    char m_state;
} SBinaryLock;

typedef struct {
    SSemaphore *m_semaphore;
    volatile int m_count;
    int m_owner;
    volatile char m_state;
} SChannelLock;

typedef struct {
    volatile short m_count;
    short m_waitingReaders;
    short m_waitingWriters;
    volatile char m_state;
} SAccessLock;

extern STaskLock g_accessLock __asm__("d_09d131f8");
extern const char g_file[] __asm__("s_09876090");

void *memset(void *target, int value, unsigned size);
void *allocateMemory(unsigned size) __asm__("FUN_0807e738");
void constructSemaphore(SSemaphore *semaphore, int count) __asm__("FUN_08e8843c");
void destroySemaphore(SSemaphore *semaphore) __asm__("FUN_08e88454");
void freeMemory(void *memory) __asm__("FUN_0807e414");
int waitSemaphore(SSemaphore *semaphore, int milliseconds) __asm__("FUN_08e88538");
void postSemaphore(SSemaphore *semaphore) __asm__("FUN_08e88db4");
void reportAssertion(int condition, const char *file, int line) __asm__("FUN_08e8ba78");
void enterLock(STaskLock *lock) __asm__("FUN_0806b8b0");
void leaveLock(STaskLock *lock) __asm__("FUN_0806b908");
int lockTasks() __asm__("FUN_08e87be4");
int unlockTasks() __asm__("FUN_08e87c04");
int getThreadId() __asm__("FUN_08083014");
int getSystemTicks() __asm__("FUN_08e882c4");
void yieldTasks() __asm__("FUN_08e87c24");
void sleepMilliseconds(int milliseconds) __asm__("FUN_08080784");
void resetAccessLock(SAccessLock *lock) __asm__("FUN_08e891d0");

int takeBinaryLock(SBinaryLock *lock, int timeout) __asm__("FUN_08e88eec");
int initChannelLock(SChannelLock *lock) __asm__("FUN_08e88f64");
int prepareChannelLock(SChannelLock *lock) __asm__("FUN_08e88ff4");
int destroyChannelLock(SChannelLock *lock) __asm__("FUN_08e8903c");
int takeChannelLock(SChannelLock *lock, int timeout) __asm__("FUN_08e890c4");
int giveChannelLock(SChannelLock *lock) __asm__("FUN_08e8916c");
int prepareAccessLock(SAccessLock *lock) __asm__("FUN_08e89238");
int takeReadAccess(SAccessLock *lock, int timeout) __asm__("FUN_08e89284");
int giveReadAccess(SAccessLock *lock) __asm__("FUN_08e8939c");
int takeWriteAccess(SAccessLock *lock, int timeout) __asm__("FUN_08e8940c");
int giveWriteAccess(SAccessLock *lock) __asm__("FUN_08e89524");

int takeBinaryLock(SBinaryLock *lock, int timeout)
{
    SSemaphore *semaphore;
    switch (lock->m_state) {
    case SemaphoreFree:
    case SemaphoreTaken:
        break;
    default:
        return -1;
    }
    semaphore = lock->m_semaphore;
    if (!semaphore)
        return -1;
    if (timeout > MaxTimeout)
        timeout = WaitForever;
    else if (timeout != WaitForever)
        timeout *= MillisecondsPerTick;
    if (!waitSemaphore(semaphore, timeout))
        return -1;
    lock->m_state = SemaphoreTaken;
    return 0;
}

int initChannelLock(SChannelLock *lock)
{
    SSemaphore *semaphore = allocateMemory(sizeof(SSemaphore));
    if (semaphore)
        constructSemaphore(semaphore, 1);
    memset(lock, 0, sizeof(*lock));
    lock->m_semaphore = semaphore;
    if (!semaphore)
        return -1;
    lock->m_state = ChannelFree;
    lock->m_owner = NoTask;
    return 0;
}

int prepareChannelLock(SChannelLock *lock)
{
    int result;
    lockTasks();
    switch (lock->m_state) {
    case ChannelFree:
    case ChannelTaken:
        result = 0;
        break;
    default:
        result = initChannelLock(lock);
        break;
    }
    unlockTasks();
    return result;
}

int destroyChannelLock(SChannelLock *lock)
{
    int result;
    if (lock->m_count)
        reportAssertion(0, g_file, 315);
    if (lock->m_state != ChannelFree)
        return -1;
    result = -1;
    lockTasks();
    SSemaphore *semaphore = lock->m_semaphore;
    if (semaphore) {
        lock->m_semaphore = 0;
        lock->m_count = 0;
        lock->m_owner = NoTask;
        lock->m_state = 0;
        result = 0;
        destroySemaphore(semaphore);
        freeMemory(semaphore);
    }
    unlockTasks();
    return result;
}

int takeChannelLock(SChannelLock *lock, int timeout)
{
    SSemaphore *semaphore;
    int thread;
    if (!lock->m_state)
        reportAssertion(0, g_file, 351);
    semaphore = lock->m_semaphore;
    if (!semaphore)
        return -1;
    thread = getThreadId();
    if (thread == lock->m_owner) {
        int count = lock->m_count + 1;
        if (!count)
            return -2;
        lock->m_count = count;
        return 0;
    }
    if (timeout > MaxTimeout)
        timeout = WaitForever;
    else if (timeout != WaitForever)
        timeout *= MillisecondsPerTick;
    if (!waitSemaphore(semaphore, timeout))
        return -1;
    lock->m_state = ChannelTaken;
    lock->m_owner = thread;
    lock->m_count = 1;
    return 0;
}

int giveChannelLock(SChannelLock *lock)
{
    SSemaphore *semaphore;
    if (lock->m_state != ChannelTaken)
        return -1;
    semaphore = lock->m_semaphore;
    if (!semaphore)
        return -1;
    if (getThreadId() != lock->m_owner)
        return -1;
    if (--lock->m_count == 0) {
        lock->m_state = ChannelFree;
        lock->m_owner = NoTask;
        postSemaphore(semaphore);
    }
    return 0;
}

int prepareAccessLock(SAccessLock *lock)
{
    int state;
    enterLock(&g_accessLock);
    state = lock->m_state;
    if (state != AccessFree && state != AccessTaken)
        resetAccessLock(lock);
    leaveLock(&g_accessLock);
    return 0;
}

int takeReadAccess(SAccessLock *lock, int timeout)
{
    int result;
    if (!lock->m_state)
        reportAssertion(0, g_file, 526);
    result = -1;
    enterLock(&g_accessLock);
    if (lock->m_count >= 0) {
        lock->m_count++;
        lock->m_state = AccessTaken;
        result = 0;
    } else {
        lock->m_waitingReaders++;
    }
    leaveLock(&g_accessLock);
    if (result < 0 && timeout) {
        int start = getSystemTicks();
        yieldTasks();
        for (;;) {
            enterLock(&g_accessLock);
            if (lock->m_count >= 0) {
                lock->m_count++;
                lock->m_waitingReaders--;
                lock->m_state = AccessTaken;
                result = 0;
            }
            leaveLock(&g_accessLock);
            if (!result)
                break;
            if (timeout > 0 && getSystemTicks() - start > timeout)
                break;
            sleepMilliseconds(1);
        }
    }
    if (result < 0) {
        enterLock(&g_accessLock);
        lock->m_waitingReaders--;
        leaveLock(&g_accessLock);
    }
    return result;
}

int giveReadAccess(SAccessLock *lock)
{
    int result;
    if (!lock->m_state)
        reportAssertion(0, g_file, 596);
    result = -1;
    enterLock(&g_accessLock);
    if (lock->m_count > 0) {
        if (--lock->m_count == 0)
            lock->m_state = AccessFree;
        result = 0;
    }
    leaveLock(&g_accessLock);
    return result;
}

int takeWriteAccess(SAccessLock *lock, int timeout)
{
    int result;
    if (!lock->m_state)
        reportAssertion(0, g_file, 619);
    result = -1;
    enterLock(&g_accessLock);
    if (lock->m_count <= 0) {
        lock->m_count--;
        lock->m_state = AccessTaken;
        result = 0;
    } else {
        lock->m_waitingWriters++;
    }
    leaveLock(&g_accessLock);
    if (result < 0 && timeout) {
        int start = getSystemTicks();
        yieldTasks();
        for (;;) {
            enterLock(&g_accessLock);
            if (lock->m_count <= 0) {
                lock->m_count--;
                lock->m_waitingWriters--;
                lock->m_state = AccessTaken;
                result = 0;
            }
            leaveLock(&g_accessLock);
            if (!result)
                break;
            if (timeout > 0 && getSystemTicks() - start > timeout)
                break;
            sleepMilliseconds(1);
        }
    }
    if (result < 0) {
        enterLock(&g_accessLock);
        lock->m_waitingWriters--;
        leaveLock(&g_accessLock);
    }
    return result;
}

int giveWriteAccess(SAccessLock *lock)
{
    int result;
    if (!lock->m_state)
        reportAssertion(0, g_file, 690);
    result = -1;
    enterLock(&g_accessLock);
    if (lock->m_count < 0) {
        if (++lock->m_count == 0)
            lock->m_state = AccessFree;
        result = 0;
    }
    leaveLock(&g_accessLock);
    return result;
}
