#ifndef CHBMOSTMESSAGEROUTER_H
#define CHBMOSTMESSAGEROUTER_H

#pragma interface

#include "CHBMOSTServiceBrokerProxy.h"
#include "CHBEventHandler.h"

class CHBMOSTAddressChanges {
public:
    void append(const CHBMOSTServiceAddress &address) __asm__("FUN_0808ca04");
    void clear() __asm__("FUN_0808690c");

private:
    int m_count;
    int m_capacity;
    CHBMOSTServiceAddress *m_data;
    CHBMOSTServiceAddress m_default;
};

class CHBMOSTServiceClients {
public:
    void onMessage(const CHBMOSTMessage &message) __asm__("FUN_08066110");
    void update(CHBMOSTAddressChanges &added, CHBMOSTAddressChanges &removed) __asm__("FUN_08067348");
};

class CHBMOSTServiceProviders {
public:
    void onMessage(const CHBMOSTMessage &message) __asm__("FUN_08068cb4");
    void update(CHBMOSTAddressChanges &added, CHBMOSTAddressChanges &removed) __asm__("FUN_080686b0");
    int changeInstance(unsigned short fblockKey, unsigned char instance) __asm__("FUN_08069248");
};

struct CHBMOSTBrokerMessage {
    char m_0[24];
    int m_type;
    unsigned m_id;
};

class CHBMOSTMessageRouter {
public:
    void onMessage(const CHBMOSTMessage &message) __asm__("FUN_0808c8a0");
    void updateRegistry() __asm__("FUN_0808ca20");
    void onBrokerMessage(const CHBMOSTBrokerMessage &message) __asm__("FUN_0808cb64");

private:
    char m_0[16];
    int m_brokerState;
    CHBMOSTServiceBrokerProxy *m_broker;
    CHBMOSTServiceClients *m_clients;
    CHBMOSTServiceProviders *m_providers;
    CHBMOSTServiceAddressList m_registry;
    CHBMOSTAddressChanges m_added;
    CHBMOSTAddressChanges m_removed;
    CHBMOSTServiceAddressList *m_newRegistry;
};

#endif
