/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZN17CHBBrokerResponseC1ERKiij=0x08062018 _ZN20CHBServiceBrokerStubC2Ev=0x08060550 _ZN9CHBObjectC2Ev=0x08075388 _ZN17CHBBrokerListenerC1Ev=0x0806044c _ZN20CHBMOSTServiceBrokerC1ER14CHBMOSTManagerR24CHBMOSTServiceBrokerImpl=0x08085c30 _ZN24CHBMOSTServiceBrokerImplC1ER14CHBMOSTManager=0x0805f940 _ZTV24CHBMOSTServiceBrokerImpl=0x093d2c00 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#pragma interface
#include "CHBTrace.h"

extern const CHBTraceInfo brokerTrace __asm__("d_09a6af2c");
extern const char registerDevice[] __asm__("s_093d2c9c");

struct CHBBrokerName {
    CHBBrokerName &operator=(const CHBBrokerName &other) __asm__("FUN_08063558");
    int m_0[8];
};

struct CHBBrokerVersion {
    CHBBrokerVersion &operator=(const CHBBrokerVersion &other) __asm__("FUN_080896a0");
    int m_0[4];
};

struct CHBBrokerTable {
    CHBBrokerTable &operator=(const CHBBrokerTable &other) __asm__("FUN_08089618");
    int m_0[23];
};

struct CHBBrokerInstances {
    CHBBrokerInstances &operator=(const CHBBrokerInstances &other) __asm__("FUN_08063a78");
    int m_0[6];
};

struct CHBBrokerOwners {
    CHBBrokerOwners &operator=(const CHBBrokerOwners &other) __asm__("FUN_08062fb0");
    int m_0[6];
};

struct CHBBrokerData {
    CHBBrokerName m_name;
    CHBBrokerVersion m_version;
    CHBBrokerTable m_devices;
    CHBBrokerTable m_services;
    CHBBrokerName m_provider;
    CHBBrokerName m_consumer;
    CHBBrokerInstances m_instances;
    CHBBrokerOwners m_owners;
};

struct CHBBrokerUpdate {
    int m_0[14];
    CHBBrokerData m_data;
};

struct CHBBrokerArguments {
    CHBBrokerData m_data;
    CHBBrokerName m_registered;
    CHBBrokerName m_request;
    CHBBrokerName m_unregistered;
};

class CHBBrokerResponse {
public:
    CHBBrokerResponse(const int &address, int kind, unsigned id);
    CHBBrokerArguments &arguments() { return m_arguments; }


private:
    int m_0[14];
    CHBBrokerArguments m_arguments;
};

struct CHBStubClient {
    int m_0[2];
    int m_address;
};

class CHBStubClientList {
public:
    CHBStubClient &at(int i) __asm__("FUN_08060c80");

private:
    int m_0[23];
};

class CHBServiceBrokerStub {
public:
    CHBServiceBrokerStub();
    virtual ~CHBServiceBrokerStub();
    virtual void vf8();
    virtual void vf12();
    virtual void vf16();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf32();
    virtual void vf36();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf52();
    virtual void vf56();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf72();
    virtual void vf76();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf92();
    virtual void vf96();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf112();
    virtual void vf116();
    virtual void vf120();
    void registered(const CHBBrokerName &name, const CHBBrokerName &request) __asm__("FUN_08060d54");
    void unregistered(const CHBBrokerName &name, const CHBBrokerName &request) __asm__("FUN_08060c94");
    void notify(unsigned id) __asm__("FUN_08060f24");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    CHBBrokerUpdate *createUpdate(CHBStubClient &client) __asm__("FUN_08060abc");
    void send(int client, CHBBrokerUpdate *update) __asm__("FUN_0806ed8c");
    void respond(int client, CHBBrokerResponse *response) __asm__("FUN_0806f404");

    int m_4[3];
    CHBStubClientList m_clients;
    CHBBrokerData m_data;
    int m_state[8];
};

class CHBObject {
public:
    CHBObject();
    virtual ~CHBObject();

private:
    int m_4[4];
};

