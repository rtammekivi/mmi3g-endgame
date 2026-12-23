/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN13CHBThreadListC1ERK21CHBTimerServerEntries=0x080589ec _ZN13CHBThreadListD1Ev=0x08058a78 */
extern "C" void *memset(void *to, int value, unsigned size);
extern "C" void qsort(void *base, unsigned count, unsigned size, int (*compare)(const void *, const void *));
extern "C" int sprintf(char *to, const char *format, ...);

extern const char timerServerName[] __asm__("s_08075fe4");

struct CHBThreadRawInfo {
    unsigned short m_id;
    int m_priority;
    int m_thread;
    int m_process;
    unsigned long long m_runningTime __attribute__((packed));
    int m_policy;
    char m_name[68];
};

struct HBThreadClock {
    int m_thread;
    unsigned long long m_time __attribute__((packed));
};

struct CHBTimerServerEntries {
    int m_count;
    CHBThreadRawInfo m_entries[1];
};

class CHBThreadList {
public:
    CHBThreadList(const CHBTimerServerEntries &entries);
    ~CHBThreadList();

private:
    int m_0[25];
};

class CHBMutex {
public:
    void lock() __asm__("FUN_080470d0");
    void unlock() __asm__("FUN_08047128");

private:
    int m_0[2];
};

int hbProcessId() __asm__("FUN_080571a0");
int hbThreadClock(const int &thread, HBThreadClock &clock) __asm__("FUN_08055f28");
int hbReadThreadEntries(CHBThreadRawInfo *entries, int capacity) __asm__("FUN_0805a5a8");
int hbReplyThreadList(int requester, const CHBThreadList &list) __asm__("FUN_08058ab4");
int compareThreadEntries(const void *a, const void *b) __asm__("FUN_08048244");

struct CHBTimerServerLimits {
    int m_capacity;
    const int &m_thread;
    int m_priority;
    int m_policy;
};

class CHBTimerServer {
public:
    virtual ~CHBTimerServer();
    virtual void sendStatus(int requester) __asm__("FUN_080484c4");

private:
    int m_4[12];
    CHBMutex m_entriesLock;
    CHBTimerServerEntries *m_entries;
    CHBTimerServerLimits m_limits;
};

void CHBTimerServer::sendStatus(int requester)
{
    m_entriesLock.lock();
    int count = hbReadThreadEntries(m_entries->m_entries, m_limits.m_capacity - 1);
    m_entries->m_count = count;
    HBThreadClock clock;
    memset(&clock, 0, sizeof(clock));
    if (hbThreadClock(m_limits.m_thread, clock)) {
        m_entries->m_entries[m_entries->m_count].m_id = 0x7fff;
        m_entries->m_entries[m_entries->m_count].m_priority = m_limits.m_priority;
        m_entries->m_entries[m_entries->m_count].m_thread = clock.m_thread;
        m_entries->m_entries[m_entries->m_count].m_process = hbProcessId();
        m_entries->m_entries[m_entries->m_count].m_runningTime = clock.m_time;
        m_entries->m_entries[m_entries->m_count].m_policy = m_limits.m_policy;
        sprintf(m_entries->m_entries[m_entries->m_count].m_name, timerServerName);
        m_entries->m_count++;
    }
    qsort(m_entries->m_entries, m_entries->m_count, sizeof(CHBThreadRawInfo), compareThreadEntries);
    {
        CHBThreadList list(*m_entries);
        hbReplyThreadList(requester, list);
    }
    m_entriesLock.unlock();
}
