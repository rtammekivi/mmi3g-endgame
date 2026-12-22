/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CHBEventListC1Ev=0x08094c54 _ZN8CHBMutexC1Ev=0x08081b74 _ZN15CHBEventTargetsC1Ev=0x08076e90 _ZN13CHBDispatcherC1Ev=0x08076d10 __movstrSI12_i4=0x0804d180 */
#pragma interface

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbAtomicAdd(int *value, int n) __asm__("FUN_0804992c");
void hbPostSemaphore(int *value, int n) __asm__("FUN_0804bb68");

extern const char dispatcherFile[] __asm__("s_093d5310");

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
    void retain() __asm__("FUN_080943cc");
    void release() __asm__("FUN_080943f0");

    CHBEventTarget *m_target;
};

class CHBEventList {
public:
    CHBEventList();
    CHBEvent *take() __asm__("FUN_08094ce8");
    int append(CHBEvent *event) __asm__("FUN_08094ca0");
    void moveTo(CHBEventList &list) __asm__("FUN_08094d0e");
    int count() const { return m_count; }

private:
    int m_0[2];
    int m_count;
};

class CHBMutex {
public:
    CHBMutex();
    void lock() __asm__("FUN_0806b8b0");
    void unlock() __asm__("FUN_0806b908");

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

extern const CHBWakeUpState initialWakeUp __asm__("d_093d5ddc");

class CHBWakeUp {
public:
    CHBWakeUp()
    {
        m_state = initialWakeUp;
    }
    ~CHBWakeUp() {}
    int initialize() __asm__("FUN_0807fa84");
    void signal() __asm__("FUN_0807faf4");

private:
    CHBWakeUpState m_state;
};

class CHBDispatcher {
public:
    CHBDispatcher();
    void deliverLocal() __asm__("FUN_08076938");
    int process() __asm__("FUN_080769c8");
    void post(CHBEvent *event) __asm__("FUN_08076a78");
    void postLocal(CHBEvent *event, int later) __asm__("FUN_08076b08");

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
