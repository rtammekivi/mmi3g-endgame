/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZTV14CHBEventThread=0x08076a10 _ZN14CHBEventThreadD1Ev=0x0804e970 _ZN11CHBRunnableD2Ev=0x080596fc */
unsigned hbThreadId() __asm__("FUN_08059818");
int hbKernelTrace(int event, int value, int extra) __asm__("FUN_08056134");

class CHBDispatcher {
public:
    CHBDispatcher();

private:
    int m_0[27];
};

class CHBSemaphore {
public:
    void post() __asm__("FUN_08056444");

private:
    int m_0[4];
};

class CHBStateLock {
public:
    CHBStateLock(CHBDispatcher *dispatcher, int shared);
    static int enter(int state) __asm__("FUN_0805d06c");
    void leave() __asm__("FUN_0805d13c");

private:
    int m_0[4];
};

class CHBThreadDispatcher : public CHBDispatcher {
public:
    CHBThreadDispatcher(int shared);
    void detach() __asm__("FUN_0804e144");
    void wakeUp() __asm__("FUN_0804e898");

private:
    CHBSemaphore m_wakeUp;
    CHBStateLock m_state;
};

void CHBThreadDispatcher::detach()
{
    CHBStateLock::enter(0);
    m_state.leave();
}

void CHBThreadDispatcher::wakeUp()
{
    hbKernelTrace(11, 0, 0);
    m_wakeUp.post();
}

struct CHBDispatcherSlot {
    CHBThreadDispatcher *m_dispatcher;
    int m_4[3];
};

class CHBDispatcherTable {
public:
    CHBThreadDispatcher *current() const __asm__("FUN_0804e530");

private:
    unsigned m_size;
    CHBDispatcherSlot *m_slots;
};

CHBThreadDispatcher *CHBDispatcherTable::current() const
{
    CHBThreadDispatcher *dispatcher = 0;
    unsigned thread = hbThreadId();
    if (thread != 0x7fff && thread < m_size)
        dispatcher = m_slots[thread].m_dispatcher;
    return dispatcher;
}

class CHBRunnable {
public:
    virtual ~CHBRunnable();

private:
    int m_4;
};

class CHBEventThread : public CHBRunnable {
public:
    virtual ~CHBEventThread();

private:
    CHBThreadDispatcher *m_dispatcher;
    int m_running;
};

CHBEventThread::~CHBEventThread()
{
    m_dispatcher->detach();
    m_dispatcher = 0;
}
