#ifndef CHBTHREAD_H
#define CHBTHREAD_H

#pragma interface

struct CHBChannel;
struct CHBThreadInfo;
class CHBRunnable;

enum { INVALID_THREAD_ID = 0x7fff, CURRENT_THREAD_ID = 0xffff, INVALID_PULSE = 0x7fffffff };

struct CHBSemaphoreData {
    int m_0[8];
};

class CHBSemaphore {
public:
    void create(int count, int max, int shared) __asm__("FUN_08056d08");
    int wait(int timeout) __asm__("FUN_08056e44");
    void post() __asm__("FUN_08057000");

protected:
    CHBSemaphoreData m_data;
};

class CHBEvent : public CHBSemaphore {
public:
    CHBEvent(int signalled, int shared);
    ~CHBEvent();
};

class CHBMutex {
public:
    CHBMutex();
    ~CHBMutex();
    void lock() __asm__("FUN_080470d0");
    void unlock() __asm__("FUN_08047128");

private:
    int m_0[2];
};

struct CHBThreadSettings {
    int m_watchdogTime;
    int m_priority;
    unsigned m_stackSize;
    unsigned short m_12;
    unsigned short m_14;
};

class CHBThreadIdentity {
public:
    CHBThreadIdentity(const CHBThreadSettings &settings, unsigned short id);

private:
    unsigned short m_id;
    int m_watchdogTime;
    int m_priority;
    unsigned m_stackSize;
    unsigned short m_16;
    unsigned short m_18;
};

class CHBCleanupStack {
public:
    CHBCleanupStack();
    ~CHBCleanupStack();
    void runAll() __asm__("FUN_0805b148");

private:
    typedef void (*Handler)();
    Handler &top() __asm__("FUN_0805b130");
    void pop() __asm__("FUN_0805b0a4");

    int m_count;
    int m_4[3];
};

class CHBThread;

class CHBWatchdogClient {
public:
    CHBWatchdogClient();
    virtual ~CHBWatchdogClient();
};

class CHBWDog;

class CHBThreadWatchdogClient : public CHBWatchdogClient {
public:
    CHBThreadWatchdogClient(CHBThread *thread, int action);
    ~CHBThreadWatchdogClient();
    void interrupt(CHBWDog *watchdog) __asm__("FUN_0805e3a8");
    void warn(CHBWDog *watchdog) __asm__("FUN_0805e6a8");
    void expire(CHBWDog *watchdog) __asm__("FUN_0805e6e4");

private:
    int m_action;
    CHBThread *m_thread;
};

class CHBWDog {
public:
    CHBWDog(CHBChannel *channel, int pulse, CHBThreadWatchdogClient *client, int interval, unsigned percent);
    ~CHBWDog();
    int check() __asm__("FUN_0805eb48");
    void trigger() __asm__("FUN_0805ea84");
    void suspend() { m_suspended = 1; }

private:
    CHBChannel *m_channel;
    int m_pulse;
    CHBMutex m_lock;
    int m_interval;
    int m_warningInterval;
    int m_expired;
    int m_current;
    int m_suspended;
    int m_stopped;
    CHBThreadWatchdogClient *m_client;
    unsigned long long m_times[2];
};

class CHBThread {
public:
    CHBThread(const char *name, const CHBThreadSettings &settings, int pulse, CHBChannel *channel, const int &action,
              int watched, unsigned percent, int processId, unsigned short id);
    ~CHBThread();
    const char *name() __asm__("FUN_08059be0");
    int setPriority(int priority) __asm__("FUN_08057890");
    void getInfo(CHBThreadInfo &info) __asm__("FUN_0805a544");
    unsigned long long cpuTime() __asm__("FUN_08057930");
    void terminate() __asm__("FUN_0805a2ec");
    int destroyTimer();

    char m_tag[4];
    char m_name[64];
    CHBThread *m_next;
    CHBEvent m_exit;
    CHBEvent *m_started;
    int m_tid;
    int m_processId;
    int m_nodeId;
    unsigned short m_creatorId;
    int m_finished;
    int m_pulse;
    CHBChannel *m_channel;
    CHBMutex m_runnableLock;
    CHBRunnable *m_runnable;
    CHBThreadIdentity m_identity;
    unsigned short m_id;
    CHBThreadSettings m_settings;
    CHBCleanupStack m_cleanup;
    CHBThreadWatchdogClient m_watchdogClient;
    CHBWDog m_watchdog;
    int m_hasPriority;
    void *m_slots[1];
};

