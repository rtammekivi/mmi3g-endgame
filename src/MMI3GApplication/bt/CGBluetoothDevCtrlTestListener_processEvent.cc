/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/bt -Isrc/MMI3GApplication/most -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN16CBTDeviceAddressC1Ev=0x08f6e750 _ZN16CBTDeviceAddressD1Ev=0x08f6e730 _ZN17CBTPendingServicenwEj=0x0807e738 _ZdlPv=0x0807e414 */
#include "CHBTrace.h"
#include "CBTDeviceAddress.h"

struct CBTServiceClass {
    CHBString connectionStatusName() const __asm__("FUN_08f6d2a0");
    CHBString name() const __asm__("FUN_08f6d338");
    int m_status;
    int m_id;
    unsigned char m_instance;
};

class CBTServiceClassList {
public:
    int count() const { return m_count; }
    const CBTServiceClass &operator[](int i) const __asm__("FUN_08f6de98");

private:
    int m_count;
    int m_capacity;
    CBTServiceClass *m_data;
    CBTServiceClass m_default;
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

struct CBTInquiryResult {
    CHBString m_name;
    CBTDeviceAddress m_address;
    CBTDeviceClass m_deviceClass;
    int m_deviceStatus;
    int m_connection;
    CBTServiceClassList m_services;
    int m_profilesResolved;
    CBTProfileList m_profiles;
};

class CBTInquiryResultList {
public:
    int count() const __asm__("FUN_08f6d540");
    const CBTInquiryResult &operator[](int i) const __asm__("FUN_08f6de38");

private:
    int m_count;
    int m_capacity;
    CBTInquiryResult *m_data;
    CBTInquiryResult m_default;
};

struct CBTConnectionStatus {
    int m_mode;
    short m_rssi;
    short m_tpl;
    CBTDeviceAddress m_address;
};

class CBTConnectionStatusList {
public:
    int count() const { return m_count; }
    const CBTConnectionStatus &operator[](int i) const __asm__("FUN_08f88b70");

private:
    int m_count;
    int m_capacity;
    CBTConnectionStatus *m_data;
    CBTConnectionStatus m_default;
};

struct CBTLinkPolicy {
    int m_masterSlave;
    int m_hold;
    int m_sniff;
    int m_park;
};

struct CBTVersionInfo {
    CHBString m_stackSoftware;
    CHBString m_transceiverSoftware;
    CHBString m_transceiverHardware;
};

struct CBTPasskeyStatus {
    int m_required;
    CBTDeviceAddress m_address;
    CHBString m_name;
};

struct CBTPendingService {
    void *operator new(unsigned size) throw();
    CBTDeviceAddress m_address;
    unsigned short m_uuid;
    int m_pending;
};

class CSGBluetooth {
public:
    const CBTDeviceAddress &deviceAddress() const { return m_deviceAddress; }
    const int &inquiryMode() const { return m_inquiryMode; }
    const CHBString &userFriendlyName() const { return m_userFriendlyName; }
    const CBTDeviceClass &classOfDevice() const { return m_classOfDevice; }
    const int &accessibleMode() const { return m_accessibleMode; }
    const int &securityMode() const { return m_securityMode; }
    const CBTLinkPolicy &inboundLinkPolicy() const { return m_inboundLinkPolicy; }
    const CBTLinkPolicy &outboundLinkPolicy() const { return m_outboundLinkPolicy; }
    const int &connectionRole() const { return m_connectionRole; }
    const CBTVersionInfo &versionInfo() const { return m_versionInfo; }
    const CBTConnectionStatusList &connectionsStatusList() const { return m_connectionsStatusList; }
    const CBTPasskeyStatus &passkeyStatus() const { return m_passkeyStatus; }
    const int &bluetoothStatus() const { return m_bluetoothStatus; }
    int inquiryModeState() const { return m_inquiryModeState; }
    int deviceAddressState() const { return m_deviceAddressState; }
    int userFriendlyNameState() const { return m_userFriendlyNameState; }
    int accessibleModeState() const { return m_accessibleModeState; }
    int securityModeState() const { return m_securityModeState; }
    int outboundLinkPolicyState() const { return m_outboundLinkPolicyState; }
    int inboundLinkPolicyState() const { return m_inboundLinkPolicyState; }
    int connectionRoleState() const { return m_connectionRoleState; }
    int bluetoothStatusState() const { return m_bluetoothStatusState; }
    int classOfDeviceState() const { return m_classOfDeviceState; }
    int versionInfoState() const { return m_versionInfoState; }
    int connectionsStatusListState() const { return m_connectionsStatusListState; }
    int passkeyStatusState() const { return m_passkeyStatusState; }
    const int &checkAntennaSuccessful() const { return m_checkAntennaSuccessful; }
    const int &antennaStatus() const { return m_antennaStatus; }
    const int &enableSuccessful() const { return m_enableSuccessful; }
    const int &passkeySuccessful() const { return m_passkeySuccessful; }
    const int &pairingErrorReason() const { return m_pairingErrorReason; }
    const int &authoriseSuccessful() const { return m_authoriseSuccessful; }
    const int &removeSuccessful() const { return m_removeSuccessful; }
    const int &connectSuccessful() const { return m_connectSuccessful; }
    const int &disconnectSuccessful() const { return m_disconnectSuccessful; }
    const int &setTrustSuccessful() const { return m_setTrustSuccessful; }
    const short &devicesFound() const { return m_devicesFound; }
    const int &setNameSuccessful() const { return m_setNameSuccessful; }
    const CBTInquiryResultList &deviceList() const { return m_deviceList; }
    const CBTInquiryResult &updatedDevice() const { return m_updatedDevice; }
    const int &typeOfUpdate() const { return m_typeOfUpdate; }
    const CBTDeviceAddress &serviceDevice() const { return m_serviceDevice; }
    const unsigned short &serviceUuid() const { return m_serviceUuid; }
    const int &servicePending() const { return m_servicePending; }
    const int &answerSuccessful() const { return m_answerSuccessful; }
    const int &connectServiceResult() const { return m_connectServiceResult; }
    const int &pairingSuccessful() const { return m_pairingSuccessful; }
    const CBTConnectionStatusList &connectionsStatus() const { return m_connectionsStatus; }

private:
    char m_0[100];
    int m_bluetoothStatus;
    CBTDeviceAddress m_deviceAddress;
    int m_inquiryMode;
    CHBString m_userFriendlyName;
    CBTDeviceClass m_classOfDevice;
    int m_accessibleMode;
    int m_securityMode;
    CBTLinkPolicy m_inboundLinkPolicy;
    CBTLinkPolicy m_outboundLinkPolicy;
    int m_connectionRole;
    CBTVersionInfo m_versionInfo;
    CBTConnectionStatusList m_connectionsStatusList;
    CBTPasskeyStatus m_passkeyStatus;
    int m_inquiryModeState;
    int m_deviceAddressState;
    int m_userFriendlyNameState;
    int m_accessibleModeState;
    int m_securityModeState;
    int m_outboundLinkPolicyState;
    int m_inboundLinkPolicyState;
    int m_connectionRoleState;
    int m_bluetoothStatusState;
    int m_classOfDeviceState;
    int m_versionInfoState;
    int m_connectionsStatusListState;
    int m_passkeyStatusState;
    char m_312[88];
    int m_checkAntennaSuccessful;
    int m_antennaStatus;
    int m_enableSuccessful;
    int m_passkeySuccessful;
    int m_pairingErrorReason;
    int m_authoriseSuccessful;
    int m_removeSuccessful;
    int m_connectSuccessful;
    int m_disconnectSuccessful;
    int m_setTrustSuccessful;
    short m_devicesFound;
    int m_setNameSuccessful;
    CBTInquiryResultList m_deviceList;
    CBTInquiryResult m_updatedDevice;
    int m_typeOfUpdate;
    CBTDeviceAddress m_serviceDevice;
    unsigned short m_serviceUuid;
    int m_servicePending;
    int m_answerSuccessful;
    int m_connectServiceResult;
    int m_pairingSuccessful;
    CBTConnectionStatusList m_connectionsStatus;
};

struct CSGBluetoothEvent {
    char m_0[20];
    CSGBluetooth *m_sender;
    int m_result;
    unsigned m_id;
};

class CGBluetoothDevCtrlTestListener {
public:
    void processEvent(const CSGBluetoothEvent &event) __asm__("FUN_08f88ba8");
};

extern const char unknownText[] __asm__("s_0993a768");
extern const char updateRequestSetPassKey[] __asm__("s_0993a774");
extern const char updateRequestConnectDevice[] __asm__("s_0993a790");
extern const char updateRequestSetDeviceTrust[] __asm__("s_0993a7ac");
extern const char updateRequestStartInquiry[] __asm__("s_0993a7cc");
extern const char updateRequestAbortInquiry[] __asm__("s_0993a7e8");
extern const char updateRequestSetUserFriendlyName[] __asm__("s_0993a804");
extern const char updateRequestSetInquiryMode[] __asm__("s_0993a828");
extern const char updateRequestSetAccessibleMode[] __asm__("s_0993a848");
extern const char updateRequestSetSecurityMode[] __asm__("s_0993a868");
extern const char updateRequestSetLinkPolicy[] __asm__("s_0993a888");
extern const char updateRequestSetConnectionRole[] __asm__("s_0993a8a4");
extern const char updateRequestGetCompleteDeviceList[] __asm__("s_0993a8c4");
extern const char updateRequestRejectPasskey[] __asm__("s_0993a8e8");
extern const char updateRequestSetClassOfDevice[] __asm__("s_0993a904");
extern const char updateRequestEnableBluetooth[] __asm__("s_0993a924");
extern const char updateRequestDisconnectDevice[] __asm__("s_0993a944");
extern const char updateRequestRemoveAuthentication[] __asm__("s_0993a964");
extern const char updateRequestAuthoriseDevice[] __asm__("s_0993a988");
extern const char updateRequestSetDeviceName[] __asm__("s_0993a9a8");
extern const char updateRequestAnswerServiceRequest[] __asm__("s_0993a9c4");
extern const char updateRequestConnectService[] __asm__("s_0993a9e8");
extern const char updateRequestDisconnectService[] __asm__("s_0993aa08");
extern const char updateRequestPairDevice[] __asm__("s_0993aa28");
extern const char updateRequestAbortSetPasskey[] __asm__("s_0993aa44");
extern const char updateRequestCheckAntennaStatus[] __asm__("s_0993aa64");
extern const char updateRequestGetConnectionsStatusList[] __asm__("s_0993aa88");
extern const char updateResponseConnectDevice[] __asm__("s_0993aab0");
extern const char updateResponseStartInquiry[] __asm__("s_0993aad0");
extern const char updateResponsePasskeyResult[] __asm__("s_0993aaec");
extern const char updateResponseDisconnectDevice[] __asm__("s_0993ab0c");
extern const char updateResponseCompleteDeviceList[] __asm__("s_0993ab2c");
extern const char updateResponseDeviceListUpdated[] __asm__("s_0993ab50");
extern const char updateResponseEnableBluetooth[] __asm__("s_0993ab74");
extern const char updateResponseSetDeviceTrust[] __asm__("s_0993ab94");
extern const char updateResponseRemoveAuthentication[] __asm__("s_0993abb4");
extern const char updateResponseAuthoriseDevice[] __asm__("s_0993abd8");
extern const char updateResponseSetDeviceName[] __asm__("s_0993abf8");
extern const char updateResponseServiceRequest[] __asm__("s_0993ac18");
extern const char updateResponseAnswerServiceRequest[] __asm__("s_0993ac38");
extern const char updateResponseConnectService[] __asm__("s_0993ac5c");
extern const char updateResponseDisconnectService[] __asm__("s_0993ac7c");
extern const char updateResponsePairDevice[] __asm__("s_0993aca0");
extern const char updateResponseCheckAntennaStatus[] __asm__("s_0993acbc");
extern const char updateResponseGetConnectionsStatusList[] __asm__("s_0993ace0");
extern const char updateInquiryMode[] __asm__("s_0993ad08");
extern const char updateBTDeviceAddress[] __asm__("s_0993ad1c");
extern const char updateUserFriendlyName[] __asm__("s_0993ad34");
extern const char updateAccessibleMode[] __asm__("s_0993ad4c");
extern const char updateSecurityMode[] __asm__("s_0993ad64");
extern const char updateOutboundLinkPolicy[] __asm__("s_0993ad78");
extern const char updateInboundLinkPolicy[] __asm__("s_0993ad94");
extern const char updateConnectionRole[] __asm__("s_0993adb0");
extern const char updateBluetoothStatus[] __asm__("s_0993adc8");
extern const char updateClassOfDevice[] __asm__("s_0993ade0");
extern const char updateHWSWInfo[] __asm__("s_0993adf8");
extern const char updateConnectionsStatusList[] __asm__("s_0993ae08");
extern const char updatePasskeyStatus[] __asm__("s_0993ae28");
extern const char updateImplVersion[] __asm__("s_0993ae40");
extern const char updateNOP[] __asm__("s_0993ae54");
extern const char numberFormat[] __asm__("s_0993ae60");
extern const char resultOk[] __asm__("s_0993ae64");
extern const char resultInvalid[] __asm__("s_0993ae70");
extern const char resultDataOk[] __asm__("s_0993ae80");
extern const char resultDataInvalid[] __asm__("s_0993ae90");
extern const char resultRequestError[] __asm__("s_0993aea4");
extern const char resultRequestBusy[] __asm__("s_0993aebc");
extern const char infoConnectDevice[] __asm__("s_0993aed0");
extern const char infoStartInquiry[] __asm__("s_0993af08");
extern const char pairingErrorUser[] __asm__("s_0993af40");
extern const char pairingErrorTimeout[] __asm__("s_0993af50");
extern const char pairingErrorUnknown[] __asm__("s_0993af64");
extern const char infoPasskeyResult[] __asm__("s_0993af78");
extern const char infoDisconnectDevice[] __asm__("s_0993afc8");
extern const char infoCompleteDeviceList[] __asm__("s_0993b004");
extern const char infoDevice[] __asm__("s_0993b034");
extern const char infoDeviceServices[] __asm__("s_0993b0a4");
extern const char infoDeviceService[] __asm__("s_0993b0b8");
extern const char infoDeviceProfiles[] __asm__("s_0993b0fc");
extern const char infoDeviceProfile[] __asm__("s_0993b118");
extern const char infoDeviceListUpdated[] __asm__("s_0993b144");
extern const char infoUpdatedServices[] __asm__("s_0993b1f0");
extern const char infoUpdatedService[] __asm__("s_0993b1fc");
extern const char infoUpdatedProfiles[] __asm__("s_0993b23c");
extern const char infoUpdatedProfile[] __asm__("s_0993b254");
extern const char infoEnableBluetooth[] __asm__("s_0993b278");
extern const char infoSetDeviceTrust[] __asm__("s_0993b2b0");
extern const char infoRemoveAuthentication[] __asm__("s_0993b2f0");
extern const char infoAuthoriseDevice[] __asm__("s_0993b334");
extern const char infoSetDeviceName[] __asm__("s_0993b370");
extern const char infoServiceRequest[] __asm__("s_0993b3ac");
extern const char infoAnswerServiceRequest[] __asm__("s_0993b400");
extern const char serviceErrorNone[] __asm__("s_0993b444");
extern const char serviceErrorDefault[] __asm__("s_0993b454");
extern const char serviceErrorTimeout[] __asm__("s_0993b468");
extern const char serviceErrorRfcomm[] __asm__("s_0993b47c");
extern const char serviceErrorBusy[] __asm__("s_0993b48c");
extern const char serviceErrorWeakLinkKey[] __asm__("s_0993b49c");
extern const char infoConnectService[] __asm__("s_0993b4b4");
extern const char infoDisconnectService[] __asm__("s_0993b508");
extern const char infoPairDevice[] __asm__("s_0993b548");
extern const char infoCheckAntennaStatus[] __asm__("s_0993b57c");
extern const char infoGetConnectionsStatusList[] __asm__("s_0993b5dc");
extern const char infoConnectionsStatus[] __asm__("s_0993b610");
extern const char infoInquiryMode[] __asm__("s_0993b650");
extern const char infoBTDeviceAddress[] __asm__("s_0993b688");
extern const char infoUserFriendlyName[] __asm__("s_0993b6bc");
extern const char infoAccessibleMode[] __asm__("s_0993b6f0");
extern const char infoSecurityMode[] __asm__("s_0993b72c");
extern const char infoOutboundLinkPolicy[] __asm__("s_0993b764");
extern const char infoInboundLinkPolicy[] __asm__("s_0993b7b8");
extern const char infoConnectionRole[] __asm__("s_0993b808");
extern const char infoBluetoothStatus[] __asm__("s_0993b83c");
extern const char infoClassOfDevice[] __asm__("s_0993b874");
extern const char infoHWSWInfo[] __asm__("s_0993b8a4");
extern const char infoConnectionsStatusList[] __asm__("s_0993b90c");
extern const char infoConnectionsStatusListEmpty[] __asm__("s_0993b970");
extern const char infoPasskeyStatus[] __asm__("s_0993b9a0");
extern const char infoEvent[] __asm__("s_0993b9e0");

extern const CHBTraceInfo traceTest __asm__("d_09d77164");
extern CBTPendingService *pendingService __asm__("d_09a5c8c8");

CHBString btDeviceStatusName(int status) __asm__("FUN_08f6d444");
CHBString btDeviceConnectionName(int connection) __asm__("FUN_08f6d4c0");
const char *connectionModeName(int mode) __asm__("FUN_08f888e4");
const char *attributeStateName(int state) __asm__("FUN_08f8893c");
const char *antennaStatusName(int status) __asm__("FUN_093a4914");
const char *bluetoothStatusName(int status) __asm__("FUN_093a4984");
const char *inquiryModeName(int mode) __asm__("FUN_093a4a1c");
const char *securityModeName(int mode) __asm__("FUN_093a4a74");
const char *connectionRoleName(int role) __asm__("FUN_093a4ad8");
const char *deviceListUpdateName(int type) __asm__("FUN_093a4b1c");
const char *accessibleModeName(int mode) __asm__("FUN_093a4b78");

static inline CHBString pairingErrorName(int reason)
{
    CHBString text;
    switch (reason) {
    case 0:
        text = pairingErrorUser;
        break;
    case 1:
        text = pairingErrorTimeout;
        break;
    case 2:
        text = pairingErrorUnknown;
        break;
    default:
        text = unknownText;
        break;
    }
    return text;
}

static inline CHBString connectServiceResultName(int error)
{
    CHBString text;
    switch (error) {
    case 0:
        text = serviceErrorNone;
        break;
    case 1:
        text = serviceErrorDefault;
        break;
    case 2:
        text = serviceErrorTimeout;
        break;
    case 3:
        text = serviceErrorRfcomm;
        break;
    case 4:
        text = serviceErrorBusy;
        break;
    case 5:
        text = serviceErrorWeakLinkKey;
        break;
    default:
        text = unknownText;
        break;
    }
    return text;
}

void CGBluetoothDevCtrlTestListener::processEvent(const CSGBluetoothEvent &event)
{
    CHBTrace trace(&traceTest);
    unsigned id = event.m_id;
    int result = event.m_result;
    const CSGBluetooth *bluetooth = event.m_sender;
    CHBString resultText;
    CHBString idText;
    switch (id) {
    case 0:
        idText = updateRequestSetPassKey;
        break;
    case 1:
        idText = updateRequestConnectDevice;
        break;
    case 2:
        idText = updateRequestSetDeviceTrust;
        break;
    case 3:
        idText = updateRequestStartInquiry;
        break;
    case 4:
        idText = updateRequestAbortInquiry;
        break;
    case 5:
        idText = updateRequestSetUserFriendlyName;
        break;
    case 6:
        idText = updateRequestSetInquiryMode;
        break;
    case 7:
        idText = updateRequestSetAccessibleMode;
        break;
    case 8:
        idText = updateRequestSetSecurityMode;
        break;
    case 9:
        idText = updateRequestSetLinkPolicy;
        break;
    case 10:
        idText = updateRequestSetConnectionRole;
        break;
    case 11:
        idText = updateRequestGetCompleteDeviceList;
        break;
    case 12:
        idText = updateRequestRejectPasskey;
        break;
    case 13:
        idText = updateRequestSetClassOfDevice;
        break;
    case 14:
        idText = updateRequestEnableBluetooth;
        break;
    case 15:
        idText = updateRequestDisconnectDevice;
        break;
    case 16:
        idText = updateRequestRemoveAuthentication;
        break;
    case 17:
        idText = updateRequestAuthoriseDevice;
        break;
    case 18:
        idText = updateRequestSetDeviceName;
        break;
    case 19:
        idText = updateRequestAnswerServiceRequest;
        break;
    case 20:
        idText = updateRequestConnectService;
        break;
    case 21:
        idText = updateRequestDisconnectService;
        break;
    case 22:
        idText = updateRequestPairDevice;
        break;
    case 23:
        idText = updateRequestAbortSetPasskey;
        break;
    case 24:
        idText = updateRequestCheckAntennaStatus;
        break;
    case 25:
        idText = updateRequestGetConnectionsStatusList;
        break;
    case 0x80000000:
        idText = updateResponseConnectDevice;
        break;
    case 0x80000001:
        idText = updateResponseStartInquiry;
        break;
    case 0x80000002:
        idText = updateResponsePasskeyResult;
        break;
    case 0x80000003:
        idText = updateResponseDisconnectDevice;
        break;
    case 0x80000004:
        idText = updateResponseCompleteDeviceList;
        break;
    case 0x80000005:
        idText = updateResponseDeviceListUpdated;
        break;
    case 0x80000006:
        idText = updateResponseEnableBluetooth;
        break;
    case 0x80000007:
        idText = updateResponseSetDeviceTrust;
        break;
    case 0x80000008:
        idText = updateResponseRemoveAuthentication;
        break;
    case 0x80000009:
        idText = updateResponseAuthoriseDevice;
        break;
    case 0x8000000a:
        idText = updateResponseSetDeviceName;
        break;
    case 0x8000000b:
        idText = updateResponseServiceRequest;
        break;
    case 0x8000000c:
        idText = updateResponseAnswerServiceRequest;
        break;
    case 0x8000000d:
        idText = updateResponseConnectService;
        break;
    case 0x8000000e:
        idText = updateResponseDisconnectService;
        break;
    case 0x8000000f:
        idText = updateResponsePairDevice;
        break;
    case 0x80000010:
        idText = updateResponseCheckAntennaStatus;
        break;
    case 0x80000011:
        idText = updateResponseGetConnectionsStatusList;
        break;
    case 0xc0000000:
        idText = updateInquiryMode;
        break;
    case 0xc0000001:
        idText = updateBTDeviceAddress;
        break;
    case 0xc0000002:
        idText = updateUserFriendlyName;
        break;
    case 0xc0000003:
        idText = updateAccessibleMode;
        break;
    case 0xc0000004:
        idText = updateSecurityMode;
        break;
    case 0xc0000005:
        idText = updateOutboundLinkPolicy;
        break;
    case 0xc0000006:
        idText = updateInboundLinkPolicy;
        break;
    case 0xc0000007:
        idText = updateConnectionRole;
        break;
    case 0xc0000008:
        idText = updateBluetoothStatus;
        break;
    case 0xc0000009:
        idText = updateClassOfDevice;
        break;
    case 0xc000000a:
        idText = updateHWSWInfo;
        break;
    case 0xc000000b:
        idText = updateConnectionsStatusList;
        break;
    case 0xc000000c:
        idText = updatePasskeyStatus;
        break;
    case 0xfffffffe:
        idText = updateImplVersion;
        break;
    case 0xffffffff:
        idText = updateNOP;
        break;
    default:
        idText.format(numberFormat, id);
        break;
    }
    switch (result) {
    case 0x200:
        resultText = resultOk;
        break;
    case 0x201:
        resultText = resultInvalid;
        break;
    case 0x202:
        resultText = resultDataOk;
        break;
    case 0x203:
        resultText = resultDataInvalid;
        break;
    case 0x204:
        resultText = resultRequestError;
        break;
    case 0x205:
        resultText = resultRequestBusy;
        break;
    default:
        resultText.format(numberFormat, result);
        break;
    }
    int valid = result == 0x200;
    int validData = result == 0x202;
    if (valid | validData) {
        int state;
        int j;
        switch (id) {
        case 0x80000000:
            trace.info(infoConnectDevice, bluetooth->connectSuccessful());
            break;
        case 0x80000001:
            trace.info(infoStartInquiry, bluetooth->devicesFound());
            break;
        case 0x80000002: {
            const int &successful = bluetooth->passkeySuccessful();
            trace.info(infoPasskeyResult, successful,
                       pairingErrorName(bluetooth->pairingErrorReason()).c_str());
            break;
        }
        case 0x80000003:
            trace.info(infoDisconnectDevice, bluetooth->disconnectSuccessful());
            break;
        case 0x80000004: {
            const CBTInquiryResultList &devices = bluetooth->deviceList();
            trace.info(infoCompleteDeviceList, devices.count());
            for (int i = 0; i < devices.count(); i++) {
                trace.info(infoDevice, i, devices[i].m_address.toString().c_str(), devices[i].m_name.c_str(),
                           devices[i].m_deviceClass.value(), btDeviceStatusName(devices[i].m_deviceStatus).c_str(),
                           devices[i].m_deviceStatus, btDeviceConnectionName(devices[i].m_connection).c_str(),
                           devices[i].m_connection, devices[i].m_profilesResolved);
                if (devices[i].m_services.count() > 0) {
                    trace.info(infoDeviceServices);
                    for (j = 0; j < devices[i].m_services.count(); j++) {
                        const CBTServiceClass &service = devices[i].m_services[j];
                        trace.info(infoDeviceService, j, service.connectionStatusName().c_str(),
                                   service.name().c_str(), service.m_instance);
                    }
                }
                if (devices[i].m_profilesResolved == 1 && devices[i].m_profiles.count() > 0) {
                    trace.info(infoDeviceProfiles);
                    for (j = 0; j < devices[i].m_profiles.count(); j++) {
                        const CBTProfileId &profile = devices[i].m_profiles[j];
                        trace.info(infoDeviceProfile, j, profile.m_uuid, profile.m_major, profile.m_minor);
                    }
                }
            }
            break;
        }
        case 0x80000005: {
            const int &type = bluetooth->typeOfUpdate();
            const CBTInquiryResult &device = bluetooth->updatedDevice();
            trace.info(infoDeviceListUpdated, deviceListUpdateName(type), device.m_address.toString().c_str(),
                       device.m_name.c_str(), device.m_deviceClass.value(),
                       btDeviceStatusName(device.m_deviceStatus).c_str(), device.m_deviceStatus,
                       btDeviceConnectionName(device.m_connection).c_str(), device.m_connection,
                       device.m_profilesResolved);
            if (device.m_services.count() > 0) {
                trace.info(infoUpdatedServices);
                for (j = 0; j < device.m_services.count(); j++) {
                    const CBTServiceClass &service = device.m_services[j];
                    trace.info(infoUpdatedService, j, service.connectionStatusName().c_str(),
                               service.name().c_str(), service.m_instance);
                }
            }
            if (device.m_profilesResolved == 1 && device.m_profiles.count() > 0) {
                trace.info(infoUpdatedProfiles);
                for (int i = 0; i < device.m_profiles.count(); i++) {
                    const CBTProfileId &profile = device.m_profiles[i];
                    trace.info(infoUpdatedProfile, i, profile.m_uuid, profile.m_major, profile.m_minor);
                }
            }
            break;
        }
        case 0x80000006:
            trace.info(infoEnableBluetooth, bluetooth->enableSuccessful());
            break;
        case 0x80000007:
            trace.info(infoSetDeviceTrust, bluetooth->setTrustSuccessful());
            break;
        case 0x80000008:
            trace.info(infoRemoveAuthentication, bluetooth->removeSuccessful());
            break;
        case 0x80000009:
            trace.info(infoAuthoriseDevice, bluetooth->authoriseSuccessful());
            break;
        case 0x8000000a:
            trace.info(infoSetDeviceName, bluetooth->setNameSuccessful());
            break;
        case 0x8000000b: {
            const CBTDeviceAddress &address = bluetooth->serviceDevice();
            const unsigned short &uuid = bluetooth->serviceUuid();
            const int &pending = bluetooth->servicePending();
            trace.info(infoServiceRequest, address.toString().c_str(), uuid, pending);
            if (pending == 1) {
                if (pendingService == 0)
                    pendingService = new CBTPendingService;
                pendingService->m_address = address;
                pendingService->m_uuid = uuid;
                pendingService->m_pending = pending;
            } else if (pendingService != 0) {
                delete pendingService;
                pendingService = 0;
            }
            break;
        }
        case 0x8000000c:
            trace.info(infoAnswerServiceRequest, bluetooth->answerSuccessful());
            break;
        case 0x8000000d: {
            const int &successful = bluetooth->connectSuccessful();
            trace.info(infoConnectService, successful,
                       connectServiceResultName(bluetooth->connectServiceResult()).c_str());
            break;
        }
        case 0x8000000e:
            trace.info(infoDisconnectService, bluetooth->disconnectSuccessful());
            break;
        case 0x8000000f:
            trace.info(infoPairDevice, bluetooth->pairingSuccessful());
            break;
        case 0x80000010: {
            const int &status = bluetooth->antennaStatus();
            const int &successful = bluetooth->checkAntennaSuccessful();
            trace.info(infoCheckAntennaStatus, antennaStatusName(status), status, successful);
            break;
        }
        case 0x80000011: {
            const CBTConnectionStatusList &list = bluetooth->connectionsStatus();
            trace.info(infoGetConnectionsStatusList, list.count());
            for (int i = 0; i < list.count(); i++) {
                const char *modeName = connectionModeName(list[i].m_mode);
                short rssi = list[i].m_rssi;
                short tpl = list[i].m_tpl;
                trace.info(infoConnectionsStatus, i, modeName, rssi, tpl);
            }
            break;
        }
        case 0xc0000000: {
            state = bluetooth->inquiryModeState();
            const int &mode = bluetooth->inquiryMode();
            trace.info(infoInquiryMode, inquiryModeName(mode), mode, attributeStateName(state));
            break;
        }
        case 0xc0000001: {
            state = bluetooth->deviceAddressState();
            trace.info(infoBTDeviceAddress, bluetooth->deviceAddress().toString().c_str(), attributeStateName(state));
            break;
        }
        case 0xc0000002: {
            state = bluetooth->userFriendlyNameState();
            trace.info(infoUserFriendlyName, bluetooth->userFriendlyName().c_str(), attributeStateName(state));
            break;
        }
        case 0xc0000003: {
            state = bluetooth->accessibleModeState();
            const int &mode = bluetooth->accessibleMode();
            trace.info(infoAccessibleMode, accessibleModeName(mode), mode, attributeStateName(state));
            break;
        }
        case 0xc0000004: {
            state = bluetooth->securityModeState();
            const int &mode = bluetooth->securityMode();
            trace.info(infoSecurityMode, securityModeName(mode), mode, attributeStateName(state));
            break;
        }
        case 0xc0000005: {
            state = bluetooth->outboundLinkPolicyState();
            const CBTLinkPolicy &policy = bluetooth->outboundLinkPolicy();
            trace.info(infoOutboundLinkPolicy, policy.m_masterSlave, policy.m_hold, policy.m_park, policy.m_sniff,
                       attributeStateName(state));
            break;
        }
        case 0xc0000006: {
            state = bluetooth->inboundLinkPolicyState();
            const CBTLinkPolicy &policy = bluetooth->inboundLinkPolicy();
            trace.info(infoInboundLinkPolicy, policy.m_masterSlave, policy.m_hold, policy.m_park, policy.m_sniff,
                       attributeStateName(state));
            break;
        }
        case 0xc0000007: {
            state = bluetooth->connectionRoleState();
            const int &role = bluetooth->connectionRole();
            trace.info(infoConnectionRole, connectionRoleName(role), role, attributeStateName(state));
            break;
        }
        case 0xc0000008: {
            state = bluetooth->bluetoothStatusState();
            const int &status = bluetooth->bluetoothStatus();
            trace.info(infoBluetoothStatus, bluetoothStatusName(status), status, attributeStateName(state));
            break;
        }
        case 0xc0000009: {
            state = bluetooth->classOfDeviceState();
            trace.info(infoClassOfDevice, bluetooth->classOfDevice().value(), attributeStateName(state));
            break;
        }
        case 0xc000000a: {
            state = bluetooth->versionInfoState();
            const CBTVersionInfo &info = bluetooth->versionInfo();
            trace.info(infoHWSWInfo, info.m_stackSoftware.c_str(), info.m_transceiverHardware.c_str(),
                       info.m_transceiverSoftware.c_str(), attributeStateName(state));
            break;
        }
        case 0xc000000b: {
            state = bluetooth->connectionsStatusListState();
            const CBTConnectionStatusList &list = bluetooth->connectionsStatusList();
            for (int i = 0; i < list.count(); i++) {
                const CBTConnectionStatus &status = list[i];
                trace.info(infoConnectionsStatusList, i, connectionModeName(status.m_mode), status.m_mode,
                           status.m_address.toString().c_str(), status.m_rssi, status.m_tpl,
                           attributeStateName(state));
            }
            if (list.count() == 0)
                trace.info(infoConnectionsStatusListEmpty, attributeStateName(state));
            break;
        }
        case 0xc000000c: {
            int state = bluetooth->passkeyStatusState();
            const CBTPasskeyStatus &status = bluetooth->passkeyStatus();
            trace.info(infoPasskeyStatus, status.m_required, status.m_address.toString().c_str(),
                       status.m_name.c_str(), attributeStateName(state));
            break;
        }
        default:
            trace.info(infoEvent, idText.c_str(), resultText.c_str());
            break;
        }
    } else {
        trace.info(infoEvent, idText.c_str(), resultText.c_str());
    }
}
