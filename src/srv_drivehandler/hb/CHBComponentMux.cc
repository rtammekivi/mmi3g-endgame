/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08050968 _ZN8CHBTraceD1Ev=0x0805091c _ZN9CHBStringD1Ev=0x0804fd4c _Znwj=0x080550a0 _ZN14CHBThreadAgentC2Ev=0x0804c80c _ZN14CHBThreadAgentD2Ev=0x0804c830 _ZN16CHBThreadAddressC1Eii=0x0804c9a4 _ZN16CHBThreadAddressC1ERKS_=0x0804c9ca _ZN16CHBComponentListC1Ei=0x0805c258 _ZN13CHBHolderListC1Ei=0x0805c278 _ZN14CHBPointerListD2Ev=0x0804b204 _ZN20CHBComponentRegistryC1ERKS_=0x0804914a _ZN20CHBComponentRegistryD1Ev=0x08049138 _ZTV15CHBComponentMux=0x08077da4 _ZN15CHBComponentMuxC1EPPFP18CHBComponentHoldervEiRK16CHBThreadAddressRK20CHBComponentRegistry=0x0805cd08 _ZN15CHBComponentMuxD1Ev=0x0805c554 _ZN15CHBComponentMuxD0Ev=0x0805c458 */
#pragma interface
#include "CHBString.h"
#include "CHBTrace.h"

int hbThreadId() __asm__("FUN_08059818");
void **hbThreadSlot(int key) __asm__("FUN_080577b0");
void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");
void hbCheckFailed(int line, const char *file, const char *text) __asm__("FUN_08055810");
int hbCurrentComponent() __asm__("FUN_0804da68");
void hbSetCurrentComponent(const int &id) __asm__("FUN_0804dbc4");
void hbRunComponentHook(const int &id) __asm__("FUN_0805bf90");
const char *&hbApplicationName() __asm__("FUN_08043804");

extern const char componentMuxFile[] __asm__("s_08077dd0");
extern const char interfaceMissing[] __asm__("s_08077de4");
extern const char noText[] __asm__("d_08077e14");
extern const char requestedInterfaceMissing[] __asm__("s_08077e18");
extern const char legacyComponent[] __asm__("s_08077e5c");
extern const char unknownEvent[] __asm__("s_08077e64");
extern const char componentLoaded[] __asm__("s_08077e68");
extern const char invalidDestination[] __asm__("s_08077e90");
extern const CHBTraceInfo receiveTrace __asm__("d_08080774");
extern const CHBTraceInfo loadTrace __asm__("d_08080780");

class CHBThreadAddress {
public:
    CHBThreadAddress();
    CHBThreadAddress(int thread, int process);
    CHBThreadAddress(const CHBThreadAddress &other);

    int m_process;
    unsigned short m_thread;
};

class CHBComponentRegistry {
public:
    CHBComponentRegistry(const CHBComponentRegistry &other);
    ~CHBComponentRegistry();
    const char *name(const CHBThreadAddress &address) const __asm__("FUN_08049268");
    int interface(const CHBThreadAddress &address) const __asm__("FUN_080492c0");

private:
    int m_0[2];
};

class CHBMessage {
public:
    virtual ~CHBMessage();
    virtual void vf8();
    virtual void send();
    virtual void vf16();
    virtual const char *const &name() const;
    CHBString sender(const CHBComponentRegistry &registry) const __asm__("FUN_0804c6cc");

    int m_4[6];
    int m_component;
    unsigned short m_thread;
    unsigned m_sender;
};

class CHBComponent {
public:
    virtual ~CHBComponent();
    virtual void receive(CHBMessage &message);
    const int &id() const { return m_id; }

private:
    int m_4;
    int m_id;
};

class CHBComponentHolder {
public:
    virtual ~CHBComponentHolder();

    void (*m_destroy)(void *object);
    void (*m_unload)(void *library);
    void *m_object;
    void *m_library;
};

typedef CHBComponentHolder *(*CHBComponentFactory)();

class CHBPointerList {
public:
    ~CHBPointerList();
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[3];
};

class CHBComponentList : public CHBPointerList {
public:
    explicit CHBComponentList(int capacity);
    CHBComponent *&at(int i) __asm__("FUN_0804b394");
    void set(int i, CHBComponent *component) __asm__("FUN_0805c298");
    void insert(int i, CHBComponent *component) __asm__("FUN_0805ccc8");
};

