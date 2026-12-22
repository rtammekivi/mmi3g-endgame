/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/bt -Isrc/MMI3GApplication/most -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CBTDeviceAddress.h"

extern const CHBTraceInfo bluetoothListenerTrace __asm__("d_09cdccf8");
extern const char unknown[] __asm__("s_095205f0");
extern const char nameRequestEnableBluetooth[] __asm__("s_09520668");
extern const char nameRequestDisableBluetooth[] __asm__("s_09520688");
extern const char nameRequestGetConnectionHistory[] __asm__("s_095206a8");
extern const char nameRequestStoreDatabase[] __asm__("s_095206cc");
extern const char nameRequestDeleteDatabase[] __asm__("s_095206e8");
extern const char nameRequestGetServiceList[] __asm__("s_09520708");
extern const char nameRequestRemoveConnectionHistoryEntry[] __asm__("s_09520728");
extern const char nameRequestSetEnabledServices[] __asm__("s_09520754");
extern const char nameRequestGetSupportedServices[] __asm__("s_09520778");
extern const char nameRequestSendHCICommand[] __asm__("s_0952079c");
extern const char nameResponseEnableBluetooth[] __asm__("s_095207bc");
extern const char nameResponseDisableBluetooth[] __asm__("s_095207dc");
extern const char nameResponseGetConnectionHistory[] __asm__("s_095207fc");
extern const char nameResponseStoreDatabase[] __asm__("s_09520820");
extern const char nameResponseDeleteDatabase[] __asm__("s_09520840");
extern const char nameResponseGetServiceList[] __asm__("s_09520860");
extern const char nameResponseRemoveConnectionHistoryEntry[] __asm__("s_09520880");
extern const char nameResponseSetEnabledServices[] __asm__("s_095208ac");
extern const char nameResponseGetSupportedServices[] __asm__("s_095208d0");
extern const char nameResponseSendHCICommand[] __asm__("s_095208f4");
extern const char nameInformationHciFatalError[] __asm__("s_09520914");
extern const char nameInformationDeviceDisconnected[] __asm__("s_09520934");
extern const char nameInformationPairingError[] __asm__("s_0952095c");
extern const char nameInformationPairingComplete[] __asm__("s_0952097c");
extern const char nameImplVersion[] __asm__("s_095209a0");
extern const char nameNOP[] __asm__("s_095209b4");
extern const char decimalFormat[] __asm__("s_095209c0");
extern const char resultOk[] __asm__("s_095209c4");
extern const char resultInvalid[] __asm__("s_095209d0");
extern const char resultDataOk[] __asm__("s_095209e0");
extern const char resultDataInvalid[] __asm__("s_095209f0");
extern const char resultRequestError[] __asm__("s_09520a04");
extern const char resultRequestBusy[] __asm__("s_09520a1c");
extern const char msgEnableBluetooth[] __asm__("s_09520a30");
extern const char msgDisableBluetooth[] __asm__("s_09520a68");
extern const char msgGetConnectionHistory[] __asm__("s_09520aa4");
extern const char msgConnection[] __asm__("s_09520b04");
extern const char msgStoreDatabase[] __asm__("s_09520b2c");
extern const char msgDeleteDatabase[] __asm__("s_09520b64");
extern const char msgGetServiceList[] __asm__("s_09520b9c");
extern const char msgProfileList[] __asm__("s_09520c1c");
extern const char msgProfile[] __asm__("s_09520c30");
extern const char msgServiceList[] __asm__("s_09520c5c");
extern const char msgService[] __asm__("s_09520c70");
extern const char msgRemoveConnectionHistoryEntry[] __asm__("s_09520c8c");
extern const char msgSetEnabledServices[] __asm__("s_09520cc8");
extern const char msgGetSupportedServices[] __asm__("s_09520cf8");
extern const char msgSupportedService[] __asm__("s_09520d2c");
extern const char msgSendHCICommand[] __asm__("s_09520d50");
extern const char msgHciFatalError[] __asm__("s_09520d94");
extern const char bssDisconnectReasonLocalTermination[] __asm__("s_09520db8");
extern const char bssDisconnectReasonRemoteTermination[] __asm__("s_09520de0");
extern const char bssDisconnectReasonLinkLoss[] __asm__("s_09520e0c");
extern const char bssDisconnectReasonRoleChangeNotAllowed[] __asm__("s_09520e2c");
extern const char bssDisconnectReasonOther[] __asm__("s_09520e5c");
extern const char msgDeviceDisconnected[] __asm__("s_09520e78");
extern const char peReasonTimeout[] __asm__("s_09520ed4");
extern const char peReasonUser[] __asm__("s_09520ee8");
extern const char peReasonUnknown[] __asm__("s_09520ef8");
extern const char msgPairingError[] __asm__("s_09520f0c");
extern const char msgPairingComplete[] __asm__("s_09520f4c");
extern const char msgProcessEvent[] __asm__("s_09520f80");

