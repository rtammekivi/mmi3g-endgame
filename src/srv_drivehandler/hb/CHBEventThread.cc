/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN11CHBRunnableC2Ev=0x080596e0 _ZN14CHBEventThreadC1EP13CHBDispatcher=0x0804e8dc _ZTV14CHBEventThread=0x08076a10 */
#pragma interface
void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");
unsigned hbThreadId() __asm__("FUN_08059818");
unsigned hbParentThread(unsigned thread) __asm__("FUN_0805a010");
void hbSetCurrentComponent(const int &id) __asm__("FUN_0804dbc4");

extern const char eventFile[] __asm__("s_08076a5c");
class CHBEventTarget;

class CHBEvent {
public:
    virtual ~CHBEvent();
    void post(unsigned thread) __asm__("FUN_0804eb48");
    void post(unsigned thread, int later) __asm__("FUN_0804eb90");

    CHBEventTarget *m_target;
    int m_8;
    int m_12;
    int m_thread;
};

struct CHBDispatcherStatus {
    int m_0[5];
};

class CHBStateLock {
public:
    int isReady() __asm__("FUN_0805d104");
    int attach() __asm__("FUN_0805d06c");
    void wait() __asm__("FUN_0805d270");

private:
    int m_0[4];
};

struct CHBEventRegistration {
    int m_event;
    int m_4;
    int m_thread;
};

class CHBEventTargets {
public:
    void add(int event, CHBEventTarget *target) __asm__("FUN_0804f830");
    void dispatch(CHBEvent *event, int key, void (*handler)(CHBEvent *, CHBEventTarget *), CHBEventTarget *target) __asm__("FUN_0804fbc4");

private:
    int m_0[11];
};

class CHBDispatcher {
public:
    void post(CHBEvent *event) __asm__("FUN_0804f0a4");
    void postLocal(CHBEvent *event, int later) __asm__("FUN_0804f134");
    void status(CHBDispatcherStatus &status) __asm__("FUN_0804f1da");
    int process() __asm__("FUN_0804eff4");
    int attach() __asm__("FUN_0804e0e4");
    void registerTarget(int event, const CHBEventRegistration &registration) __asm__("FUN_0804ea9c");

    int isOwnedBy(const unsigned short &thread) const { return (short)m_thread == (short)thread; }

    int m_0[16];
    CHBEventTargets m_targets;
    int m_108[3];
    unsigned short m_thread;
    CHBStateLock m_state;
};

struct CHBDispatcherSlot {
    CHBDispatcherSlot() : m_thread(0x7fff) {}

    CHBDispatcher *m_dispatcher;
    CHBDispatcher *m_inherited;
    CHBDispatcher *m_active;
    unsigned short m_thread;
    void inherit(CHBDispatcher *dispatcher) { m_active = dispatcher; m_inherited = dispatcher; }
};

class CHBDispatcherTable {
public:
    void release();
    void reserve(unsigned size);
    int attach(unsigned thread, CHBDispatcher *dispatcher) __asm__("FUN_0804e3b0");
    int inherit() __asm__("FUN_0804e43c");
    int post(CHBEvent *event, unsigned thread, int later) __asm__("FUN_0804e4dc");
    int statuses(CHBDispatcherStatus *status, unsigned capacity);

    unsigned m_size;
    CHBDispatcherSlot *m_slots;
};

extern CHBDispatcherTable dispatchers __asm__("d_08080604");

int CHBDispatcher::attach()
{
    int attached = 0;
    if (dispatchers.attach(hbThreadId(), this) && m_state.isReady() && !m_state.attach())
        attached = 1;
    return attached;
}

int CHBDispatcherTable::attach(unsigned thread, CHBDispatcher *dispatcher)
{
    int attached = 0;
    if (thread == 0xffff)
        thread = hbThreadId();
    if (thread <= 0x7ffe && thread < m_size && !m_slots[thread].m_dispatcher) {
        if (dispatcher->m_thread == 0x7fff)
            dispatcher->m_thread = thread;
        CHBDispatcherSlot &slot = m_slots[thread];
        slot.m_dispatcher = dispatcher;
        slot.m_active = dispatcher;
        if (thread == hbThreadId())
            m_slots[thread].m_thread = thread;
        attached = 1;
    }
    return attached;
}

int CHBDispatcherTable::inherit()
{
    int inherited = 0;
    CHBDispatcher *dispatcher = 0;
    unsigned self = hbThreadId();
    unsigned thread = self;
    while (thread <= 0x7ffe && (thread < m_size) & (dispatcher == 0)) {
        dispatcher = m_slots[thread].m_dispatcher;
        if (!dispatcher)
            thread = hbParentThread(thread);
    }
    if (((dispatcher != 0) & (thread <= 0x7ffe)) != 0 && self < m_size && !m_slots[self].m_inherited) {
        m_slots[self].inherit(dispatcher);
        inherited = 1;
    }
    return inherited;
}

int CHBDispatcherTable::post(CHBEvent *event, unsigned thread, int later)
{
    int posted = 0;
    if (thread < m_size) {
        CHBDispatcher *dispatcher = m_slots[thread].m_active;
        if (dispatcher) {
            posted = 1;
            if (dispatcher->m_thread == event->m_thread)
                dispatcher->postLocal(event, later);
            else
                dispatcher->post(event);
        }
    }
    return posted;
}

int hbDispatcherStatuses(CHBDispatcherStatus *status, unsigned capacity) __asm__("FUN_0804e56c");
int hbDispatcherStatuses(CHBDispatcherStatus *status, unsigned capacity)
{
    CHBDispatcherTable &table = dispatchers;
    int count = 0;
    unsigned left = capacity;
    if (!status)
        left = 0;
    for (unsigned i = 0; ((i < table.m_size) & (left != 0)) != 0; i++) {
        const CHBDispatcherSlot *slot = table.m_slots + i;
        CHBDispatcher *dispatcher = slot->m_dispatcher;
        if (dispatcher && dispatcher->isOwnedBy(slot->m_thread)) {
            left--;
            dispatcher->status(*status++);
            count++;
        }
    }
    return count;
}

class CHBRunnable {
public:
    CHBRunnable();
    virtual ~CHBRunnable();
    virtual void run();
    void enter() __asm__("FUN_0805979c");
    void leave() __asm__("FUN_08059782");

private:
    int m_4;
};

class CHBEventThread : public CHBRunnable {
public:
    CHBEventThread(CHBDispatcher *dispatcher);
    virtual ~CHBEventThread();
    virtual void run() __asm__("FUN_0804e9e0");

private:
    CHBDispatcher *m_dispatcher;
    volatile int m_running;
};

CHBEventThread::CHBEventThread(CHBDispatcher *dispatcher) : m_dispatcher(dispatcher), m_running(1)
{
    dispatcher->attach();
    hbSetCurrentComponent(0xffff0000 | hbThreadId());
}

void CHBEventThread::run()
{
    int processed;
    do {
        enter();
        m_dispatcher->m_state.wait();
        enter();
        processed = m_dispatcher->process();
        leave();
    } while (m_running && processed);
}

void CHBDispatcher::registerTarget(int event, const CHBEventRegistration &registration)
{
    unsigned other = (unsigned short)registration.m_thread;
    unsigned own = m_thread;
    if (other != own)
        hbAssertFailed(387, eventFile);
    else
        m_targets.add(event, (CHBEventTarget *)&registration);
}

void CHBEvent::post(unsigned thread)
{
    unsigned target = thread;
    if (thread == 0xffff)
        target = (unsigned short)m_thread;
    if (!dispatchers.post(this, target, 0))
        delete this;
}