class CHBMOSTManager;
class CHBMOSTServiceBrokerImpl;

class CHBBrokerListener {
public:
    CHBBrokerListener();

private:
    int m_0[2];
};

class CHBMOSTServiceBroker {
public:
    CHBMOSTServiceBroker(CHBMOSTManager &manager, CHBMOSTServiceBrokerImpl &owner);
    void registerDevice(const CHBBrokerName &name, int deferred) __asm__("FUN_08087940");

private:
    int m_0;
};

class CHBMOSTServiceBrokerImpl : public CHBServiceBrokerStub, public CHBObject {
public:
    CHBMOSTServiceBrokerImpl(CHBMOSTManager &manager);
    virtual ~CHBMOSTServiceBrokerImpl();
    virtual void vf124();
    void requestRegisterMostDevice(const CHBBrokerName &name, const int &deferred) __asm__("FUN_0805fb2c");

private:
    int m_504;
    CHBBrokerListener m_listener;
    CHBMOSTManager &m_manager;
    CHBMOSTServiceBroker m_broker;
};

CHBMOSTServiceBrokerImpl::CHBMOSTServiceBrokerImpl(CHBMOSTManager &manager)
    : m_504(0), m_manager(manager), m_broker(manager, *this)
{
}

void CHBMOSTServiceBrokerImpl::requestRegisterMostDevice(const CHBBrokerName &name, const int &deferred)
{
    CHBTrace trace(&brokerTrace);
    trace.info(::registerDevice, deferred);
    m_broker.registerDevice(name, deferred);
}

void CHBServiceBrokerStub::unregistered(const CHBBrokerName &name, const CHBBrokerName &request)
{
    int client = findClient(0x80000001);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CHBBrokerResponse *response = new CHBBrokerResponse(address, 512, 0x80000001);
        response->arguments().m_unregistered = name;
        response->arguments().m_request = request;
        respond(client, response);
    }
}

void CHBServiceBrokerStub::registered(const CHBBrokerName &name, const CHBBrokerName &request)
{
    int client = findClient(0x80000000);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CHBBrokerResponse *response = new CHBBrokerResponse(address, 512, 0x80000000);
        response->arguments().m_registered = name;
        response->arguments().m_request = request;
        respond(client, response);
    }
}

void CHBServiceBrokerStub::notify(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_state[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            CHBBrokerUpdate *update = createUpdate(m_clients.at(client));
            update->m_data.m_name = m_data.m_name;
            send(client, update);
        }
        break;
    case 0xc0000001:
        m_state[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            CHBBrokerUpdate *update = createUpdate(m_clients.at(client));
            update->m_data.m_version = m_data.m_version;
            send(client, update);
        }
        break;
    case 0xc0000002:
        m_state[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            CHBBrokerUpdate *update = createUpdate(m_clients.at(client));
            update->m_data.m_devices = m_data.m_devices;
            send(client, update);
        }
        break;
    case 0xc0000003:
        m_state[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            CHBBrokerUpdate *update = createUpdate(m_clients.at(client));
            update->m_data.m_services = m_data.m_services;
            send(client, update);
        }
        break;
    case 0xc0000004:
        m_state[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            CHBBrokerUpdate *update = createUpdate(m_clients.at(client));
            update->m_data.m_provider = m_data.m_provider;
            send(client, update);
        }
        break;
    case 0xc0000005:
        m_state[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            CHBBrokerUpdate *update = createUpdate(m_clients.at(client));
            update->m_data.m_consumer = m_data.m_consumer;
            send(client, update);
        }
        break;
    case 0xc0000006:
        m_state[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            CHBBrokerUpdate *update = createUpdate(m_clients.at(client));
            update->m_data.m_instances = m_data.m_instances;
            send(client, update);
        }
        break;
    case 0xc0000007:
        m_state[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            CHBBrokerUpdate *update = createUpdate(m_clients.at(client));
            update->m_data.m_owners = m_data.m_owners;
            send(client, update);
        }
        break;
    }
}
