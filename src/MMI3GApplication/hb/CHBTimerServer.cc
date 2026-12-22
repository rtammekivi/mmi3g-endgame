/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CHBServerThreadC2Ev=0x08069fbc _ZTV14CHBTimerServer=0x093d4624 _ZN12CHBSemaphoreC1ERiiii=0x0807fbd8 _ZN8CHBMutexC1Ev=0x08081b74 _ZN14CHBTimerServerC1EP14CHBTimerStatusiiiii=0x0806c824 _Znwj=0x0807e738 */
#pragma interface

void *operator new(__SIZE_TYPE__ size) throw();

class CHBServerThread {
public:
    CHBServerThread();
    virtual ~CHBServerThread();
};

class CHBSemaphore {
public:
    CHBSemaphore(int &owner, int count, int a, int b);
    void signal() __asm__("FUN_0807fcb0");

private:
    int m_0[8];
};

class CHBMutex {
public:
    CHBMutex();
    void lock() __asm__("FUN_0806b8b0");
    void unlock() __asm__("FUN_0806b908");

private:
    int m_0[2];
};

struct CHBTimerStatus {
    int m_requester;
    int m_4;
};

struct CHBTimerServerEntry {
    int m_0[24];
};

struct CHBTimerServerEntries {
    int m_count;
    CHBTimerServerEntry m_entries[1];
};

class CHBTimerServer : public CHBServerThread {
public:
    CHBTimerServer(CHBTimerStatus *status, int timers, int process, int priority, int policy, int period);
    virtual ~CHBTimerServer();
    void request(int requester) __asm__("FUN_0806c9e4");

private:
    int m_owner;
    CHBSemaphore m_wakeUp;
    CHBMutex m_statusLock;
    CHBTimerStatus *m_status;
    CHBMutex m_entriesLock;
    CHBTimerServerEntries *m_entries;
    int m_capacity;
    int m_process;
    int m_priority;
    int m_policy;
    int m_period;
};

CHBTimerServer::CHBTimerServer(CHBTimerStatus *status, int timers, int process, int priority, int policy, int period)
    : m_owner(-1), m_wakeUp(m_owner, 1, 0, 0), m_status(status), m_entries(0),
      m_capacity(timers + 1), m_process(process), m_priority(priority), m_policy(policy), m_period(period)
{
    m_status->m_requester = 0;
    m_status->m_4 = 0;
    m_entries = (CHBTimerServerEntries *)operator new(m_capacity * sizeof(CHBTimerServerEntry) + sizeof(int));
}

void CHBTimerServer::request(int requester)
{
    m_statusLock.lock();
    if (m_status->m_requester == 0)
        m_status->m_requester = requester;
    m_statusLock.unlock();
    m_wakeUp.signal();
}
