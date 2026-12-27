/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-loop-optimize */
/* asmtree-syms: pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 pthread_mutex_init=0x0804cbb4 pthread_cond_init=0x0804b3c0 pthread_cond_wait=0x0804c7e0 pthread_cond_broadcast=0x0804a9b0 pthread_self=0x0804c3f0 sched_yield=0x0804d04c strlen=0x0804cc08 */

struct SXacMutex {
    int m_data[2];
};

struct SXacCondition {
    int m_data[2];
};

struct SXacDatabaseLock {
    SXacMutex m_mutex;
    SXacCondition m_condition;
    volatile int m_count;
    volatile int m_readers;
    volatile int m_writers;
    int m_owner;
    int m_32;
};

extern "C" int pthread_mutex_lock(SXacMutex *mutex);
extern "C" int pthread_mutex_unlock(SXacMutex *mutex);
extern "C" int pthread_mutex_init(SXacMutex *mutex, const void *attributes);
extern "C" int pthread_cond_init(SXacCondition *condition, const void *attributes);
extern "C" int pthread_cond_wait(SXacCondition *condition, SXacMutex *mutex);
extern "C" int pthread_cond_broadcast(SXacCondition *condition);
extern "C" int pthread_self();
extern "C" int sched_yield();
extern "C" unsigned int strlen(const char *text);
void traceMessage(const char *format, ...) __asm__("FUN_08e830f0");
void registerCommand(const char *name, const char *(*command)(const char *line)) __asm__("FUN_08e85280");
void nextXacGeneration() __asm__("FUN_08ea3e08");
const char *showXacLock(const char *line) __asm__("FUN_08ea3abc");
void initXacLock() __asm__("FUN_08ea3b74");
void lockDatabase(const char *) __asm__("FUN_08ea3bcc");
void unlockDatabase(const char *, int) __asm__("FUN_08ea3c40");
void lockNdl(const char *) __asm__("FUN_08ea3cac");
void unlockNdl(const char *, int) __asm__("FUN_08ea3d14");

extern SXacDatabaseLock xacLock __asm__("d_09d22570");

extern const char dBMLText[] __asm__("s_0987f848");
extern const char xACLOCKNoHistoryDataText[] __asm__("s_0987f850");
extern const char xACLOCKStateCRText[] __asm__("s_0987f878");
extern const char dBMXACLockInfoDoneText[] __asm__("s_0987f8a0");
extern const char xACUNLOCKUnexpectedSendingPthreadText[] __asm__("s_0987f8b8");
extern const char dBMUNLOCKUnexpectedSendingPthreadText[] __asm__("s_0987f8f0");

const char *showXacLock(const char *line)
{
    const char *result = 0;
    if (line) {
        pthread_mutex_lock(&xacLock.m_mutex);
        switch (line[strlen(dBMLText)]) {
        case 'H':
        case 'h':
            traceMessage(xACLOCKNoHistoryDataText);
        case 0:
        case 'O':
        case 'S':
        case 'o':
        case 's':
            traceMessage(xACLOCKStateCRText, xacLock.m_count, xacLock.m_readers, xacLock.m_writers);
            result = dBMXACLockInfoDoneText;
            break;
        }
        pthread_mutex_unlock(&xacLock.m_mutex);
    }
    return result;
}

void initXacLock()
{
    pthread_mutex_init(&xacLock.m_mutex, 0);
    pthread_cond_init(&xacLock.m_condition, 0);
    xacLock.m_count = 0;
    xacLock.m_readers = 0;
    xacLock.m_writers = 0;
    xacLock.m_32 = 0;
    xacLock.m_owner = pthread_self();
    registerCommand(dBMLText, showXacLock);
}

static inline void waitForChange()
{
    pthread_cond_wait(&xacLock.m_condition, &xacLock.m_mutex);
}

static inline void takeShared(SXacDatabaseLock *lock)
{
    lock->m_readers++;
    while (lock->m_writers)
        waitForChange();
    for (;;) {
        int count = xacLock.m_count;
        if (count >= 0) {
            xacLock.m_count = count + 1;
            xacLock.m_readers--;
            break;
        }
        waitForChange();
    }
}

static inline void takeExclusive(SXacDatabaseLock *lock)
{
    lock->m_writers++;
    for (;;) {
        int count = lock->m_count;
        if (count <= 0) {
            lock->m_count = count - 1;
            lock->m_writers--;
            break;
        }
        waitForChange();
    }
}

void lockDatabase(const char *)
{
    pthread_mutex_lock(&xacLock.m_mutex);
    for (;;) {
        takeShared(&xacLock);
        break;
    }
    pthread_mutex_unlock(&xacLock.m_mutex);
}

void lockNdl(const char *)
{
    pthread_mutex_lock(&xacLock.m_mutex);
    for (;;) {
        takeExclusive(&xacLock);
        break;
    }
    nextXacGeneration();
    pthread_mutex_unlock(&xacLock.m_mutex);
}

void unlockDatabase(const char *, int)
{
    pthread_mutex_lock(&xacLock.m_mutex);
    int count = xacLock.m_count;
    if (count > 0) {
        count--;
        xacLock.m_count = count;
        if (!count && xacLock.m_writers)
            pthread_cond_broadcast(&xacLock.m_condition);
    } else {
        traceMessage(xACUNLOCKUnexpectedSendingPthreadText);
        pthread_cond_broadcast(&xacLock.m_condition);
    }
    pthread_mutex_unlock(&xacLock.m_mutex);
}

void unlockNdl(const char *, int)
{
    int isYielding = 0;
    pthread_mutex_lock(&xacLock.m_mutex);
    int count = xacLock.m_count;
    if (count < 0) {
        count++;
        xacLock.m_count = count;
        if (!count) {
            nextXacGeneration();
            if (xacLock.m_readers) {
                pthread_cond_broadcast(&xacLock.m_condition);
                isYielding = 1;
            }
        }
    } else {
        traceMessage(dBMUNLOCKUnexpectedSendingPthreadText);
        pthread_cond_broadcast(&xacLock.m_condition);
    }
    pthread_mutex_unlock(&xacLock.m_mutex);
    if (isYielding)
        sched_yield();
}
