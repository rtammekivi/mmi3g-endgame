#ifndef CHBPROXYBASE_H
#define CHBPROXYBASE_H

#pragma interface

#include "CHBString.h"

typedef __SIZE_TYPE__ size_t;
void *operator new(size_t size) throw();
void *operator new[](size_t size) throw();

void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");

class CHBProxyBase;

class CHBProxyListener {
public:
    virtual ~CHBProxyListener();
    virtual void onConnected(CHBProxyBase *proxy);
    virtual void onDisconnected(CHBProxyBase *proxy);
};

struct CHBProxySubscription {
    CHBProxySubscription(unsigned id = 0, int sequence = 0, CHBProxyListener *listener = 0);

    unsigned m_id;
    int m_sequence;
    CHBProxyListener *m_listener;
};

bool hbIsGreater(const CHBProxySubscription &a, const CHBProxySubscription &b) __asm__("FUN_08071a68");

class CHBProxySubscriptionListBase {
public:
    CHBProxySubscriptionListBase(int capacity) { init(capacity); }
    void init(int capacity) __asm__("FUN_0805aec8");

    int m_count;
    int m_capacity;
};

class CHBProxySubscriptionList : public CHBProxySubscriptionListBase {
public:
    CHBProxySubscriptionList(int capacity);

    CHBProxySubscription *m_data;
    CHBProxySubscription m_default;
};

class CHBProxySubscriptionCopy {
public:
    CHBProxySubscriptionCopy();
    ~CHBProxySubscriptionCopy();
    int count() const { return m_count; }
    CHBProxySubscription &operator[](int index) __asm__("FUN_080724a4");
    void append(const CHBProxySubscription &subscription) __asm__("FUN_08072a7c");

private:
    int m_count;
    int m_capacity;
    CHBProxySubscription *m_data;
    int m_default[3];
};

class CHBProxySubscriptions {
public:
    CHBProxySubscriptions(int allowDuplicates, int capacity);
    ~CHBProxySubscriptions();
    int count() const { return m_count; }
    const CHBProxySubscription &at(int index) const __asm__("FUN_08072440");
    int find(const CHBProxySubscription &subscription) const __asm__("FUN_080723ac");
    void remove(int first, int last) __asm__("FUN_080724dc");
    void removeAt(int index) { remove(index, index); }

private:
    int m_count;
    int m_capacity;
    CHBProxySubscription *m_data;
    int m_default[3];
    int m_allowDuplicates;
    int m_order;
};

class CHBChannel {
public:
    CHBChannel(const CHBChannel &other);
    bool operator!=(const CHBChannel &other) const __asm__("FUN_080490a0");
    int isLocal() const __asm__("FUN_08049064");
    int isKnown() const __asm__("FUN_0804af60");

private:
    int m_0[2];
};

class CHBProxyAddress {
public:
    CHBProxyAddress();
    CHBProxyAddress(const CHBProxyAddress &other);

private:
    int m_0[2];
};

class CInterfaceVersion {
public:
    CInterfaceVersion(const CInterfaceVersion &other);
    ~CInterfaceVersion();

    short m_major;
    short m_minor;
    short m_patch;
};

struct CHBProxyInfo {
    int m_0;
    unsigned m_requestCount;
    unsigned m_attributeCount;
    int m_12;
    unsigned m_responseCount;
    int m_20;
    const unsigned *m_responses;
};

class CHBProxyNotification {
public:
    CHBProxyNotification(const CHBProxyAddress &receiver, int type, int id);
    virtual ~CHBProxyNotification();
    virtual void v2();
    virtual void post();

    char m_4[28];
    int m_type;
    int m_id;
    char m_40[16];
};

class CHBProxyEntry {
public:
    CHBProxyEntry(const char *key);
    virtual ~CHBProxyEntry();
    CHBProxyAddress createAddress(const char *key) __asm__("FUN_0804bdd8");
    void removeFromRegistry() __asm__("FUN_0804b8ec");

private:
    char m_4[12];
};

class CHBProxyBase : public CHBProxyEntry {
public:
    enum { Connection = -3, InterfaceVersion = -2 };

    CHBProxyBase(const char *key, const CHBChannel &channel, int capacity, const CHBProxyInfo *info,
                 int *attributeStates, int *responseStates);
    virtual ~CHBProxyBase();
    virtual void onMessage(const CHBProxyNotification &message) __asm__("FUN_08072a98");
    virtual void v3();
    virtual void notify(unsigned id, unsigned type, int sequence, CHBProxyListener *listener);

    void setAllStates(int state) __asm__("FUN_08071aa8");
    void setAttributeState(unsigned id, int state) __asm__("FUN_08071bd8");
    int isConnected(int id, const char *name) __asm__("FUN_08071cc8");
    void requestVersion(int id, int sequence) __asm__("FUN_08071e90");
    void disconnect() __asm__("FUN_08071f08");
    void stopNotification(unsigned id) __asm__("FUN_08071f34");
    void startNotification(unsigned id) __asm__("FUN_08071fa0");
    int isAttributeUsed(unsigned id) __asm__("FUN_08072404");
    int isSubscribed(unsigned id) __asm__("FUN_08072454");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_0807254c");
    void removeSubscription(unsigned id, int sequence, CHBProxyListener *listener) __asm__("FUN_08072644");
    void release(int force, CHBProxyListener *listener) __asm__("FUN_08072674");
    void unsubscribe(unsigned id, CHBProxyListener *listener) __asm__("FUN_080726c8");
    void unsubscribeAll(CHBProxyListener *listener, int stop) __asm__("FUN_0807273c");
    void subscribe(unsigned id, int sequence, CHBProxyListener *listener) __asm__("FUN_08072c0c");
    void requestAttribute(unsigned id, CHBProxyListener *listener) __asm__("FUN_08072ce4");

    int m_16;
    CHBProxyAddress m_address;
    CHBChannel m_channel;
    CInterfaceVersion m_version;
    int m_versionState;
    CHBProxySubscriptions m_subscriptions;
    int m_references;
    const CHBProxyInfo *m_info;
    int *m_attributeStates;
    int *m_responseStates;
    int m_connected;
};

typedef CHBProxyBase *(*CHBProxyCreator)(const char *key, const CHBChannel &channel);

CHBString hbProxyKey(const char *interface, const char *name) __asm__("FUN_08071b10");
CHBProxyBase *hbGetProxy(const char *interface, const char *name, CHBProxyCreator create, int fatal, int persistent)
    __asm__("FUN_08071d68");
CHBProxyBase *hbConnectProxy(const char *interface, const char *name, CHBProxyCreator create, CHBProxyListener *listener,
                             int fatal) __asm__("FUN_08072c3c");
void hbReleaseProxy(const char *interface, const char *name, int force, CHBProxyListener *listener)
;

#endif
