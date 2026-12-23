#ifndef CHBNETWORKMASTERSHADOW_H
#define CHBNETWORKMASTERSHADOW_H

#pragma interface

#include "CHBNetServiceWrapperEvents.h"

template <> CHBList<unsigned short>::CHBList();
template <> CHBList<unsigned short>::~CHBList();
template <> CHBList<unsigned short>::CHBList(int capacity);
template <> unsigned short &CHBList<unsigned short>::operator[](int index) __asm__("FUN_0806b67c");
template <> void CHBList<unsigned short>::append(const unsigned short &value) __asm__("FUN_08064768");
template <> void CHBList<unsigned short>::resize(int count, const unsigned short &fill) __asm__("FUN_0806b6c8");
template <> void CHBList<unsigned short>::remove(int first, int last) __asm__("FUN_0806451c");
int indexOf(const CHBList<unsigned short> &list, const unsigned short &value) __asm__("FUN_080642d0");

struct CHBContextIdOrder {
    int compare(const unsigned short &a, const unsigned short &b) const
    {
        return b > a ? -1 : a > b;
    }
};

int lowerBound(const unsigned short *first, int count, const unsigned short &value, const CHBContextIdOrder &order)
    __asm__("FUN_08dd8efc");

class CHBContextIdList {
public:
    CHBContextIdList(int allowDuplicates);
    CHBContextIdList(int allowDuplicates, int capacity);
    ~CHBContextIdList();

    int count() const { return m_count; }
    const unsigned short &at(int index) const __asm__("FUN_080860a8");
    unsigned short &idAt(int index) __asm__("FUN_08ddd788");
    bool insert(const unsigned short &contextId) __asm__("FUN_08dd91f4");

private:
    int m_count;
    int m_capacity;
    unsigned short *m_data;
    unsigned short m_default;
    int m_allowDuplicates;
    CHBContextIdOrder m_order;
};

class CHBNetworkMasterShadow : public CHBTimerListener, public CHBMostEventListener {
public:
    CHBNetworkMasterShadow(CHBMOSTInformation *information, CHBNetServiceWrapper *netService,
                           CHBMOSTDiagnostics *diagnostics);
    virtual ~CHBNetworkMasterShadow();
    virtual void processEvent(CHBTimerEvent &event) __asm__("FUN_08dd8e4c");
    virtual void processEvent(const CHBMostChipEvent &event) __asm__("FUN_08dd8b54");

    void processEvent(const CHBServiceStatusEvent &event) __asm__("FUN_08dd8a1c");
    void onNWMConfigurationMsg(const CHBMostChipMessage &message) __asm__("FUN_08dd9418");
    void onNWMCentralRegistryMsg(const CHBMostChipMessage &message) __asm__("FUN_08dd9538");

private:
    enum State { STATE_OFF, STATE_ON };

    void changeToStateOff() __asm__("FUN_08dd8a9c");
    void changeToStateOn() __asm__("FUN_08dd8ff8");
    void requestCentralRegistry() __asm__("FUN_08dd8d6c");
    void readFBlockKeys(const CHBMessageStream &data, CHBList<unsigned short> &keys) __asm__("FUN_08dd8f8c");
    void onConfigOk() __asm__("FUN_08dd9180");
    void onConfigNewMsg(const CHBMessageStream &data) __asm__("FUN_08dd90ac");
    void onConfigInvalidMsg(const CHBMessageStream &data) __asm__("FUN_08dd9260");

    CHBMOSTInformation *m_information;
    unsigned short m_deviceId;
    unsigned char m_instanceId;
    int m_state;
    CHBNetServiceWrapper *m_netService;
    CHBMOSTServiceBrokerProxy *m_broker;
    int m_52;
    int m_configuration;
    CHBTimer m_timer;
    unsigned char m_retries;
    CHBMOSTDiagnostics *m_diagnostics;
    CHBList<unsigned short> m_pendingKeys;
};

#endif
