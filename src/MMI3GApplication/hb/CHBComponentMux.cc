/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN14CHBThreadAgentC2Ev=0x08073b84 _ZN14CHBThreadAgentD2Ev=0x08073ba8 _ZN16CHBThreadAddressC1Ev=0x08073cdc _ZN16CHBThreadAddressC1Eii=0x08073d1c _ZN16CHBThreadAddressC1ERKS_=0x08073d42 _ZN16CHBComponentListC1Ei=0x08072938 _ZN13CHBHolderListC1Ei=0x08072958 _ZN14CHBPointerListD2Ev=0x0805f374 _ZN20CHBComponentRegistryC1ERKS_=0x0806d82e _ZN20CHBComponentRegistryD1Ev=0x0806d81c _ZTV15CHBComponentMux=0x093d4e74 _ZN15CHBComponentMuxC1EPPFP18CHBComponentHoldervEiRK16CHBThreadAddressRK20CHBComponentRegistry=0x080734a4 _ZN15CHBComponentMuxD1Ev=0x08072cf0 _ZN15CHBComponentMuxD0Ev=0x08072bf4 */
#pragma interface
#include "CHBTrace.h"

int hbThreadId() __asm__("FUN_08083014");
void **hbThreadSlot(int key) __asm__("FUN_08080f34");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbCheckFailed(int line, const char *file, const char *text) __asm__("FUN_0807eea8");
int hbCurrentComponent() __asm__("FUN_0807543c");
void hbSetCurrentComponent(const int &id) __asm__("FUN_08075598");
void hbRunComponentHook(const int &id) __asm__("FUN_0806ff08");
const char *&hbApplicationName() __asm__("FUN_0804d424");

extern const char componentMuxFile[] __asm__("s_093d4ea0");
extern const char interfaceMissing[] __asm__("s_093d4eb4");
extern const char noText[] __asm__("d_093d4ee4");
extern const char requestedInterfaceMissing[] __asm__("s_093d4ee8");
extern const CHBTraceInfo loadTrace __asm__("d_09a6b3a0");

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
    const char *name(const CHBThreadAddress &address) const __asm__("FUN_0806d94c");
    int interface(const CHBThreadAddress &address) const __asm__("FUN_0806d9a4");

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
    CHBComponent *&at(int i) __asm__("FUN_0805f3e4");
    void set(int i, CHBComponent *component) __asm__("FUN_08072978");
    void insert(int i, CHBComponent *component) __asm__("FUN_08073464");
};

class CHBHolderList : public CHBPointerList {
public:
    explicit CHBHolderList(int capacity);
    CHBComponentHolder *&at(int i) __asm__("FUN_0805f3e4");
    void set(int i, CHBComponentHolder *holder) __asm__("FUN_08072a8c");
    void insert(int i, CHBComponentHolder *holder) __asm__("FUN_08073484");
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
    void add(CHBThreadAgent *agent) __asm__("FUN_080765f8");
    void remove(CHBThreadAgent *agent) __asm__("FUN_08076648");
};

extern CHBAgentList agents __asm__("d_09a6b3ac");

class CHBComponentMux;

class CHBComponentMuxLocal {
public:
    CHBComponentMux *operator->() const { return get(); }
    CHBComponentMux *get() const { return (CHBComponentMux *)*hbThreadSlot(m_key); }
    int operator!() const __asm__("FUN_080727b8");
    void assign(CHBComponentMux *const &mux) __asm__("FUN_08063b48");
    void set(CHBComponentMux *mux) { assign(mux); }

private:
    int m_0[3];
    int m_key;
};

int operator!=(const CHBComponentMux *mux, const CHBComponentMuxLocal &local) __asm__("FUN_080727e0");
extern CHBComponentMuxLocal componentMux __asm__("d_09a6b384");

class CHBComponentMux : public CHBThreadAgent {
public:
    CHBComponentMux(CHBComponentFactory *factories, int count, const CHBThreadAddress &address,
                    const CHBComponentRegistry &registry);
    virtual ~CHBComponentMux();
    virtual void receive(CHBMessage &message) __asm__("FUN_08073024");
    static void create(CHBComponentFactory *factories, int count, const CHBThreadAddress &address,
                       const CHBComponentRegistry &registry) __asm__("FUN_08073554");
    static void destroy() __asm__("FUN_08072808");
    static void installMain(CHBComponent *component) __asm__("FUN_080729d0");
    static CHBComponent *mainComponent() __asm__("FUN_08072ae4");

private:
    void load(int index) __asm__("FUN_08072de0");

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

void CHBComponentMux::installMain(CHBComponent *component)
{
    if (!(0 != componentMux)) {
        hbAssertFailed(106, componentMuxFile);
        return;
    }
    if (componentMux->m_components.at(0))
        hbAssertFailed(109, componentMuxFile);
    else
        componentMux->m_components.set(0, component);
    if (component != componentMux->m_components.at(0))
        hbAssertFailed(113, componentMuxFile);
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