const char *bssResultName(int result) __asm__("FUN_08483e98") __attribute__((pure));
const char *bssStateName(int state) __asm__("FUN_08483e58") __attribute__((pure));

struct CBTConnection {
    CBTDeviceAddress m_address;
    unsigned short m_service;
};

class CBTConnectionList {
public:
    int count() const { return m_count; }
    const CBTConnection &operator[](int i) const __asm__("FUN_08483fd8");

private:
    int m_count;
    int m_capacity;
    CBTConnection *m_data;
    CBTConnection m_default;
};

struct CBTProfileId {
    unsigned short m_uuid;
    unsigned char m_major;
    unsigned char m_minor;
};

class CBTProfileList {
public:
    int count() const { return m_count; }
    const CBTProfileId &operator[](int i) const __asm__("FUN_08484010");

private:
    int m_count;
    int m_capacity;
    CBTProfileId *m_data;
    CBTProfileId m_default;
};

class CBTServiceIdList {
public:
    int count() const { return m_count; }
    const unsigned short &operator[](int i) const __asm__("FUN_080860a8");

private:
    int m_count;
    int m_capacity;
    unsigned short *m_data;
    unsigned short m_default;
};

struct CBTSupportedService {
    unsigned short m_service;
    int m_enabled;
};

class CBTSupportedServiceList {
public:
    int count() const { return m_count; }
    const CBTSupportedService &operator[](int i) const __asm__("FUN_084806a8");

private:
    int m_count;
    int m_capacity;
    CBTSupportedService *m_data;
    CBTSupportedService m_default;
};

class CSGBluetoothDeviceProxy {
public:
    int connectionListState() const { return m_connectionListState; }
    int databaseState() const { return m_databaseState; }
    int profileListState() const { return m_profileListState; }
    int serviceListState() const { return m_serviceListState; }
    int disconnectAddressState() const { return m_disconnectAddressState; }
    int enabledState() const { return m_enabledState; }
    int disconnectReasonState() const { return m_disconnectReasonState; }
    const int &serviceResult() const { return m_serviceResult; }
    const int &databaseResult() const { return m_databaseResult; }
    const CBTConnectionList &connectionList() const { return m_connectionList; }
    const CBTProfileList &profileList() const { return m_profileList; }
    const CBTServiceIdList &serviceList() const { return m_serviceList; }
    const CBTDeviceAddress &address() const { return m_address; }
    const int &disconnectReason() const { return m_disconnectReason; }
    const CBTSupportedServiceList &supportedServices() const { return m_supportedServices; }
    const CHBString &hciResult() const { return m_hciResult; }
    const int &pairingError() const { return m_pairingError; }

private:
    char m_0[100];
    int m_connectionListState;
    int m_databaseState;
    int m_profileListState;
    int m_serviceListState;
    int m_disconnectAddressState;
    char m_120[8];
    int m_enabledState;
    char m_132[4];
    int m_disconnectReasonState;
    int m_serviceResult;
    int m_databaseResult;
    CBTConnectionList m_connectionList;
    CBTProfileList m_profileList;
    CBTServiceIdList m_serviceList;
    CBTDeviceAddress m_address;
    int m_disconnectReason;
    CBTSupportedServiceList m_supportedServices;
    CHBString m_hciResult;
    int m_pairingError;
};

class CHBEvent {
public:
    enum { Ok = 512, Invalid, DataOk, DataInvalid, RequestError, RequestBusy };
    int type() const { return m_type; }
    unsigned id() const { return m_id; }
    const CSGBluetoothDeviceProxy *proxy() const { return m_proxy; }

private:
    char m_0[20];
    const CSGBluetoothDeviceProxy *m_proxy;
    int m_type;
    unsigned m_id;
};

enum { DATA_NOT_AVAILABLE, DATA_INVALID, DATA_OK };

enum {
    requestEnableBluetooth = 4,
    requestDisableBluetooth = 5,
    requestGetConnectionHistory = 0,
    requestStoreDatabase = 1,
    requestDeleteDatabase = 2,
    requestGetServiceList = 3,
    requestRemoveConnectionHistoryEntry = 6,
    requestSetEnabledServices = 7,
    requestGetSupportedServices = 8,
    requestSendHCICommand = 9,
    responseEnableBluetooth = 0x80000006,
    responseDisableBluetooth = 0x80000007,
    responseGetConnectionHistory = 0x80000000,
    responseStoreDatabase = 0x80000001,
    responseDeleteDatabase = 0x80000002,
    responseGetServiceList = 0x80000003,
    responseRemoveConnectionHistoryEntry = 0x80000008,
    responseSetEnabledServices = 0x80000009,
    responseGetSupportedServices = 0x8000000a,
    responseSendHCICommand = 0x8000000b,
    informationHciFatalError = 0x80000004,
    informationDeviceDisconnected = 0x80000005,
    informationPairingError = 0x8000000c,
    informationPairingComplete = 0x8000000d,
    implVersion = 0xfffffffe,
    noOperation = 0xffffffff
};

