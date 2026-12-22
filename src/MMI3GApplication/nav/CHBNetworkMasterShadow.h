#ifndef CHBNETWORKMASTERSHADOW_H
#define CHBNETWORKMASTERSHADOW_H

#pragma interface

#include "CHBMOSTServiceAddress.h"
#include "CHBMOSTSubsystem.h"

class CHBMOSTAddressMap;
template <class T> struct CHBList;

class CHBMOSTServiceBrokerProxy {
public:
    int requestAddressMap(const CHBMOSTAddressMap &addresses) __asm__("FUN_0808a1d0");
    void changeCommunicationState(const unsigned short &contextId, const int &state) __asm__("FUN_0808a2b8");
    void deregisterAll(const unsigned short &contextId) __asm__("FUN_0808a344");
    void replaceServices(const CHBList<unsigned short> &fblockKeys, const unsigned short &contextId,
                         const unsigned short &deviceId, int state) __asm__("FUN_0808ab9c");
    void deregisterServices(const CHBMOSTServiceAddressList &services, int state) __asm__("FUN_0808a128");
    void registerServices(const CHBMOSTServiceAddressList &services, int state) __asm__("FUN_0808a17c");
    void removeContext(const unsigned short &contextId, unsigned char scope) __asm__("FUN_0808a270");
    void changePowerState(const unsigned short &contextId, const int &state) __asm__("FUN_0808a2fc");
    CHBMOSTServiceAddressList &registry() { return m_registry; }
    CHBMOSTServiceAddressList &pending() { return m_pending; }
    const CHBMOSTServiceAddressList &services() const { return m_pending; }
    int registryState() const { return m_registryState; }

private:
    int m_0[25];
    CHBMOSTServiceAddressList m_registry;
    int m_132[50];
    CHBMOSTServiceAddressList m_pending;
    int m_364[20];
    int m_registryState;
};

class CHBNetServiceWrapper {
public:
    void sendMessage(unsigned short deviceId, unsigned char fblockId, unsigned char instanceId,
                    unsigned short functionId, unsigned char opType, unsigned short size, const unsigned char *data)
        __asm__("FUN_08dde974");
    void reportInternalError(int error) __asm__("FUN_08dde68c");
    void setRegistryValid(int isValid) __asm__("FUN_08dde6cc");
    void setConfigurationState(unsigned char state) __asm__("FUN_08dded74");
};

class CHBMOSTDiagnostics {
public:
    void reportDeviceNoAnswer(unsigned short deviceId, unsigned char fblockId, unsigned char instanceId,
                              unsigned short functionId, unsigned char opType) __asm__("FUN_08dd6f58");
};

class CHBMOSTMsgDispatcher {
public:
    void removeAll() __asm__("FUN_08ddaca0");
    void removeServices(const CHBMOSTServiceAddressList &services) __asm__("FUN_08ddacb8");
};

class CHBMOSTTransceiver {
public:
    virtual void vf00();
    virtual void vf04();
    virtual int isMonitoringEnabled();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual int configuration();
    virtual void resetAllocation();
    virtual int scanTimeout();
    virtual void vf24();
    virtual void vf28();
    virtual int scanDelay();
    int mode() const { return m_mode; }

private:
    int m_4[2];
    int m_mode;
};

class CHBMOSTInformation {
public:
    CHBMOSTTransceiver *transceiver() const { return m_transceiver; }
    CHBMOSTMsgDispatcher *dispatcher() { return &m_dispatcher; }
    const CHBMOSTAddressMap &addresses() const { return *reinterpret_cast<const CHBMOSTAddressMap *>(m_addresses); }
    int isMonitored() const { return m_isMonitored; }

private:
    int m_0[160];
    int m_addresses[28];
    CHBMOSTTransceiver *m_transceiver;
    int m_isMonitored;
    int m_760[205];
    CHBMOSTMsgDispatcher m_dispatcher;
};

class CHBMostEventListener {
public:
    CHBMostEventListener();
    virtual ~CHBMostEventListener();
    virtual void processEvent(const CHBMostChipEvent &event);

private:
    int m_4[3];
};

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
