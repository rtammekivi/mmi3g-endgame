/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: strcpy=0x08048cd0 strncpy=0x0804b1ac memset=0x0804b7cc pthread_key_create=0x0804ac50 pthread_getspecific=0x080491a0 pthread_setspecific=0x0804d244 pthread_self=0x0804c3f0 sem_init=0x0804acf8 sem_destroy=0x08049b24 sem_post=0x08049e34 ClockId_r=0x0804c914 atomic_add_value=0x0804b1c8 TimerTimeout_r=0x0804b484 SyncSemWait_r=0x0804b158 SchedYield=0x08049f14 */
enum { NoTask = 0x7fff, TaskNameSize = 8, TraceTaskStarted = 2100, ClockMonotonic = 2, TimeoutSemaphore = 0x20000, TimedOut = 260, TickLength = 10000000 };

typedef struct {
    int m_count;
    unsigned m_owner;
} SSemaphore;

typedef struct {
    int m_state[2];
} STaskLock;

typedef void (*TaskFunction)(void *argument);

typedef struct {
    short m_id;
    int m_thread;
    SSemaphore m_wakeup;
    int m_clock;
    int m_20[3];
    TaskFunction m_function;
    void *m_argument;
    char m_name[TaskNameSize];
} STask;

extern int g_taskKey __asm__("d_09a5b724");
extern int g_switchOwner __asm__("d_09a5b728");
extern unsigned g_unnamedTasks __asm__("d_09a5b72c");
extern volatile short g_switchLocks __asm__("d_09d1317c");
extern STaskLock g_switchLock __asm__("d_09d1316c");
extern STaskLock g_stateLock __asm__("d_09d13174");
extern STask g_mainTask __asm__("d_09d13180");
extern const char g_file[] __asm__("s_09875d70");
extern const char g_mainName[] __asm__("s_09875dc8");
extern const char g_enableFailed[] __asm__("s_09875dcc");
extern const char g_threadName[] __asm__("s_09875df0");
extern const char g_functionReturned[] __asm__("s_09875dfc");
extern const char g_noMemory[] __asm__("s_09875e34");
extern const char g_startFailed[] __asm__("s_09875e70");
extern const char g_illegalTask[] __asm__("s_09875eb0");
extern const char g_illegalWakeup[] __asm__("s_09875edc");

char *strcpy(char *target, const char *source);
char *strncpy(char *target, const char *source, unsigned size);
void *memset(void *target, int value, unsigned size);
int pthread_key_create(int *key, void (*destroy)(void *value));
void *pthread_getspecific(int key);
int pthread_setspecific(int key, const void *value);
int pthread_self();
int sem_init(SSemaphore *semaphore, int isShared, unsigned value);
int sem_destroy(SSemaphore *semaphore);
int sem_post(SSemaphore *semaphore);
int ClockId_r(int process, int thread);
unsigned atomic_add_value(unsigned *value, unsigned increment);

int TimerTimeout_r(int clock, int flags, const void *notify, const unsigned long long *time, unsigned long long *remaining);
int SyncSemWait_r(SSemaphore *semaphore, int isTry);
int SchedYield(void);

void printAcbsLog(const char *format, ...) __asm__("FUN_08e830f0");
void reportAssertion(int condition, const char *file, int line) __asm__("FUN_08e8ba78");
void *allocateCleared(unsigned count, unsigned size) __asm__("FUN_0805e840");
void releaseMemory(void *memory) __asm__("FUN_0805e7a0");
void enterLock(STaskLock *lock) __asm__("FUN_0806b8b0");
void leaveLock(STaskLock *lock) __asm__("FUN_0806b908");
int getThreadId() __asm__("FUN_08083014");
int getThreadPriority(unsigned short id) __asm__("FUN_0808380c");
int setThreadPriority(int priority, unsigned short id) __asm__("FUN_08083788");
int readThreadClock(int thread, int clock) __asm__("FUN_08e89a04");
void setThreadName(int event, const char *format, const char *name) __asm__("FUN_08e89898");
int initTaskTrace() __asm__("FUN_08e897b8");
int startThread(void (*run)(STask *task), STask *task, const char *name) __asm__("FUN_08e887a4");
void terminateThread(unsigned short id) __asm__("FUN_08e88658");

void lockReader(void) __asm__("FUN_08e886d8");
void unlockReader(void) __asm__("FUN_08e88704");
void yieldTask(void) __asm__("FUN_08e880ac");

void destroyTask(STask *task) __asm__("FUN_08e87a40");
int initTasks() __asm__("FUN_08e87b04");
int disableTaskSwitch() __asm__("FUN_08e87c38");
int enableTaskSwitch() __asm__("FUN_08e87ccc");
void runTask(STask *task) __asm__("FUN_08e87d54");
STask *createTask(const char *name, TaskFunction function, int stackSize, void *argument) __asm__("FUN_08e87e30");
int changeTaskPriority(int change) __asm__("FUN_08e88038");
int sleepTicks(unsigned ticks) __asm__("FUN_08e880d8");
int wakeTask(STask *task) __asm__("FUN_08e881a4");
int getTaskTime() __asm__("FUN_08e8825c");

void destroyTask(STask *task)
{
    if (task) {
        task->m_name[0] = 0;
        task->m_thread = 0;
        task->m_clock = 0;
        sem_destroy(&task->m_wakeup);
        if (task != &g_mainTask)
            releaseMemory(task);
    }
    pthread_setspecific(g_taskKey, 0);
}