struct CHBThreadStart {
    CHBEvent *m_started;
    void *m_argument;
    CHBThread *m_thread;
    void (*m_entry)(void *argument, CHBThread *thread);
};

class CHBThreadFactory;

class CHBThreadManager {
public:
    CHBThreadManager(CHBThread *main, const char *processName, int action, int percent, CHBChannel *channel,
                     int watched, int processId, CHBThreadFactory *factory);
    ~CHBThreadManager();
    static void *operator new(unsigned size) throw() __asm__("FUN_08054d14");
    static void operator delete(void *memory) __asm__("FUN_08054d7c");
    CHBThread *find(unsigned short id) __asm__("FUN_0805e874");
    CHBThread **slot(unsigned short id) __asm__("FUN_0805e7f8");
    int getInfos(CHBThreadInfo *infos, int count) __asm__("FUN_0805e8d8");
    int getInfo(unsigned short id, CHBThreadInfo &info) __asm__("FUN_0805e93c");

    CHBThread *m_main;
    const char *m_processName;
    CHBThread *m_threads;
    CHBMutex m_lock;
    int m_percent;
    int m_action;
    CHBChannel *m_channel;
    int m_watched;
    int m_processId;
    CHBThreadFactory *m_factory;
};

class CHBThreadLocalBase {
public:
    CHBThreadLocalBase();
    virtual ~CHBThreadLocalBase();
    virtual void create(void **slot) = 0;
    virtual void destroy(void **slot) = 0;

    CHBThreadLocalBase *m_previous;
    CHBThreadLocalBase *m_next;
    int m_key;
};

struct CHBThreadStartup {
    const char *m_name;
    const char *m_processName;
    int m_8;
    int m_action;
    int m_percent;
    CHBChannel *m_channel;
    int m_watched;
    int m_processId;
    CHBThreadFactory *m_factory;
};

extern CHBThreadManager *g_threadManager __asm__("d_0807fae8");
extern int g_threadsStarted __asm__("d_0807fad8");
extern int g_threadSlots __asm__("d_0807fadc");
extern CHBThreadLocalBase *g_lastThreadLocal __asm__("d_0807fae0");
extern CHBThreadLocalBase *g_firstThreadLocal __asm__("d_0807fae4");

int hbGetPid() __asm__("FUN_080571a0");
int hbThreadSelf() __asm__("FUN_08057974");
void hbSetThreadName(const char *name) __asm__("FUN_08057418");
void hbExitThread() __asm__("FUN_0805790c") __attribute__((noreturn));
int hbSetCurrentThread(CHBThread *thread) __asm__("FUN_080576f0");
CHBThread *hbCurrentThread() __asm__("FUN_0805781c");
int hbCreateThreadKey() __asm__("FUN_08057724");
void hbDeleteThreadKey() __asm__("FUN_08057764");
int hbInstallWatchdogSignal() __asm__("FUN_0805e284");
int hbRemoveWatchdogSignal() __asm__("FUN_0805e2e4");
unsigned short hbResolveThreadId(unsigned short id) __asm__("FUN_08059848");
int hbCancelTimer(CHBChannel *channel, int pulse) __asm__("FUN_08056000");
CHBThread *hbCreateThreadObject(const char *name, CHBChannel *channel, const int &action, int watched, unsigned percent,
                                int processId, CHBThreadFactory *factory) __asm__("FUN_08059bf4");
void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");
void hbLogSystem(int channel, int level, const char *format, ...) __asm__("FUN_08058ce8");
extern const char messageDestroyTimer[] __asm__("s_08077a5c");

inline int CHBThread::destroyTimer()
{
    if (!hbCancelTimer(m_channel, m_pulse)) {
        hbLogSystem(0, 4, messageDestroyTimer);
        return 0;
    }
    m_pulse = 0;
    return 1;
}

#endif
