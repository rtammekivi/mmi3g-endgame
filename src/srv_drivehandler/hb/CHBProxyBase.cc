/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN20CHBProxySubscriptionC1EjiP16CHBProxyListener=0x08071a54 _ZN24CHBProxySubscriptionCopyC1Ev=0x08071d40 _ZN24CHBProxySubscriptionCopyD1Ev=0x08071ffc _ZN20CHBProxyNotificationC1ERK15CHBProxyAddressii=0x08070f60 _Znwj=0x080550a0 _ZN9CHBStringC1Ej=0x08050494 _ZN9CHBStringC1ERKS_=0x08050474 _ZN9CHBStringD1Ev=0x0804fd4c _ZTV12CHBProxyBase=0x0807dc00 _ZN12CHBProxyBaseD0Ev=0x0807203c _ZN12CHBProxyBaseD1Ev=0x080720a0 _ZN13CHBProxyEntryD2Ev=0x0804c1f8 _ZN21CHBProxySubscriptionsD1Ev=0x08072024 _ZN17CInterfaceVersionD1Ev=0x0805b37e _ZdlPv=0x08054dcc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08050968 _ZN8CHBTraceD1Ev=0x0805091c */
#define CHBSTRING_CAPACITY_CTOR
#include "CHBProxyBase.h"
#include "CHBTrace.h"

extern "C" size_t strlen(const char *text);

class CHBProcess {
public:
    const char *name() const { return m_name; }

private:
    const char *m_name;
};

CHBProcess *currentProcess() __asm__("FUN_08043804");
const char *hbServerName(CHBProcess *process, const char *name) __asm__("FUN_0804d16c");

extern const CHBTraceInfo traceStopNotification __asm__("d_08080d18");
extern const char proxyFile[] __asm__("s_0807dc1c");
extern const char proxyKeyFormat[] __asm__("s_0807dc30");
extern const char unknownRequest[] __asm__("s_0807dd08");
extern const CHBString noProxyKey __asm__("d_08080614");

static inline int isAttribute(unsigned id)
{
    return id > 0xbfffffff;
}

static inline int isResponse(int id)
{
    return id < 0;
}

static inline int isRemote(unsigned id)
{
    return isAttribute(id) | isResponse(id);
}

static inline int isAddressed(int subscribed, int sequence)
{
    return subscribed == 0 || sequence == subscribed;
}

void CHBProxyBase::setAllStates(int state)
{
    m_versionState = state;
    for (unsigned i = 0; i < m_info->m_attributeCount && m_attributeStates; i++)
        m_attributeStates[i] = m_versionState;
    for (unsigned i = 0; i < m_info->m_responseCount && m_responseStates; i++)
        m_responseStates[i] = m_versionState;
}

CHBString hbProxyKey(const char *interface, const char *name)
{
    if (!interface) {
        hbAssertFailed(78, proxyFile);
    } else if (!name) {
        hbAssertFailed(78, proxyFile);
    } else {
        const char *server = hbServerName(currentProcess(), name);
        unsigned size = strlen(server) + strlen(interface);
        CHBString key(size + 1);
        key.format(proxyKeyFormat, server, interface);
        return key;
    }
    return noProxyKey;
}

void CHBProxyBase::dispatch(unsigned id, unsigned request, unsigned type, int sequence)
{
    const CHBProxySubscriptions &subscriptions = m_subscriptions;
    CHBProxySubscription key(id, -1, 0);
    int i = subscriptions.find(key);
    if (i >= 0) {
        do {
            int subscribed = m_subscriptions.at(i).m_sequence;
            if (isAddressed(subscribed, sequence)) {
                notify(request, type, subscribed, m_subscriptions.at(i).m_listener);
                if (subscribed > 0) {
                    m_subscriptions.removeAt(i--);
                }
            }
            i++;
        } while (i < m_subscriptions.count() && m_subscriptions.at(i).m_id == id);
    }
}

CHBProxyBase::~CHBProxyBase()
{
    if (m_channel.isKnown())
        requestVersion(1, 1);
}

void CHBProxyBase::stopNotification(unsigned id)
{
    if (m_connected) {
        requestVersion(258, id);
    } else {
        CHBTrace trace(&traceStopNotification);
        trace.error("Component '%s': cannot stop notification id %d  because proxy is not connected!", currentProcess()->name(), id);
    }
}

