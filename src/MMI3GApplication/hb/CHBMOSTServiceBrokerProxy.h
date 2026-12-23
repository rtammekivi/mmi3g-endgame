#ifndef CHBMOSTSERVICEBROKERPROXY_H
#define CHBMOSTSERVICEBROKERPROXY_H

#pragma interface

#include "CHBMOSTServiceRegistry.h"
#include "CHBProxy.h"

class CHBMOSTServiceTable : public CHBMOSTServiceAddressList {
public:
    CHBMOSTServiceTable &operator=(const CHBMOSTServiceTable &other) __asm__("FUN_08063558");
};

struct CHBMOSTInstanceNotice {
    CHBMOSTInstanceNotice &operator=(const CHBMOSTInstanceNotice &other) __asm__("FUN_080896a0");

    CHBMOSTInstanceChange m_change;
};

struct CHBMOSTServiceChangeNotice {
    CHBMOSTServiceChangeNotice &operator=(const CHBMOSTServiceChangeNotice &other) __asm__("FUN_08089618");

    char m_0[92];
};

struct CHBMOSTReadyNodes {
    CHBMOSTReadyNodes &operator=(const CHBMOSTReadyNodes &other) __asm__("FUN_08063a78");

    char m_0[24];
};

struct CHBMOSTNodeStates {
    CHBMOSTNodeStates &operator=(const CHBMOSTNodeStates &other) __asm__("FUN_08062fb0");

    char m_0[24];
};

class CHBMOSTContextList {
public:
    CHBMOSTContextList &operator=(const CHBMOSTContextList &other) __asm__("FUN_0808ab5c");

private:
    int m_count;
    int m_capacity;
    unsigned short *m_data;
    unsigned short m_default;
};

struct CHBMOSTServiceAttributes {
    CHBMOSTServiceTable m_registry;
    CHBMOSTInstanceNotice m_instanceNotice;
    CHBMOSTServiceChangeNotice m_changes;
    CHBMOSTServiceChangeNotice m_verification;
    CHBMOSTServiceTable m_pending;
    CHBMOSTServiceTable m_suspended;
    CHBMOSTReadyNodes m_readyNodes;
    CHBMOSTNodeStates m_nodeStates;
};

struct CHBMOSTServiceReplies {
    CHBMOSTServiceTable m_available;
    CHBMOSTServiceTable m_rejected;
    CHBMOSTServiceTable m_registered;
};

struct CHBMOSTServiceNotificationBody {
    CHBMOSTServiceAttributes m_attributes;
    CHBMOSTServiceReplies m_replies;
};

class CHBMOSTServiceNotification : public CHBProxyMessage {
public:
    CHBMOSTServiceNotificationBody m_body;
};

struct CHBMOSTServiceRequestBody {
    void setInstance(const unsigned char &instance) { m_instance = instance; }
    void setScope(const unsigned char &scope) { m_scope = scope; }

    char m_0[32];
    int m_state;
    CHBMOSTServiceTable m_services;
    char m_68[4];
    CHBMOSTServiceAddress m_address;
    unsigned char m_instance;
    unsigned short m_contextId;
    unsigned char m_scope;
    int m_92[2];
    CHBMOSTContextList m_fblockKeys;
    unsigned short m_deviceId;
};

class CHBMOSTServiceRequest : public CHBProxyMessage {
public:
    CHBMOSTServiceRequestBody m_body;
};

class CHBMOSTServiceBrokerProxy : public CHBProxy {
public:
    enum { RegisterServices = 1, InstanceChanged = 3, RemoveContext = 4, ReplaceServices = 6 };

    void registerServices(const CHBMOSTServiceTable &services, int state) __asm__("FUN_0808a17c");
    void instanceChanged(const CHBMOSTServiceAddress &address, unsigned char instance) __asm__("FUN_0808a218");
    void removeContext(const unsigned short &contextId, unsigned char scope) __asm__("FUN_0808a270");
    void replaceServices(const CHBMOSTContextList &fblockKeys, const unsigned short &contextId,
                         const unsigned short &deviceId, int state) __asm__("FUN_0808ab9c");
    void handleMessage(const CHBMOSTServiceNotification &message) __asm__("FUN_0808a7b8");

    CHBMOSTServiceAttributes m_attributes;
    int m_registryState;
    int m_instanceState;
    int m_changesState;
    int m_verificationState;
    int m_pendingState;
    int m_suspendedState;
    int m_powerState;
    int m_nodeStatesState;
    int m_availableState;
    int m_registeredState;
    int m_rejectedState;
    CHBMOSTServiceReplies m_replies;

private:
    CHBMOSTServiceRequest *newRequest(int kind) __asm__("FUN_0808a0d4");
    void send(CHBProxyMessage *message) __asm__("FUN_08093164");
};

extern CHBProxyRequestMap mostServiceBrokerReplies __asm__("d_09a6b704");

#endif