inline const char *disconnectReasonName(int reason)
{
    const char *name = unknown;
    switch (reason) {
    case 0:
        name = bssDisconnectReasonLocalTermination;
        break;
    case 1:
        name = bssDisconnectReasonRemoteTermination;
        break;
    case 2:
        name = bssDisconnectReasonLinkLoss;
        break;
    case 3:
        name = bssDisconnectReasonRoleChangeNotAllowed;
        break;
    case 4:
        name = bssDisconnectReasonOther;
        break;
    }
    return name;
}

inline const char *pairingErrorName(int reason)
{
    switch (reason) {
    case 1:
        return peReasonTimeout;
    case 0:
        return peReasonUser;
    case 2:
        return peReasonUnknown;
    default:
        return unknown;
    }
}

inline int hasData(int result)
{
    return result == CHBEvent::Ok || result == CHBEvent::DataOk;
}

class CGBluetoothDeviceCbListener {
public:
    void processEvent(const CHBEvent &event) __asm__("FUN_08484044");
};

void CGBluetoothDeviceCbListener::processEvent(const CHBEvent &event)
{
    CHBTrace trace(&bluetoothListenerTrace);
    unsigned id = event.id();
    int result = event.type();
    const CSGBluetoothDeviceProxy *proxy = event.proxy();
    CHBString resultName;
    CHBString idName;
    switch (id) {
    case requestEnableBluetooth:
        idName = nameRequestEnableBluetooth;
        break;
    case requestDisableBluetooth:
        idName = nameRequestDisableBluetooth;
        break;
    case requestGetConnectionHistory:
        idName = nameRequestGetConnectionHistory;
        break;
    case requestStoreDatabase:
        idName = nameRequestStoreDatabase;
        break;
    case requestDeleteDatabase:
        idName = nameRequestDeleteDatabase;
        break;
    case requestGetServiceList:
        idName = nameRequestGetServiceList;
        break;
    case requestRemoveConnectionHistoryEntry:
        idName = nameRequestRemoveConnectionHistoryEntry;
        break;
    case requestSetEnabledServices:
        idName = nameRequestSetEnabledServices;
        break;
    case requestGetSupportedServices:
        idName = nameRequestGetSupportedServices;
        break;
    case requestSendHCICommand:
        idName = nameRequestSendHCICommand;
        break;
    case responseEnableBluetooth:
        idName = nameResponseEnableBluetooth;
        break;
    case responseDisableBluetooth:
        idName = nameResponseDisableBluetooth;
        break;
    case responseGetConnectionHistory:
        idName = nameResponseGetConnectionHistory;
        break;
    case responseStoreDatabase:
        idName = nameResponseStoreDatabase;
        break;
    case responseDeleteDatabase:
        idName = nameResponseDeleteDatabase;
        break;
    case responseGetServiceList:
        idName = nameResponseGetServiceList;
        break;
    case responseRemoveConnectionHistoryEntry:
        idName = nameResponseRemoveConnectionHistoryEntry;
        break;
    case responseSetEnabledServices:
        idName = nameResponseSetEnabledServices;
        break;
    case responseGetSupportedServices:
        idName = nameResponseGetSupportedServices;
        break;
    case responseSendHCICommand:
        idName = nameResponseSendHCICommand;
        break;
    case informationHciFatalError:
        idName = nameInformationHciFatalError;
        break;
    case informationDeviceDisconnected:
        idName = nameInformationDeviceDisconnected;
        break;
    case informationPairingError:
        idName = nameInformationPairingError;
        break;
    case informationPairingComplete:
        idName = nameInformationPairingComplete;
        break;
    case implVersion:
        idName = nameImplVersion;
        break;
    case noOperation:
        idName = nameNOP;
        break;
    default:
        idName.format(decimalFormat, id);
        break;
    }
    switch (result) {
    case CHBEvent::Ok:
        resultName = resultOk;
        break;
    case CHBEvent::Invalid:
        resultName = resultInvalid;
        break;
    case CHBEvent::DataOk:
        resultName = resultDataOk;
        break;
    case CHBEvent::DataInvalid:
        resultName = resultDataInvalid;
        break;
    case CHBEvent::RequestError:
        resultName = resultRequestError;
        break;
    case CHBEvent::RequestBusy:
        resultName = resultRequestBusy;
        break;
    default:
        resultName.format(decimalFormat, result);
        break;
    }
    if (hasData(result)) {
        int state;
        int listState;
        switch (id) {
        case responseEnableBluetooth: {
            state = proxy->enabledState();
            trace.info(msgEnableBluetooth, bssResultName(proxy->serviceResult()), bssStateName(state));
            break;
        }
        case responseDisableBluetooth: {
            state = proxy->enabledState();
            trace.info(msgDisableBluetooth, bssResultName(proxy->serviceResult()), bssStateName(state));
            break;
        }
        case responseGetConnectionHistory: {
            state = proxy->databaseState();
            listState = proxy->connectionListState();
            const int &resultCode = proxy->databaseResult();
            const CBTConnectionList &connections = proxy->connectionList();
            int count = connections.count();
            trace.info(msgGetConnectionHistory, bssResultName(resultCode), bssStateName(state), count, bssStateName(listState));
            if (listState == DATA_OK) {
                for (int i = 0; i < connections.count(); i++) {
                    const CBTConnection &connection = connections[i];
                    trace.info(msgConnection, i, connection.m_address.toString().c_str(), connection.m_service);
                }
            }
            break;
        }
        case responseStoreDatabase: {
            state = proxy->databaseState();
            trace.info(msgStoreDatabase, bssResultName(proxy->databaseResult()), bssStateName(state));
            break;
        }
        case responseDeleteDatabase: {
            state = proxy->databaseState();
            trace.info(msgDeleteDatabase, bssResultName(proxy->databaseResult()), bssStateName(state));
            break;
        }
        case responseGetServiceList: {
            const CBTProfileList *profiles;
            const CBTServiceIdList *services;
            int serviceState;
            state = proxy->databaseState();
            listState = proxy->profileListState();
            profiles = &proxy->profileList();
            serviceState = proxy->serviceListState();
            services = &proxy->serviceList();
            int profileCount = profiles->count();
            int serviceCount = services->count();
            const int &resultCode = proxy->databaseResult();
            trace.info(msgGetServiceList, bssResultName(resultCode), bssStateName(state), profileCount, bssStateName(listState), serviceCount, bssStateName(serviceState));
            if (listState == DATA_OK && profiles->count() > 0) {
                trace.info(msgProfileList);
                for (int i = 0; i < profiles->count(); i++) {
                    unsigned short uuid = (*profiles)[i].m_uuid;
                    unsigned char major = (*profiles)[i].m_major;
                    unsigned char minor = (*profiles)[i].m_minor;
                    trace.info(msgProfile, i, uuid, major, minor);
                }
            }
            if (serviceState == DATA_OK && services->count() > 0) {
                trace.info(msgServiceList);
                for (int i = 0; i < services->count(); i++)
                    trace.info(msgService, i, (*services)[i]);
            }
            break;
        }
        case responseRemoveConnectionHistoryEntry:
            trace.info(msgRemoveConnectionHistoryEntry, bssResultName(proxy->databaseResult()));
            break;
        case responseSetEnabledServices:
            trace.info(msgSetEnabledServices, bssResultName(proxy->serviceResult()));
            break;
        case responseGetSupportedServices: {
            const CBTSupportedServiceList &services = proxy->supportedServices();
            trace.info(msgGetSupportedServices, bssResultName(proxy->serviceResult()));
            if (services.count() > 0) {
                for (int i = 0; i < services.count(); i++) {
                    const CBTSupportedService &service = services[i];
                    trace.info(msgSupportedService, i, service.m_service, service.m_enabled);
                }
            }
            break;
        }
        case responseSendHCICommand: {
            const char *hciResult = proxy->hciResult().c_str();
            trace.info(msgSendHCICommand, bssResultName(proxy->serviceResult()), hciResult);
            break;
        }
        case informationHciFatalError:
            trace.info(msgHciFatalError);
            break;
        case informationDeviceDisconnected: {
            int reasonState = proxy->disconnectReasonState();
            state = proxy->disconnectAddressState();
            const int &reason = proxy->disconnectReason();
            trace.info(msgDeviceDisconnected, proxy->address().toString().c_str(), bssStateName(reasonState), disconnectReasonName(reason), bssStateName(state));
            break;
        }
        case informationPairingError: {
            const int &reason = proxy->pairingError();
            trace.info(msgPairingError, proxy->address().toString().c_str(), pairingErrorName(reason));
            break;
        }
        case informationPairingComplete:
            trace.info(msgPairingComplete, proxy->address().toString().c_str());
            break;
        default:
            trace.info(msgProcessEvent, idName.c_str(), resultName.c_str());
            break;
        }
    } else {
        trace.info(msgProcessEvent, idName.c_str(), resultName.c_str());
    }
}
