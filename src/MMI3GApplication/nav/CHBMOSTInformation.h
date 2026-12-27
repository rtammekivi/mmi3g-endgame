#ifndef CHBMOSTINFORMATION_H
#define CHBMOSTINFORMATION_H

#pragma interface

#include "CHBMOSTServiceAddress.h"
#include "CHBMOSTSubsystem.h"

class CHBMOSTAddressMap;
template <class T> struct CHBList;
class CHBServiceStatusListener;
struct CHBServiceStatusEvent;
class CHBNetBlockInformationHandler;
class CHBNetServiceWrapper;
class CHBNetworkMasterShadow;
class CGDeviceScanner;
class CHBMOSTInformation;
class CHBMOSTDiagnostics;
class CHBMOSTDispatchDataBase;
class CGPacketizerHandler;
class CHBMostMessageEvent;
struct CHBMostReceivedEvent;

struct CHBLogDeviceEntry {
    unsigned short contextId() const { return m_contextId; }
    unsigned short fblockKey() const { return m_fblockKey; }

    unsigned short m_contextId;
    unsigned short m_fblockKey;
};

class CHBLogDeviceRegistry {
public:
    int count() const { return m_count; }
    CHBLogDeviceEntry &at(int index) __asm__("FUN_08183fc4");
    const CHBLogDeviceEntry &at(int index) const __asm__("FUN_08183fc4");

private:
    int m_count;
    int m_4[11];
};

struct CHBInstanceChange {
    CHBMOSTServiceAddress address;
    unsigned char instanceId;
};

struct CHBRegistryChange {
    int isValid;
    int m_4[6];
    CHBMOSTServiceAddressList added;
    CHBMOSTServiceAddressList removed;
};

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
    void changeInstance(const CHBMOSTServiceAddress &address, unsigned char instanceId) __asm__("FUN_0808a218");
    void notify(unsigned attribute, CHBServiceStatusListener *listener) __asm__("FUN_0808a094");
    void removeListener() __asm__("FUN_0808a034");
    void registerThread(const char *name, const unsigned short &threadId) __asm__("FUN_0808a404");
    CHBMOSTServiceAddressList &registry() { return m_registry; }
    CHBMOSTServiceAddressList &pending() { return m_pending; }
    const CHBMOSTServiceAddressList &services() const { return m_pending; }
    int registryState() const { return m_registryState; }
    CHBMOSTServiceAddressList &announced() { return m_announced; }
    CHBLogDeviceRegistry &logDevices() { return m_logDevices; }
    int announcedState() const { return m_announcedState; }
    const CHBInstanceChange &instanceChange() const { return m_instanceChange; }
    const CHBRegistryChange &registryChange() const { return m_registryChange; }
    const CHBMOSTServiceAddressList &services(int &state) const
    {
        state = m_pendingState;
        return m_pending;
    }
    const CHBLogDeviceRegistry &logDevices(int &state) const
    {
        state = m_logDevicesState;
        return m_logDevices;
    }

private:
    int m_0[25];
    CHBMOSTServiceAddressList m_registry;
    CHBInstanceChange m_instanceChange;
    int m_148[23];
    CHBRegistryChange m_registryChange;
    CHBMOSTServiceAddressList m_pending;
    CHBMOSTServiceAddressList m_announced;
    CHBLogDeviceRegistry m_logDevices;
    int m_registryState;
    int m_448[3];
    int m_pendingState;
    int m_announcedState;
    int m_logDevicesState;
};