int initTasks()
{
    pthread_key_create(&g_taskKey, (void (*)(void *))destroyTask);
    g_switchLocks = 0;
    g_switchOwner = 0;
    memset(&g_mainTask, 0, sizeof(g_mainTask));
    g_mainTask.m_function = 0;
    g_mainTask.m_id = getThreadId();
    g_mainTask.m_thread = pthread_self();
    g_mainTask.m_argument = 0;
    if (sem_init(&g_mainTask.m_wakeup, 0, 0))
        reportAssertion(0, g_file, 230);
    strcpy(g_mainTask.m_name, g_mainName);
    g_mainTask.m_clock = ClockId_r(0, g_mainTask.m_thread);
    readThreadClock(g_mainTask.m_thread, g_mainTask.m_clock);
    pthread_setspecific(g_taskKey, &g_mainTask);
    initTaskTrace();
    return 0;
}

int disableTaskSwitch()
{
    int thread;
    enterLock(&g_stateLock);
    thread = pthread_self();
    if (thread == g_switchOwner) {
        g_switchLocks++;
        leaveLock(&g_stateLock);
        return 0;
    }
    leaveLock(&g_stateLock);
    enterLock(&g_switchLock);
    if (g_switchLocks)
        reportAssertion(0, g_file, 304);
    g_switchOwner = thread;
    g_switchLocks = 1;
    return 0;
}

int enableTaskSwitch()
{
    int result = -1;
    int thread = pthread_self();
    enterLock(&g_stateLock);
    if (thread == g_switchOwner && g_switchLocks > 0) {
        if (--g_switchLocks == 0) {
            g_switchOwner = 0;
            leaveLock(&g_switchLock);
        }
        result = 0;
    }
    leaveLock(&g_stateLock);
    if (result < 0)
        printAcbsLog(g_enableFailed);
    return result;
}

void runTask(STask *task)
{
    unsigned short id;
    enterLock(&g_stateLock);
    leaveLock(&g_stateLock);
    task->m_thread = pthread_self();
    task->m_clock = ClockId_r(0, task->m_thread);
    readThreadClock(task->m_thread, task->m_clock);
    pthread_setspecific(g_taskKey, task);
    if (task->m_name[0])
        setThreadName(TraceTaskStarted, g_threadName, task->m_name);
    task->m_function(task->m_argument);
    printAcbsLog(g_functionReturned, task->m_name);
    id = task->m_id;
    task->m_thread = 0;
    task->m_id = NoTask;
    if (pthread_self() == g_switchOwner && g_switchLocks > 0) {
        g_switchLocks = 0;
        g_switchOwner = NoTask;
        leaveLock(&g_switchLock);
    }
    for (;;)
        terminateThread(id);
}

STask *createTask(const char *name, TaskFunction function, int stackSize, void *argument)
{
    int id;
    int isInvalid;
    int error;
    STask *task = allocateCleared(1, sizeof(STask));
    if (!task) {
        printAcbsLog(g_noMemory, name);
        return 0;
    }
    task->m_id = NoTask;
    task->m_function = function;
    task->m_thread = 0;
    task->m_clock = 0;
    task->m_argument = argument;
    if (sem_init(&task->m_wakeup, 0, 0))
        reportAssertion(0, g_file, 482);
    if (name) {
        strncpy(task->m_name, name, TaskNameSize);
        task->m_name[TaskNameSize - 1] = 0;
    } else {
        unsigned number = atomic_add_value(&g_unnamedTasks, 1);
        char *position = task->m_name;
        *position++ = 'N';
        *position++ = 'A';
        *position++ = 'V';
        *position++ = '0' + number / 100 % 10;
        *position++ = '0' + number / 10 % 10;
        *position++ = '0' + number % 10;
        *position = 0;
    }
    enterLock(&g_stateLock);
    id = startThread(runTask, task, task->m_name);
    task->m_id = id;
    isInvalid = id == NoTask;
    error = -isInvalid;
    leaveLock(&g_stateLock);
    if (error) {
        printAcbsLog(g_startFailed, task->m_name);
        releaseMemory(task);
        return 0;
    }
    return task;
}

int changeTaskPriority(int change)
{
    STask *task = pthread_getspecific(g_taskKey);
    if (task) {
        setThreadPriority(getThreadPriority(task->m_id) + change, task->m_id);
        return getThreadPriority(task->m_id);
    }
    printAcbsLog(g_illegalTask);
    return -1;
}

static inline unsigned long long *remainingTime(int isIgnored)
{
    return (unsigned long long *)!isIgnored;
}

static inline short waitTimed(STask *task, unsigned long long time)
{
    int error = TimerTimeout_r(ClockMonotonic, TimeoutSemaphore, 0, &time, remainingTime(1));
    if (error < 0)
        error = -error;
    else
        error = SyncSemWait_r(&task->m_wakeup, 0);
    if (!error)
        return 1;
    if (error == TimedOut)
        return 0;
    SchedYield();
    return -1;
}

int sleepTicks(unsigned ticks)
{
    STask *task;
    if (ticks && (task = pthread_getspecific(g_taskKey))) {
        short result;
        unsigned long long time = ticks;
        time *= TickLength;
        lockReader();
        result = waitTimed(task, time);
        unlockReader();
        return result;
    }
    SchedYield();
    yieldTask();
    return 0;
}

int wakeTask(STask *task)
{
    if (!task) {
        printAcbsLog(g_illegalWakeup, task);
        return -1;
    }
    return sem_post(&task->m_wakeup) == -1 ? -1 : 0;
}

int getTaskTime()
{
    STask *task = pthread_getspecific(g_taskKey);
    if (task)
        return readThreadClock(task->m_thread, task->m_clock);
    return readThreadClock(pthread_self(), 0);
}