class CHBHolderList : public CHBPointerList {
public:
    explicit CHBHolderList(int capacity);
    CHBComponentHolder *&at(int i) __asm__("FUN_0804b394");
    void set(int i, CHBComponentHolder *holder) __asm__("FUN_0805c2f0");
    void insert(int i, CHBComponentHolder *holder) __asm__("FUN_0805cce8");
};

class CHBThreadAgent {
public:
    CHBThreadAgent();
    virtual ~CHBThreadAgent();
    virtual void receive(CHBMessage &message);

private:
    int m_4[3];
};

class CHBAgentList {
public:
    void add(CHBThreadAgent *agent) __asm__("FUN_0804ec24");
    void remove(CHBThreadAgent *agent) __asm__("FUN_0804ec74");
};

extern CHBAgentList agents __asm__("d_08080500");

class CHBComponentMux;

class CHBComponentMuxLocal {
public:
    CHBComponentMux *operator->() const { return get(); }
    CHBComponentMux *get() const { return (CHBComponentMux *)*hbThreadSlot(m_key); }
    int operator!() const __asm__("FUN_0805c108");
    void assign(CHBComponentMux *const &mux) __asm__("FUN_0804adf8");
    void set(CHBComponentMux *mux) { assign(mux); }

private:
    int m_0[3];
    int m_key;
};

int operator!=(const CHBComponentMux *mux, const CHBComponentMuxLocal &local) __asm__("FUN_0805c130");
extern CHBComponentMuxLocal componentMux __asm__("d_08080764");

class CHBComponentMux : public CHBThreadAgent {
public:
    CHBComponentMux(CHBComponentFactory *factories, int count, const CHBThreadAddress &address,
                    const CHBComponentRegistry &registry);
    virtual ~CHBComponentMux();
    virtual void receive(CHBMessage &message) __asm__("FUN_0805c888");
    static void create(CHBComponentFactory *factories, int count, const CHBThreadAddress &address,
                       const CHBComponentRegistry &registry) __asm__("FUN_0805cdb8");
    static void destroy() __asm__("FUN_0805c158");
    static CHBComponent *mainComponent() __asm__("FUN_0805c348");

private:
    void load(int index) __asm__("FUN_0805c644");

    CHBComponentFactory *m_factories;
    int m_current;
    CHBComponentList m_components;
    CHBHolderList m_holders;
    CHBThreadAddress m_address;
    const char *m_loader;
    CHBComponentRegistry m_registry;
};

void CHBComponentMux::destroy()
{
    if (0 != componentMux) {
        CHBComponentMux *mux = componentMux.get();
        agents.remove(mux);
        delete mux;
        componentMux.set(0);
    }
}

CHBComponent *CHBComponentMux::mainComponent()
{
    CHBComponent *component = 0;
    if (!(0 != componentMux)) {
        hbAssertFailed(66, componentMuxFile);
    } else {
        CHBComponentMux *mux = componentMux.get();
        int index = 0;
        if (index >= mux->m_components.count()) {
            hbAssertFailed(69, componentMuxFile);
        } else {
            if (!mux->m_components.at(0)) {
                if (!mux->m_factories[0]) {
                    hbAssertFailed(73, componentMuxFile);
                } else {
                    int previous = hbCurrentComponent();
                    int id = hbThreadId();
                    hbSetCurrentComponent(id);
                    hbRunComponentHook(id);
                    CHBComponentHolder *holder = mux->m_factories[0]();
                    if (!holder)
                        hbAssertFailed(88, componentMuxFile);
                    mux->m_holders.set(0, holder);
                    hbSetCurrentComponent(previous);
                }
            }
            component = mux->m_components.at(0);
            if (!component)
                hbAssertFailed(95, componentMuxFile);
        }
    }
    return component;
}

CHBComponentMux::~CHBComponentMux()
{
    int i = m_components.count();
    while (i-- > 0) {
        CHBComponent *component = m_components.at(i);
        if (component)
            m_components.set(i, 0);
        CHBComponentHolder *holder = m_holders.at(i);
        if (holder) {
            int id = hbThreadId() | i << 16;
            hbSetCurrentComponent(id);
            void *object = holder->m_object;
            void (*destroyObject)(void *) = holder->m_destroy;
            void *library = holder->m_library;
            void (*unload)(void *) = holder->m_unload;
            delete holder;
            destroyObject(object);
            unload(library);
            m_holders.set(i, 0);
        }
    }
    m_loader = 0;
}