class CHBMOSTDiagnostics {
public:
    CHBMOSTDiagnostics();
    ~CHBMOSTDiagnostics();
    void setNetService(CHBNetServiceWrapper *netService) { m_netService = netService; }
    void reportDeviceNoAnswer(unsigned short deviceId, unsigned char fblockId, unsigned char instanceId,
                              unsigned short functionId, unsigned char opType) __asm__("FUN_08dd6f58");
    void onNetOn() __asm__("FUN_08dd6bb4");
    void onNetOff() __asm__("FUN_08dd6c80");
    void onConfigurationState(unsigned char state) __asm__("FUN_08dd6e14");
    void reportShortUnlockEvent() __asm__("FUN_08dd6958");
    void reportMPRChangedDelayedEvent(int oldPosition, int newPosition) __asm__("FUN_08dd6ac4");
    void reportMPRChangedEvent() __asm__("FUN_08dd6b4c");
    void reportNetBlockShutdown() __asm__("FUN_08dd6db8");
    void reportNoAcknowledge(const unsigned char *message) __asm__("FUN_08dd6e98");
    void reportLightState(unsigned char state) __asm__("FUN_08dd6ff8");
    void reportNetOnTimeStatus(int info) __asm__("FUN_08dd704c");
    int isExclusiveModeOff() const { return m_isExclusiveModeOff; }

private:
    int m_0[89];
    CHBNetServiceWrapper *m_netService;
    int m_isExclusiveModeOff;
    int m_364[5];
};

class CHBMostMessageListener {
public:
    CHBMostMessageListener();
    virtual ~CHBMostMessageListener();
    virtual void processExternalMessage(const CHBMostReceivedEvent &event);

private:
    int m_4[3];
};

class CHBNetBlockEventClient {
public:
    CHBNetBlockEventClient();
    virtual ~CHBNetBlockEventClient();
    virtual void onNetBlockEvent();

private:
    int m_4[3];
};

class CHBNetBlockMessageClient {
public:
    CHBNetBlockMessageClient();
    virtual ~CHBNetBlockMessageClient();
    virtual void onNetBlockMessage();

private:
    int m_4[3];
};

class CHBMOSTMsgDispatcher;

class CHBNetBlockEventProxy {
public:
    static CHBNetBlockEventProxy *create(int instance, CHBNetBlockEventClient *client, int options)
        __asm__("FUN_08ddb0e8");
    void setDispatcher(CHBMOSTMsgDispatcher *dispatcher) { m_dispatcher = dispatcher; }

private:
    int m_0[23];
    CHBMOSTMsgDispatcher *m_dispatcher;
};

class CHBNetBlockMessageProxy {
public:
    static CHBNetBlockMessageProxy *create(int instance, CHBNetBlockMessageClient *client, int options)
        __asm__("FUN_08ddae14");
    void setDispatcher(CHBMOSTMsgDispatcher *dispatcher) { m_dispatcher = dispatcher; }

private:
    int m_0[46];
    CHBMOSTMsgDispatcher *m_dispatcher;
};

class CHBMOSTMsgDispatcher : public CHBMostMessageListener,
                             public CHBNetBlockEventClient,
                             public CHBNetBlockMessageClient {
public:
    CHBMOSTMsgDispatcher(CHBNetServiceWrapper *netService, CHBNetBlockInformationHandler *netBlock,
                         CHBMOSTDiagnostics *diagnostics);
    virtual ~CHBMOSTMsgDispatcher();
    virtual void processExternalMessage(const CHBMostReceivedEvent &event) __asm__("FUN_08ddb584");
    virtual void processEvent(const CHBServiceStatusEvent &event) __asm__("FUN_08ddac84");
    virtual void onNetBlockEvent();
    virtual void onNetBlockMessage();
    void setDeviceScanner(CGDeviceScanner *scanner) { m_scanner = scanner; }
    void setNetworkMaster(CHBNetworkMasterShadow *networkMaster) { m_networkMaster = networkMaster; }
    void removeAll() __asm__("FUN_08ddaca0");
    void removeServices(const CHBMOSTServiceAddressList &services) __asm__("FUN_08ddacb8");
    void processMessage(CHBMostMessageEvent &event) __asm__("FUN_08ddad20");
    void processLogDevMessage(CHBMostMessageEvent &event) __asm__("FUN_08ddb2f8");

private:
    int isFiltered(int fblockKey) __asm__("FUN_08ddacd0");
    CHBMOSTDispatchDataBase &database() { return *reinterpret_cast<CHBMOSTDispatchDataBase *>(m_database); }
    CGPacketizerHandler &packetizer() { return *reinterpret_cast<CGPacketizerHandler *>(m_packetizer); }

    int m_servicesState;
    CHBMOSTServiceBrokerProxy *m_broker;
    CGDeviceScanner *m_scanner;
    CHBNetworkMasterShadow *m_networkMaster;
    CHBNetServiceWrapper *m_netService;
    CHBMOSTDiagnostics *m_diagnostics;
    const CHBMOSTServiceAddressList *m_registry;
    CHBNetBlockEventProxy *m_eventProxy;
    CHBNetBlockMessageProxy *m_messageProxy;
    int m_database[14];
    int m_packetizer[20];
    CHBNetBlockInformationHandler *m_netBlock;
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
    virtual void resetAllocation(CHBMOSTInformation *information);
    virtual int scanTimeout();
    virtual void vf24();
    virtual void vf28();
    virtual int scanDelay();
    int mode() const { return m_mode; }

private:
    int m_4[2];
    int m_mode;
};

