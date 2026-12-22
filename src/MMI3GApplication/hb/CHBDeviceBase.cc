/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN17CHBMOSTDeviceListC1Ev=0x080631c8 _ZN17CHBMOSTDeviceListD1Ev=0x0806318c _ZN13CHBMOSTDeviceC1Eitti=0x08063ac0 _ZN13CHBMOSTDeviceD1Ev=0x08063ade _ZN16CHBFunctionEventC1Eittix=0x0809a89c _ZN16CHBFunctionEventD1Ev=0x0809a928 */
#include "CHBMOSTFunctionBlock.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
bool hbRemovePending(const unsigned short address) __asm__("FUN_0806457c");
extern const char sCHBDeviceBaseCpp[] __asm__("s_093d753c");

enum { BLOCK_INITIAL = 0, BLOCK_REQUESTED = 1, BLOCK_REMOVED = 3 };

enum { BLOCK_CLIENT_ADDED = 0 };

enum { EVENT_BLOCK_REMOVED = 13 };

class CHBMOSTDevice {
public:
    CHBMOSTDevice(int queueId, unsigned short address, unsigned short nodeId, int state);
    ~CHBMOSTDevice();

private:
    int m_0[3];
};

class CHBMOSTDeviceList {
public:
    CHBMOSTDeviceList();
    ~CHBMOSTDeviceList();
    int insert(const CHBMOSTDevice &device) __asm__("FUN_080648f0");

private:
    int m_0[8];
};

class CHBMOSTBroker {
public:
    void deregisterDevices(const CHBMOSTDeviceList &devices, int replace) __asm__("FUN_0808a128");
    void registerDevices(const CHBMOSTDeviceList &devices, int replace) __asm__("FUN_0808a17c");
};

class CHBClientList {
public:
    int count() const { return m_count; }

    int insert(CHBEventHandler *const &client) __asm__("FUN_0808f670");

    int add(CHBEventHandler *client) { return insert(client); }

private:
    int m_count;
    int m_4[5];
};

class CHBClientFunction {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void reset();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void removeListeners();
};

class CHBClientProxy {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void reset();

    void removeAll() __asm__("FUN_08097af4");
};

struct CHBClientProxyEntry {
    unsigned short m_functionId;
    CHBClientProxy *m_proxy;
};

class CHBClientProxyMap {
public:
    int count() const { return m_count; }

    const CHBClientProxyEntry &at(int index) const __asm__("FUN_0808ed84");
    int find(const unsigned short &functionId) const __asm__("FUN_080900fc");

private:
    int m_count;
    int m_4[6];
};

struct CHBClientFunctionEntry {
    unsigned short m_functionId;
    CHBClientFunction *m_function;
};

class CHBClientFunctionMap {
public:
    int count() const { return m_count; }

    const CHBClientFunctionEntry &at(int index) const __asm__("FUN_0808ee64");

private:
    int m_count;
    int m_4[6];
};

unsigned short functionId(const CHBClientFunction *function) __asm__("FUN_0808e864");

class CHBDeviceBase {
public:
    virtual ~CHBDeviceBase();

    int setActive(int active) __asm__("FUN_0808fa64");
    void attachClient(CHBEventHandler *client) __asm__("FUN_0808fb60");
    void remove() __asm__("FUN_08090184");
    void notifyListeners(const CHBFunctionEvent *event) __asm__("FUN_0808f79c");

    int isIdle() const { return m_state == BLOCK_INITIAL || m_state == BLOCK_REMOVED; }

    unsigned short address() const { return m_instanceId | m_fblockId << 8; }

private:
    unsigned char m_fblockId;
    unsigned char m_instanceId;
    CHBClientList m_clients;
    CHBClientFunctionMap m_functions;
    CHBMOSTBroker *m_broker;
    int m_64[7];
    CHBClientProxyMap m_proxies;
    int m_120[7];
    int m_state;
    int m_152;
    int m_passive;
    int m_160;
    int m_deregistered;
};

int CHBDeviceBase::setActive(int active)
{
    int result = 0;
    if ((active && (isIdle() || (m_state == BLOCK_REGISTERED && m_deregistered))) ||
        (!active && m_state == BLOCK_REGISTERED)) {
        if (m_fblockId != 0xff || m_instanceId != 0xff) {
            CHBMOSTDeviceList devices;
            devices.insert(CHBMOSTDevice(hbThreadId(), m_instanceId | m_fblockId << 8, 0, 1));
            result = 1;
            if (!active)
                m_broker->deregisterDevices(devices, 0);
            else
                m_broker->registerDevices(devices, 0);
            m_state = active ? BLOCK_REQUESTED : BLOCK_REMOVED;
            m_deregistered = 0;
        }
    }
    return result;
}

void CHBDeviceBase::attachClient(CHBEventHandler *client)
{
    if (!m_clients.add(client)) {
        hbAssertFailed(92, sCHBDeviceBaseCpp);
        return;
    }
    if (hbRemovePending(m_fblockId << 8 | m_instanceId))
        m_state = BLOCK_REGISTERED;
    if (m_state == BLOCK_REGISTERED) {
        CHBFunctionEvent event(EVENT_BLOCK_REGISTERED, address(), 0, 0, 0xffff);
        CHBFunctionBlockEvent *message = CHBFunctionBlockEvent::create(&event);
        message->m_receiver = client;
        message->send();
    } else if (m_clients.count() == 1 && !m_passive) {
        setActive(1);
    }
}

void CHBDeviceBase::remove()
{
    for (int i = 0; i < m_proxies.count(); i++) {
        CHBClientProxy *proxy = m_proxies.at(i).m_proxy;
        if (proxy) {
            proxy->removeAll();
            proxy->reset();
        }
    }
    for (int i = 0; i < m_functions.count(); i++) {
        CHBClientFunction *function = m_functions.at(i).m_function;
        if (function) {
            if (m_proxies.find(functionId(function)) == -1) {
                function->reset();
                function->removeListeners();
            }
        }
    }
    CHBFunctionEvent event(EVENT_BLOCK_REMOVED, address(), 0, 0, 0xffff);
    notifyListeners(&event);
    m_state = BLOCK_INITIAL;
}
