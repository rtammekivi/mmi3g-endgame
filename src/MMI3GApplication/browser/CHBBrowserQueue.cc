/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:  */
class CHBFastMutex {
public:
    void lock() __asm__("FUN_0807c6b4");
    void unlock() __asm__("FUN_0807c6cc");

private:
    int m_0[2];
};

class CHBFastMutexGuard {
public:
    CHBFastMutexGuard(CHBFastMutex *mutex) : m_mutex(mutex) { m_mutex->lock(); }
    ~CHBFastMutexGuard() { m_mutex->unlock(); }

private:
    CHBFastMutex *m_mutex;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char s_file[] __asm__("s_094eb644");

struct CBrowserMsg {
    enum { Timer = 15 };

    int m_0[2];
    int m_kind;
};

class CGFIFOQueue {
public:
    void put(int priority, CBrowserMsg *msg) __asm__("FUN_08f76efc");
};

class CHBBrowserQueue {
public:
    int hasTimerMsg() __asm__("FUN_083a8774");
    void post(int priority, CBrowserMsg *msg) __asm__("FUN_083a8860");

private:
    CGFIFOQueue *fifo() __asm__("FUN_083a8814");

    int m_0;
    CHBFastMutex m_mutex;
    int m_timerMsgs;
};

int CHBBrowserQueue::hasTimerMsg()
{
    CHBFastMutexGuard guard(&m_mutex);
    return m_timerMsgs > 0;
}

void CHBBrowserQueue::post(int priority, CBrowserMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(48, s_file);
    else if (msg->m_kind == CBrowserMsg::Timer) {
        CHBFastMutexGuard guard(&m_mutex);
        m_timerMsgs++;
        fifo()->put(priority, msg);
    } else
        fifo()->put(priority, msg);
}