class CHBMOSTNetworkState {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void updateNetworkState(const int &state);

private:
    int m_4[28];
};

class CHBMOSTNetServiceStub {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void responseShutdown(const int &result);
    virtual void responseInternalError(const int &result);
    virtual void responseInitialized(const int &result);

private:
    int m_4[30];
};

class CHBMOSTSyncStub {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void updateAvailableChannels(unsigned char channels);
    virtual void updateBoundary(unsigned char channels);
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void responseInitResource(const CHBString &handle, const CHBString &connection, const int &result,
                                      const CHBMessageStream &channels,
                                      const CHBMessageStream &details = CHBMessageStream());
    virtual void responseDeinitResource(const CHBString &handle, const int &result,
                                        const CHBMessageStream &details = CHBMessageStream());
    virtual void updateAllocationTable(const unsigned char &start, const CHBMessageStream &table);
    void selectToken(int token) __asm__("FUN_0806f7f0");
    int createToken() __asm__("FUN_0806fb00");

private:
    int m_4[56];
};

struct CHBNetBlockDeviceInfoRequest {
    CHBNetBlockDeviceInfoRequest();
    ~CHBNetBlockDeviceInfoRequest();

    unsigned short deviceId;
    unsigned char instanceId;
    unsigned char infoId;
};

class CHBMOSTNetBlockStub {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void updateDeviceInfoRequest(const CHBNetBlockDeviceInfoRequest &request);

private:
    int m_4[42];
};

class CHBMOSTInformation {
public:
    CHBMOSTNetworkState &networkState() { return m_networkState; }
    CHBMOSTNetServiceStub &netService() { return m_netService; }
    CHBMOSTSyncStub &sync() { return m_sync; }
    CHBMOSTNetBlockStub &netBlock() { return m_netBlock; }
    void selectSyncToken(int token) { m_sync.selectToken(token); }
    void responseInitResource(const CHBString &handle, const CHBString &connection, const int &result,
                              const CHBMessageStream &channels, const CHBMessageStream &details)
    {
        (&m_sync)->responseInitResource(handle, connection, result, channels, details);
    }
    void setFallbackMode(int isFallback) __asm__("FUN_08dd4ca8");
    CHBMOSTTransceiver *transceiver() const { return m_transceiver; }
    CHBMOSTMsgDispatcher *dispatcher() { return &m_dispatcher; }
    const CHBMOSTAddressMap &addresses() const { return *reinterpret_cast<const CHBMOSTAddressMap *>(m_addresses); }
    int isMonitored() const { return m_isMonitored; }

private:
    CHBMOSTNetworkState m_networkState;
    CHBMOSTNetServiceStub m_netService;
    CHBMOSTSyncStub m_sync;
    CHBMOSTNetBlockStub m_netBlock;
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

#endif
