/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN12CHBEventListC1Ev=0x0805d3e0 _ZN8CHBMutexC1Ev=0x080583ac _ZN15CHBEventTargetsC1Ev=0x0804f47c _ZN13CHBDispatcherC1Ev=0x0804f2fc */
#pragma interface

void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");
void hbAtomicAdd(int *value, int n) __asm__("FUN_08042918");
void hbPostSemaphore(int *value, int n) __asm__("FUN_080431a0");

extern const char dispatcherFile[] __asm__("s_08076a78");

struct CHBEventTarget {
    int m_0[2];
    int m_thread;
    int m_pending;
};

class CHBDispatcher;

class CHBEvent {
public:
    virtual ~CHBEvent();
    virtual void vf8();
    virtual void vf12();
    virtual void deliver(CHBDispatcher *dispatcher);
    void retain() __asm__("FUN_0805cfa4");
    void release() __asm__("FUN_0805cfc8");

    CHBEventTarget *m_target;
};

class CHBEventList {
public:
    CHBEventList();
    CHBEvent *take() __asm__("FUN_0805d474");
    int append(CHBEvent *event) __asm__("FUN_0805d42c");
    void moveTo(CHBEventList &list) __asm__("FUN_0805d49a");
    int count() const { return m_count; }

private:
    int m_0[2];
    int m_count;
};

class CHBMutex {
public:
    CHBMutex();
    void lock() __asm__("FUN_080470d0");
    void unlock() __asm__("FUN_08047128");

private:
    int m_0[2];
};

class CHBEventTargets {
public:
    CHBEventTargets();

private:
    int m_0[11];
};

struct CHBWakeUpState {
    int m_0[3];
};

extern const CHBWakeUpState initialWakeUp __asm__("d_080774ec");

class CHBWakeUp {
public:
    CHBWakeUp()
    {
        m_state = initialWakeUp;
    }
    ~CHBWakeUp() {}
    int initialize() __asm__("FUN_0805640c");
    void signal() __asm__("FUN_0805647c");

private:
    CHBWakeUpState m_state;
};

class CHBDispatcher {
public:
    CHBDispatcher();
    void deliverLocal() __asm__("FUN_0804ef64");
    int process() __asm__("FUN_0804eff4");
    void post(CHBEvent *event) __asm__("FUN_0804f0a4");
    void postLocal(CHBEvent *event, int later) __asm__("FUN_0804f134");

private:
    CHBEventList m_local;
    CHBEventList m_later;
    CHBEventList m_posted;
    CHBEventList m_taken;
    CHBMutex m_lock;
    int m_mostPosted;
    int m_mostLocal;
    CHBEventTargets m_targets;
    CHBWakeUp m_wakeUp;
    unsigned short m_thread;
};

CHBDispatcher::CHBDispatcher() : m_mostPosted(0), m_mostLocal(0), m_thread(0x7fff)
{
    m_wakeUp.initialize();
}

void CHBDispatcher::deliverLocal()
{
    do {
        CHBEvent *event = m_local.take();
        while (event) {
            if (event->m_target)
                hbPostSemaphore(&event->m_target->m_pending, 1);
            event->deliver(this);
            delete event;
            event = m_local.take();
        }
        event = m_later.take();
        if (event) {
            event->release();
            event->deliver(this);
            delete event;
        }
    } while (m_local.count() + m_later.count() != 0);
}

int CHBDispatcher::process()
{
    CHBEvent *event = m_taken.take();
    if (!event) {
        m_lock.lock();
        m_posted.moveTo(m_taken);
        m_lock.unlock();
        event = m_taken.take();
    }
    if (event) {
        event->release();
        event->deliver(this);
        delete event;
        deliverLocal();
    }
    return m_taken.count() != 0;
}

void CHBDispatcher::post(CHBEvent *event)
{
    if (event->m_target && (unsigned short)event->m_target->m_thread != m_thread)
        hbAssertFailed(160, dispatcherFile);
    m_lock.lock();
    int count = m_posted.append(event) + m_taken.count();
    if (count > m_mostPosted)
        m_mostPosted = count;
    event->retain();
    m_lock.unlock();
    m_wakeUp.signal();
}

void CHBDispatcher::postLocal(CHBEvent *event, int later)
{
    if (event->m_target && (unsigned short)event->m_target->m_thread != m_thread)
        hbAssertFailed(209, dispatcherFile);
    if (event->m_target)
        hbAtomicAdd(&event->m_target->m_pending, 1);
    int count;
    if (later) {
        event->retain();
        count = m_later.append(event) + m_local.count();
    } else {
        count = m_local.append(event) + m_later.count();
    }
    if (count > m_mostLocal)
        m_mostLocal = count;
}
