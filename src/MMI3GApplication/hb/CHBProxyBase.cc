/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN20CHBProxySubscriptionC1EjiP16CHBProxyListener=0x08092ee4 _ZN24CHBProxySubscriptionCopyC1Ev=0x08093214 _ZN24CHBProxySubscriptionCopyD1Ev=0x080934d0 _ZN21CHBProxySubscriptionsC1Eii=0x080936a0 _ZN10CHBChannelC1ERKS_=0x08073d42 _ZN17CInterfaceVersionC1ERKS_=0x08084d7e _ZN20CHBProxyNotificationC1ERK15CHBProxyAddressii=0x0806e688 _ZN13CHBProxyEntryC2EPKc=0x080724d8 _Znwj=0x0807e738 _ZN9CHBStringC1Ej=0x08079034 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 strlen=0x0804cc08 */
#define CHBSTRING_CAPACITY_CTOR
#include "CHBProxyBase.h"

extern "C" size_t strlen(const char *text);

class CHBProcess;
CHBProcess *currentProcess() __asm__("FUN_0804d424");
const char *hbServerName(CHBProcess *process, const char *name) __asm__("FUN_08074634");

extern const char proxyFile[] __asm__("s_093d78d0");
extern const char proxyKeyFormat[] __asm__("s_093d78e4");
extern const char unknownRequest[] __asm__("s_093d79bc");
extern const CHBString noProxyKey __asm__("d_09a6b4c0");
extern const CHBChannel noChannel __asm__("d_09a6b3b0");
extern const CInterfaceVersion noVersion __asm__("d_09a6b5e8");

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

void hbReleaseProxy(const char *interface, const char *name, int force, CHBProxyListener *listener)
{
    CHBString key = hbProxyKey(interface, name);
    CHBProxyBase *proxy = hbFindProxy(key.c_str());
    if (proxy)
        proxy->release(force, listener);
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