static inline int interfaceOf(const CHBThreadAddress &address, const CHBComponentRegistry &registry)
{
    return registry.interface(address);
}

void CHBComponentMux::load(int index)
{
    if (index <= 0 || index >= m_components.count()) {
        hbAssertFailed(301, componentMuxFile);
        return;
    }
    CHBComponent *component = m_components.at(index);
    if (component)
        return;
    int first = interfaceOf(CHBThreadAddress(hbThreadId(), index), m_registry);
    if (((m_current != -1) | (first <= 0)) != 0 || first >= m_components.count() || m_holders.at(first) ||
        !m_factories[first]) {
        hbAssertFailed(317, componentMuxFile);
        return;
    }
    if (first == m_registry.interface(CHBThreadAddress(hbThreadId(), first))) {
        m_current = index;
        int id = hbThreadId() | first << 16;
        hbSetCurrentComponent(id);
        hbRunComponentHook(id);
        CHBComponentHolder *holder = m_factories[first]();
        if (!holder)
            hbAssertFailed(330, componentMuxFile);
        m_holders.set(first, holder);
        m_current = -1;
        CHBTrace trace(&loadTrace);
        if (!m_components.at(first)) {
            const char *application = hbApplicationName();
            trace.error(interfaceMissing, application, m_registry.name(CHBThreadAddress(hbThreadId(), first)));
        }
        if (!m_components.at(first))
            hbCheckFailed(347, componentMuxFile, noText);
        if (!m_components.at(index)) {
            const char *application = hbApplicationName();
            trace.error(requestedInterfaceMissing, application,
                        m_registry.name(CHBThreadAddress(hbThreadId(), index)));
        }
        if (!m_components.at(index))
            hbAssertFailed(358, componentMuxFile);
    }
}

static inline const char *eventName(const CHBMessage &message)
{
    return message.name() ? message.name() : unknownEvent;
}

void CHBComponentMux::receive(CHBMessage &message)
{
    CHBTrace trace(&receiveTrace);
    int index = message.m_component;
    unsigned short thread = message.m_thread;
    if (thread == hbThreadId()) {
        bool ready = true;
        CHBComponent *component = m_components.at(index);
        if (!component) {
            if (!index) {
                mainComponent();
            } else {
                CHBThreadAddress sender((unsigned short)message.m_sender, message.m_sender >> 16);
                m_loader = m_registry.name(sender);
                if (!m_loader) {
                    if (message.m_sender >> 16 == 0xffff)
                        m_loader = legacyComponent;
                    else
                        m_loader = noText;
                }
                load(index);
                const char *application = hbApplicationName();
                trace.info(componentLoaded, application, eventName(message), message.sender(m_registry).c_str());
                m_loader = 0;
            }
            component = m_components.at(index);
            if (!component) {
                hbAssertFailed(275, componentMuxFile);
                ready = false;
            }
        }
        if (ready) {
            m_current = index;
            CHBComponent *receiver = m_components.at(index);
            hbSetCurrentComponent(receiver->id());
            receiver->receive(message);
            m_current = -1;
        }
    } else {
        CHBString text;
        const char *event = eventName(message);
        text.format(invalidDestination, event, message.sender(m_registry).c_str());
        hbCheckFailed(292, componentMuxFile, text.c_str());
    }
}

CHBComponentMux::CHBComponentMux(CHBComponentFactory *factories, int count, const CHBThreadAddress &address,
                                 const CHBComponentRegistry &registry)
    : m_factories(factories), m_current(-1), m_components(count), m_holders(count), m_address(address), m_loader(0),
      m_registry(registry)
{
    for (int i = 0; i < count; i++) {
        m_components.insert(i, 0);
        m_holders.insert(i, 0);
    }
}

void CHBComponentMux::create(CHBComponentFactory *factories, int count, const CHBThreadAddress &address,
                             const CHBComponentRegistry &registry)
{
    if (!componentMux)
        componentMux.set(new CHBComponentMux(factories, count, address, registry));
    if (!(0 != componentMux))
        hbAssertFailed(38, componentMuxFile);
    else
        agents.add(componentMux.get());
}