void CHBProxyBase::release(int force, CHBProxyListener *listener)
{
    if (listener)
        removeSubscription(Connection, 0, listener);
    m_references--;
    if (force || m_references == 0) {
        removeFromRegistry();
        delete this;
    }
}

void CHBProxyBase::unsubscribe(unsigned id, CHBProxyListener *listener)
{
    removeSubscription(id, 0, listener);
    if (!isSubscribed(id)) {
        stopNotification(id);
        if (isRemote(id))
            setAttributeState(id, 0);
    }
}

void CHBProxyBase::unsubscribeAll(CHBProxyListener *listener, int stop)
{
    int i = 0;
    int found = 0;
    while (i < m_subscriptions.count()) {
        if (m_subscriptions.at(i).m_listener == listener) {
            found = 1;
            unsigned id = m_subscriptions.at(i).m_id;
            if (m_subscriptions.at(i).m_sequence == 0)
                removeSubscription(m_subscriptions.at(i).m_id, 0, listener);
            else
                m_subscriptions.remove(i, i);
            if (!isSubscribed(id) && isRemote(id))
                setAttributeState(id, 0);
        } else {
            i++;
        }
    }
    if (stop) {
        if (found) {
            if (m_subscriptions.count() == 0) {
                disconnect();
            } else {
                unsigned i = 0;
                if (i < m_info->m_attributeCount) {
                    unsigned id = 0xc0000000;
                    do {
                        if (!isAttributeUsed(id))
                            unsubscribe(id, listener);
                        i++;
                        id++;
                    } while (i < m_info->m_attributeCount);
                }
                i = 0;
                if (i < m_info->m_requestCount) {
                    unsigned id = 0x80000000;
                    do {
                        if (!isSubscribed(id))
                            unsubscribe(id, listener);
                        i++;
                        id++;
                    } while (i < m_info->m_requestCount);
                }
            }
        }
    }
}

void CHBProxyBase::onMessage(const CHBProxyNotification &message)
{
    if (message.m_id == Connection) {
        m_connected = message.m_type == 514;
        if (!m_connected)
            setAllStates(0);
        CHBProxySubscription key(message.m_id, -1, 0);
        int i = m_subscriptions.find(key);
        if (i >= 0) {
            CHBProxySubscriptionCopy listeners;
            do {
                listeners.append(m_subscriptions.at(i));
                i++;
            } while (i < m_subscriptions.count() && m_subscriptions.at(i).m_id == (unsigned)Connection);
            for (i = 0; i < listeners.count(); i++) {
                if (m_connected)
                    listeners[i].m_listener->onConnected(this);
                else
                    listeners[i].m_listener->onDisconnected(this);
            }
        }
    }
}

CHBProxyBase *hbConnectProxy(const char *interface, const char *name, CHBProxyCreator create, CHBProxyListener *listener,
                             int fatal)
{
    CHBProxyBase *proxy = hbGetProxy(interface, name, create, fatal, 0);
    if (proxy) {
        proxy->subscribe(CHBProxyBase::Connection, 0, listener);
        if (!proxy->m_channel.isLocal() || proxy->m_connected) {
            proxy->m_connected = 1;
            const CHBProxyAddress &address = proxy->m_address;
            CHBProxyNotification *message = new CHBProxyNotification(address, 514, CHBProxyBase::Connection);
            message->post();
        } else {
            proxy->requestVersion(1, 0);
        }
    }
    return proxy;
}

void CHBProxyBase::requestAttribute(unsigned id, CHBProxyListener *listener)
{
    if (isConnected(257, unknownRequest)) {
        if (!isSubscribed(id)) {
            startNotification(id);
        } else if (id > 0xbfffffff) {
            if (id == (unsigned)InterfaceVersion) {
                if (m_versionState == 2)
                    notify(InterfaceVersion, 514, 0, listener);
            } else {
                if (!m_attributeStates)
                    hbAssertFailed(122, proxyFile);
                if (!m_info->m_attributeCount)
                    hbAssertFailed(123, proxyFile);
                if (!m_attributeStates)
                    hbAssertFailed(125, proxyFile);
                else if (m_attributeStates[id] == 2)
                    notify(id, 514, 0, listener);
            }
        }
        subscribe(id, 0, listener);
    }
}
