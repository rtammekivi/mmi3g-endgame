/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN11CHBRunnableC2Ev=0x08082edc _ZN14CHBEventThreadC1EP13CHBDispatcher=0x080762b0 _ZTV14CHBEventThread=0x093d52a8 */
#pragma interface

void *operator new[](__SIZE_TYPE__ size);
void operator delete[](void *p);
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
unsigned hbThreadId() __asm__("FUN_08083014");
unsigned hbParentThread(unsigned thread) __asm__("FUN_08083898");
void hbSetCurrentComponent(const int &id) __asm__("FUN_08075598");

extern const char eventFile[] __asm__("s_093d52f4");

class CHBDispatcher;
class CHBEventTarget;

class CHBEvent {
public:
    virtual ~CHBEvent();
    void post(unsigned thread) __asm__("FUN_0807651c");
    void post(unsigned thread, int later) __asm__("FUN_08076564");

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
    int isReady() __asm__("FUN_0809452c");
    int attach() __asm__("FUN_08094494");
    void wait() __asm__("FUN_0809472c");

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
    void add(int event, CHBEventTarget *target) __asm__("FUN_08077244");
    void dispatch(CHBEvent *event, int key, void (*handler)(CHBEvent *, CHBEventTarget *), CHBEventTarget *target) __asm__("FUN_080775d8");

private:
    int m_0[11];
};

class CHBDispatcher {
public:
    void post(CHBEvent *event) __asm__("FUN_08076a78");
    void postLocal(CHBEvent *event, int later) __asm__("FUN_08076b08");
    void status(CHBDispatcherStatus &status) __asm__("FUN_08076bae");
    int process() __asm__("FUN_080769c8");
    int attach() __asm__("FUN_08075ab8");
    void registerTarget(int event, const CHBEventRegistration &registration) __asm__("FUN_08076470");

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

extern CHBDispatcherSlot noSlots[] __asm__("d_09a3127c");

class CHBDispatcherTable {
public:
    void release();
    void reserve(unsigned size);
    int attach(unsigned thread, CHBDispatcher *dispatcher) __asm__("FUN_08075d84");
    int inherit() __asm__("FUN_08075e10");
    int post(CHBEvent *event, unsigned thread, int later) __asm__("FUN_08075eb0");
    int statuses(CHBDispatcherStatus *status, unsigned capacity);

    unsigned m_size;
    CHBDispatcherSlot *m_slots;
};

extern CHBDispatcherTable dispatchers __asm__("d_09a6b4b0");

int CHBDispatcher::attach()
{
    int attached = 0;
    if (dispatchers.attach(hbThreadId(), this) && m_state.isReady() && !m_state.attach())
        attached = 1;
    return attached;
}

void hbReleaseDispatchers() __asm__("FUN_08075ce4");
void hbReleaseDispatchers()
{
    if (dispatchers.m_slots != noSlots)
        delete[] (char *)dispatchers.m_slots;
    dispatchers.m_slots = noSlots;
    dispatchers.m_size = 0;
}

void hbReserveDispatchers(unsigned size) __asm__("FUN_08075d24");
void hbReserveDispatchers(unsigned size)
{
    CHBDispatcherTable &table = dispatchers;
    if (size) {
        table.m_size = size;
        table.m_slots = (CHBDispatcherSlot *)new char[size * sizeof(CHBDispatcherSlot)];
        if (!table.m_slots) {
            table.m_size = 0;
            table.m_slots = noSlots;
        } else {
            CHBDispatcherSlot *slot = table.m_slots;
            CHBDispatcherSlot *end = slot + table.m_size;
            for (; slot != end; slot++) {
                slot->m_active = 0;
                slot->m_inherited = 0;
                slot->m_dispatcher = 0;
                slot->m_thread = 0x7fff;
            }
        }
    }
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

int hbDispatcherStatuses(CHBDispatcherStatus *status, unsigned capacity) __asm__("FUN_08075f40");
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
    void enter() __asm__("FUN_08082f98");
    void leave() __asm__("FUN_08082f7e");

private:
    int m_4;
};

class CHBEventThread : public CHBRunnable {
public:
    CHBEventThread(CHBDispatcher *dispatcher);
    virtual ~CHBEventThread();
    virtual void run() __asm__("FUN_080763b4");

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

void CHBEvent::post(unsigned thread, int later)
{
    if (thread == 0xffff)
        thread = (unsigned short)m_thread;
    if (!dispatchers.post(this, thread, later))
        delete this;
}
