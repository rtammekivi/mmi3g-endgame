/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/bt -Isrc/MMI3GApplication/most -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN16CBTDeviceAddressC1Ev=0x08f6e750 _ZN16CBTDeviceAddressC1ERK12CMostPayload=0x08f6eb00 _ZN16CBTDeviceAddressD1Ev=0x08f6e730 _ZN16CBTClassOfDeviceC1ERK12CMostPayload=0x08f6ed96 _ZN16CBTClassOfDeviceD1Ev=0x08f6ed72 _ZN13CBTLinkPolicyC1Ev=0x08fafdc4 _ZN13CBTLinkPolicyD1Ev=0x08fafe14 _ZN19CBTConnectionStatusC1Ev=0x08f6eb9c _ZN19CBTConnectionStatusD1Ev=0x08f6ebc0 */
#include "CHBTrace.h"
#include "CBTDeviceAddress.h"

class CMostEnum {
public:
    int get() const __asm__("FUN_0809d03c");
};

class CMostWord {
public:
    unsigned short get() const __asm__("FUN_0809d3e4");
};

class CMostByte {
public:
    unsigned char get() const __asm__("FUN_0809e6ec");
};

class CMostText {
public:
    const CHBString &get() const __asm__("FUN_08c57118");
};

class CMostClassified {
public:
    const CMostPayload &get() const __asm__("FUN_0809baa4");
};

class CMostBits {
public:
    int get(unsigned position) const __asm__("FUN_08c58804");
};

struct CBluetoothStatusFunction {
    char m_0[472];
    CMostEnum m_status;
};

struct CBdAddressFunction {
    char m_0[472];
    CMostClassified m_address;
};

struct CInquiryFunction {
    char m_0[480];
    CMostWord m_count;
};

struct CClassOfDeviceFunction {
    char m_0[472];
    CMostClassified m_class;
};

struct CUserFriendlyNameFunction {
    char m_0[424];
    CMostText m_name;
};

struct CAccessibleModeFunction {
    char m_0[424];
    CMostEnum m_mode;
};

struct CCheckAntennaStatusFunction {
    char m_0[432];
    CMostEnum m_antenna;
};

struct CSecurityModeFunction {
    char m_0[472];
    CMostEnum m_mode;
};

struct CConnectionRoleFunction {
    char m_0[472];
    CMostEnum m_role;
};

struct CInquiryModeFunction {
    char m_0[424];
    CMostEnum m_mode;
};

struct CPasskeyRequiredFunction {
    char m_0[424];
    CMostByte m_type;
    char m_425[19];
    CMostClassified m_address;
    char m_445[115];
    CMostText m_name;
};

struct CServiceRequestFunction {
    char m_0[472];
    CMostClassified m_address;
    char m_473[67];
    CMostClassified m_service;
    char m_541[67];
    CMostBits m_flags;
};

struct CLinkPolicyFunction {
    char m_0[424];
    CMostBits m_supported;
    char m_425[55];
    CMostBits m_enabled;
};

struct CHwswInfoFunction {
    char m_0[424];
    CMostText m_module;
    char m_425[47];
    CMostText m_hardware;
    char m_473[47];
    CMostText m_software;
};

class CMostErrorReply {
public:
    int errorCode() const __asm__("FUN_080b40c0");
    CMostPayload errorInfo() const __asm__("FUN_08409f90");
};

class CConnectionsStatusListFunction {
public:
    int number(const CMostEnum &column, int row) const __asm__("FUN_08c625b0");
    const CMostPayload &payload(const CMostClassified &column, int row) const __asm__("FUN_08c6222c");
    int byte(const CMostByte &column, int row) const __asm__("FUN_08c623bc");

    char m_0[434];
    unsigned char m_rows;
    char m_435[5];
    CMostEnum m_role;
    char m_441[15];
    CMostClassified m_address;
    char m_457[15];
    CMostByte m_signalStrength;
    char m_473[15];
    CMostByte m_linkQuality;
};

class CHBLogDevBluetooth {
public:
    CBluetoothStatusFunction *bluetoothStatus() __asm__("FUN_08ff9278");
    CBdAddressFunction *bdAddress() __asm__("FUN_08ff928a");
    CInquiryFunction *inquiry() __asm__("FUN_08ff929e");
    CMostErrorReply *setPasskey() __asm__("FUN_08ff92ee");
    CClassOfDeviceFunction *classOfDevice() __asm__("FUN_08ff9302");
    CUserFriendlyNameFunction *userFriendlyName() __asm__("FUN_08ff9316");
    CPasskeyRequiredFunction *passkeyRequired() __asm__("FUN_08ff932a");
    CAccessibleModeFunction *accessibleMode() __asm__("FUN_08ff933e");
    CMostErrorReply *connectService() __asm__("FUN_08ff9352");
    CServiceRequestFunction *serviceRequest() __asm__("FUN_08ff93b6");
    CMostErrorReply *setBluetoothEnable() __asm__("FUN_08ff93de");
    CCheckAntennaStatusFunction *checkAntennaStatus() __asm__("FUN_08ff93f2");
    CSecurityModeFunction *securityMode() __asm__("FUN_08ff9406");
    CLinkPolicyFunction *linkPolicy() __asm__("FUN_08ff941a");
    CConnectionRoleFunction *connectionRole() __asm__("FUN_08ff942e");
    CInquiryModeFunction *inquiryMode() __asm__("FUN_08ff9492");
    CHwswInfoFunction *hwswInfo() __asm__("FUN_08ff94a6");
    CConnectionsStatusListFunction *connectionsStatusList() __asm__("FUN_08ff94ba");
};

class CBTClassOfDevice {
public:
    CBTClassOfDevice(const CMostPayload &payload);
    ~CBTClassOfDevice();

private:
    unsigned m_value;
    int m_4[4];
};

class CBTLinkPolicy {
public:
    CBTLinkPolicy();
    ~CBTLinkPolicy();

    int m_roleSwitch;
    int m_hold;
    int m_sniff;
    int m_park;
};

class CBTConnectionStatus {
public:
    CBTConnectionStatus();
    ~CBTConnectionStatus();

    int m_mode;
    short m_signalStrength;
    short m_linkQuality;
    CBTDeviceAddress m_address;
    int m_28[3];
};

class CBTConnectionStatusList {
public:
    void clear() __asm__("FUN_08f84184");
    void append(const CBTConnectionStatus &status) __asm__("FUN_08f8432c");

private:
    int m_0[4];
};

unsigned short serviceUuid(const CMostPayload &payload) __asm__("FUN_08f6eed0");

class CGBluetoothClient {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void onServiceAvailable(int available);
    virtual void onAntennaStatus(int succeeded, int status);
    virtual void onBluetoothStatus(int status);
    virtual void onAddress(const CBTDeviceAddress &address);
    virtual void onClassOfDevice(const CBTClassOfDevice &deviceClass);
    virtual void onUserFriendlyName(const CHBString &name);
    virtual void onAccessibleMode(int mode);
    virtual void onSecurityMode(int mode);
    virtual void onConnectionRole(int role);
    virtual void onInquiryMode(int mode);
    virtual void onLinkPolicy(const CBTLinkPolicy &supported, const CBTLinkPolicy &enabled);
    virtual void vf13();
    virtual void vf14();
    virtual void onPasskeyRequired(const CBTDeviceAddress &address, unsigned char type, const CHBString &name);
    virtual void onInquiryFinished(short devices);
    virtual void onPasskeySet(int succeeded, int pairingError);
    virtual void onDeviceConnected(int succeeded);
    virtual void onDeviceDisconnected(int succeeded);
    virtual void onDefaultDeviceSet(int succeeded);
    virtual void onDefaultDeviceKicked(int succeeded);
    virtual void onServiceConnected(int succeeded, unsigned char error);
    virtual void onServiceDisconnected(int succeeded);
    virtual void onDevicePaired(int succeeded);
    virtual void onBluetoothEnabled(int result);
    virtual void onServiceRequested(const CBTDeviceAddress &address, unsigned short service, int incoming);
    virtual void onServiceResponded(int succeeded);
    virtual void onAuthenticationRemoved(int succeeded);
    virtual void onDeviceTrustSet(int succeeded);
    virtual void onDeviceNameSet(int succeeded);
    virtual void onVersions(const CHBString &hardware, const CHBString &software, const CHBString &module);
    virtual void onConnectionStatusList(const CBTConnectionStatusList &connections);
};

class CGBTDeviceListHandler {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void onDeviceList(int inquiryRunning);
    virtual void onTranslate();
    virtual void onServiceListUpdate();
};

struct CHBLogDevEvent {
    int m_0[5];
    unsigned m_reason;
    unsigned short m_functionBlock;
    unsigned short m_function;
};

enum LogDevReason {
    ReasonErrorAcknowledged,
    ReasonStatus,
    ReasonError = 4,
    ReasonResult = 7,
    ReasonMethodTimeout,
    ReasonNotificationTimeout,
    ReasonServiceAvailable = 11,
    ReasonServiceLost,
    ReasonErrorInternal = 14,
};

enum BluetoothFunction {
    FunctionBluetoothStatus = 512,
    FunctionBdAddress = 513,
    FunctionInquiry = 528,
    FunctionDeviceList = 544,
    FunctionPairDevice = 545,
    FunctionRemoveAuthentication = 547,
    FunctionSetPasskey = 548,
    FunctionClassOfDevice = 1025,
    FunctionUserFriendlyName = 1026,
    FunctionPasskeyRequired = 1059,
    FunctionAccessibleMode = 1060,
    FunctionConnectService = 1075,
    FunctionDisconnectService = 1076,
    FunctionTranslate = 1088,
    FunctionConnectDevice = 1089,
    FunctionDisconnectDevice = 1090,
    FunctionServiceRequest = 1092,
    FunctionServiceResponse = 1093,
    FunctionSetBluetoothEnable = 3073,
    FunctionCheckAntennaStatus = 3074,
    FunctionSecurityMode = 3076,
    FunctionLinkPolicy = 3077,
    FunctionConnectionRole = 3078,
    FunctionSetDeviceName = 3079,
    FunctionAddDevice = 3080,
    FunctionSetDefaultDevice = 3081,
    FunctionKickDefaultDevice = 3082,
    FunctionSetDeviceTrust = 3083,
    FunctionInquiryMode = 3086,
    FunctionServiceListGet = 3087,
    FunctionHwswInfo = 3088,
    FunctionConnectionsStatusList = 3089,
    FunctionServiceListUpdate = 3092,
};

class CGBTLogDevListener {
public:
    virtual ~CGBTLogDevListener();
    virtual void onEvent(const CHBLogDevEvent &event) __asm__("FUN_08f8318c");
    virtual void onStatus(const CHBLogDevEvent &event) __asm__("FUN_08f84348");
    virtual void onResult(const CHBLogDevEvent &event) __asm__("FUN_08f83318");
    virtual void onError(const CHBLogDevEvent &event) __asm__("FUN_08f836a4");

private:
    int m_4[3];
    CHBLogDevBluetooth *m_device;
    CGBluetoothClient *m_client;
    CGBTDeviceListHandler *m_deviceListHandler;
    CBTConnectionStatusList m_connections;
    int m_44[6];
    int m_inquiryRunning;
};

extern const CHBTraceInfo traceLogDevListener __asm__("d_09d76b78");
extern const char logDevListenerSource[] __asm__("s_09937814");
extern const char inquiryResult[] __asm__("s_099374c0");
extern const char removeAuthenticationResult[] __asm__("s_09937508");
extern const char setPasskeyResult[] __asm__("s_0993755c");
extern const char connectDeviceResult[] __asm__("s_099375a4");
extern const char disconnectDeviceResult[] __asm__("s_099375f0");
extern const char connectServiceResult[] __asm__("s_09937640");
extern const char disconnectServiceResult[] __asm__("s_0993768c");
extern const char pairDeviceResult[] __asm__("s_099376dc");
extern const char serviceResponseResult[] __asm__("s_09937724");
extern const char setBluetoothEnableResult[] __asm__("s_09937774");
extern const char checkAntennaStatusResult[] __asm__("s_099377c4");
extern const char setDeviceNameResult[] __asm__("s_09937848");
extern const char addDeviceResult[] __asm__("s_09937894");
extern const char setDefaultDeviceResult[] __asm__("s_099378dc");
extern const char kickDefaultDeviceResult[] __asm__("s_0993792c");
extern const char setDeviceTrustResult[] __asm__("s_0993797c");
extern const char serviceListGetResult[] __asm__("s_099379c8");
extern const char bluetoothStatusError[] __asm__("s_09937a64");
extern const char bdAddressError[] __asm__("s_09937ab0");
extern const char inquiryError[] __asm__("s_09937af8");
extern const char deviceListError[] __asm__("s_09937b3c");
extern const char removeAuthenticationError[] __asm__("s_09937b84");
extern const char setPasskeyError[] __asm__("s_09937bd8");
extern const char classOfDeviceError[] __asm__("s_09937c34");
extern const char userFriendlyNameError[] __asm__("s_09937c80");
extern const char passkeyRequiredError[] __asm__("s_09937cd0");
extern const char accessibleModeError[] __asm__("s_09937d20");
extern const char translateError[] __asm__("s_09937d6c");
extern const char connectDeviceError[] __asm__("s_09937db4");
extern const char disconnectDeviceError[] __asm__("s_09937e00");
extern const char connectServiceError[] __asm__("s_09937e50");
extern const char disconnectServiceError[] __asm__("s_09937e9c");
extern const char pairDeviceError[] __asm__("s_09937eec");
extern const char serviceRequestError[] __asm__("s_09937f34");
extern const char serviceResponseError[] __asm__("s_09937f80");
extern const char checkAntennaStatusError[] __asm__("s_09937fcc");
extern const char setBluetoothEnableErrorBusy[] __asm__("s_0993801c");
extern const char setBluetoothEnableError[] __asm__("s_0993807c");
extern const char securityModeError[] __asm__("s_099380cc");
extern const char linkPolicyError[] __asm__("s_09938118");
extern const char connectionRoleError[] __asm__("s_09938160");
extern const char setDeviceNameError[] __asm__("s_099381ac");
extern const char addDeviceError[] __asm__("s_099381f8");
extern const char setDefaultDeviceError[] __asm__("s_09938240");
extern const char kickDefaultDeviceError[] __asm__("s_09938290");
extern const char setDeviceTrustError[] __asm__("s_099382e0");
extern const char inquiryModeError[] __asm__("s_0993832c");
extern const char serviceListGetError[] __asm__("s_09938374");
extern const char hwswInfoError[] __asm__("s_099383c0");
extern const char connectionsStatusListError[] __asm__("s_09938408");
extern const char serviceListUpdateError[] __asm__("s_0993845c");
extern const char bluetoothStatusStatus[] __asm__("s_09938504");
extern const char bdAddressStatus[] __asm__("s_09938568");
extern const char deviceListStatus[] __asm__("s_099385b0");
extern const char classOfDeviceStatus[] __asm__("s_0993861c");
extern const char userFriendlyNameStatus[] __asm__("s_09938668");
extern const char accessibleStatus[] __asm__("s_099386b8");
extern const char passkeyRequiredStatus[] __asm__("s_09938700");
extern const char translateStatus[] __asm__("s_09938750");
extern const char serviceRequestStatus[] __asm__("s_09938798");
extern const char securityModeStatus[] __asm__("s_099387e4");
extern const char linkPolicyStatus[] __asm__("s_09938848");
extern const char connectionRoleStatus[] __asm__("s_09938890");
extern const char inquiryModeStatus[] __asm__("s_099388f8");
extern const char hwswInfoStatus[] __asm__("s_0993895c");
extern const char connectionsStatusListStatus[] __asm__("s_099389a4");
extern const char serviceListUpdateStatus[] __asm__("s_09938a40");
extern const char errorAcknowledged[] __asm__("s_0993733c");
extern const char methodTimeout[] __asm__("s_09937380");
extern const char notificationTimeout[] __asm__("s_099373cc");
extern const char internalError[] __asm__("s_09937428");
extern const char unknownReason[] __asm__("s_0993746c");
extern const char unknownResult[] __asm__("s_09937a14");
extern const char unknownError[] __asm__("s_099384b8");
extern const char unknownStatus[] __asm__("s_09938a90");
extern const char invalidParameter[] __asm__("s_09938554");
extern const char listHandlerMissing[] __asm__("s_099385f8");
extern const char illegalSecurityMode[] __asm__("s_09938830");
extern const char illegalConnectionRole[] __asm__("s_099388dc");
extern const char illegalInquiryMode[] __asm__("s_09938944");
extern const char unhandledAntenna[] __asm__("s_0993782c");
extern const char unhandledConnectionMode[] __asm__("s_09938a1c");
extern const char modeUnknown[] __asm__("s_099389f8");
extern const char modeMaster[] __asm__("s_09938a04");
extern const char modeSlave[] __asm__("s_09938a10");
extern const char emptyPin[] __asm__("s_09937d1c");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbFatal(int line, const char *file, const char *text) __asm__("FUN_0807eea8");

void CGBTLogDevListener::onEvent(const CHBLogDevEvent &event)
{
    CHBTrace trace(&traceLogDevListener);
    switch (event.m_reason) {
    case ReasonStatus:
        onStatus(event);
        break;
    case ReasonResult:
        onResult(event);
        break;
    case ReasonError:
        onError(event);
        break;
    case ReasonErrorAcknowledged:
        trace.warning(errorAcknowledged, event.m_function);
        break;
    case ReasonMethodTimeout:
        trace.error(methodTimeout, event.m_function);
        onError(event);
        break;
    case ReasonNotificationTimeout:
        trace.error(notificationTimeout, event.m_functionBlock, event.m_function);
        onError(event);
        break;
    case ReasonServiceAvailable:
        m_client->onServiceAvailable(1);
        m_inquiryRunning = 0;
        break;
    case ReasonServiceLost:
        m_client->onServiceAvailable(0);
        m_inquiryRunning = 0;
        break;
    case ReasonErrorInternal:
        trace.error(internalError, event.m_function);
        onError(event);
        break;
    case 2:
    case 3:
    case 5:
    case 6:
    case 13:
        break;
    default:
        trace.error(unknownReason, event.m_reason, event.m_functionBlock, event.m_function);
        break;
    }
}

void CGBTLogDevListener::onResult(const CHBLogDevEvent &event)
{
    CHBTrace trace(&traceLogDevListener);
    switch (event.m_function) {
    case FunctionInquiry: {
        trace.info(inquiryResult);
        unsigned short devices = m_device->inquiry()->m_count.get();
        m_client->onInquiryFinished(devices);
        m_inquiryRunning = 0;
        break;
    }
    case FunctionRemoveAuthentication:
        trace.info(removeAuthenticationResult);
        m_client->onAuthenticationRemoved(1);
        break;
    case FunctionSetPasskey:
        trace.info(setPasskeyResult);
        m_client->onPasskeySet(1, 2);
        break;
    case FunctionConnectDevice:
        trace.info(connectDeviceResult);
        m_client->onDeviceConnected(1);
        break;
    case FunctionDisconnectDevice:
        trace.info(disconnectDeviceResult);
        m_client->onDeviceDisconnected(1);
        break;
    case FunctionConnectService:
        trace.info(connectServiceResult);
        m_client->onServiceConnected(1, 0);
        break;
    case FunctionDisconnectService:
        trace.info(disconnectServiceResult);
        m_client->onServiceDisconnected(1);
        break;
    case FunctionPairDevice:
        trace.info(pairDeviceResult);
        m_client->onDevicePaired(1);
        break;
    case FunctionServiceResponse:
        trace.info(serviceResponseResult);
        m_client->onServiceResponded(1);
        break;
    case FunctionSetBluetoothEnable:
        trace.info(setBluetoothEnableResult);
        m_client->onBluetoothEnabled(1);
        break;
    case FunctionCheckAntennaStatus: {
        int antenna = 4;
        trace.info(checkAntennaStatusResult);
        switch (m_device->checkAntennaStatus()->m_antenna.get()) {
        case 0:
            antenna = 0;
            break;
        case 1:
            antenna = 1;
            break;
        case 2:
            antenna = 2;
            break;
        case 3:
            antenna = 3;
            break;
        case 255:
            break;
        default:
            hbFatal(505, logDevListenerSource, unhandledAntenna);
            break;
        }
        m_client->onAntennaStatus(1, antenna);
        break;
    }
    case FunctionSetDeviceName:
        trace.info(setDeviceNameResult);
        m_client->onDeviceNameSet(1);
        break;
    case FunctionAddDevice:
        trace.info(addDeviceResult);
        break;
    case FunctionSetDefaultDevice:
        trace.info(setDefaultDeviceResult);
        m_client->onDefaultDeviceSet(1);
        break;
    case FunctionKickDefaultDevice:
        trace.info(kickDefaultDeviceResult);
        m_client->onDefaultDeviceKicked(1);
        break;
    case FunctionSetDeviceTrust:
        trace.info(setDeviceTrustResult);
        m_client->onDeviceTrustSet(1);
        break;
    case FunctionServiceListGet:
        trace.info(serviceListGetResult);
        break;
    default:
        trace.error(unknownResult, event.m_function);
        break;
    }
}

void CGBTLogDevListener::onError(const CHBLogDevEvent &event)
{
    CHBTrace trace(&traceLogDevListener);
    switch (event.m_function) {
    case FunctionBluetoothStatus:
        trace.error(bluetoothStatusError);
        m_client->onBluetoothStatus(0);
        break;
    case FunctionBdAddress:
        trace.error(bdAddressError);
        break;
    case FunctionInquiry:
        trace.error(inquiryError);
        m_client->onInquiryFinished(-1);
        m_inquiryRunning = 0;
        break;
    case FunctionDeviceList:
        trace.error(deviceListError);
        break;
    case FunctionRemoveAuthentication:
        trace.error(removeAuthenticationError);
        m_client->onAuthenticationRemoved(0);
        break;
    case FunctionSetPasskey: {
        unsigned char code = m_device->setPasskey()->errorCode();
        CMostPayload info = m_device->setPasskey()->errorInfo();
        int pairingError = 2;
        const unsigned char *reason = info.data();
        if (code == 32) {
            switch (*reason) {
            case 29:
                pairingError = 0;
                break;
            case 30:
                pairingError = 1;
                break;
            }
        }
        trace.error(setPasskeyError, pairingError);
        m_client->onPasskeySet(0, pairingError);
        break;
    }
    case FunctionClassOfDevice:
        trace.error(classOfDeviceError);
        break;
    case FunctionUserFriendlyName:
        trace.error(userFriendlyNameError);
        break;
    case FunctionPasskeyRequired:
        trace.error(passkeyRequiredError);
        m_client->onPasskeyRequired(CBTDeviceAddress(), 0, emptyPin);
        break;
    case FunctionAccessibleMode:
        trace.error(accessibleModeError);
        break;
    case FunctionTranslate:
        trace.error(translateError);
        break;
    case FunctionConnectDevice:
        trace.error(connectDeviceError);
        m_client->onDeviceConnected(0);
        break;
    case FunctionDisconnectDevice:
        trace.error(disconnectDeviceError);
        m_client->onDeviceDisconnected(0);
        break;
    case FunctionConnectService: {
        trace.error(connectServiceError);
        unsigned char code = m_device->connectService()->errorCode();
        m_client->onServiceConnected(0, code);
        break;
    }
    case FunctionDisconnectService:
        trace.error(disconnectServiceError);
        m_client->onServiceDisconnected(0);
        break;
    case FunctionPairDevice:
        trace.error(pairDeviceError);
        m_client->onDevicePaired(0);
        break;
    case FunctionServiceRequest:
        trace.error(serviceRequestError);
        m_client->onServiceRequested(CBTDeviceAddress(), 0xffff, 0);
        break;
    case FunctionServiceResponse:
        trace.warning(serviceResponseError);
        m_client->onServiceResponded(0);
        break;
    case FunctionCheckAntennaStatus:
        trace.warning(checkAntennaStatusError);
        m_client->onAntennaStatus(0, 4);
        break;
    case FunctionSetBluetoothEnable: {
        unsigned char code = m_device->setBluetoothEnable()->errorCode();
        CMostPayload info = m_device->setBluetoothEnable()->errorInfo();
        const unsigned char *reason = info.data();
        if (code == 32 && *reason == 30) {
            trace.warning(setBluetoothEnableErrorBusy);
            m_client->onBluetoothEnabled(2);
        } else {
            trace.warning(setBluetoothEnableError);
            m_client->onBluetoothEnabled(0);
        }
        break;
    }
    case FunctionSecurityMode:
        trace.warning(securityModeError);
        break;
    case FunctionLinkPolicy:
        trace.warning(linkPolicyError);
        break;
    case FunctionConnectionRole:
        trace.warning(connectionRoleError);
        break;
    case FunctionSetDeviceName:
        trace.warning(setDeviceNameError);
        m_client->onDeviceNameSet(0);
        break;
    case FunctionAddDevice:
        trace.warning(addDeviceError);
        break;
    case FunctionSetDefaultDevice:
        trace.warning(setDefaultDeviceError);
        m_client->onDefaultDeviceSet(0);
        break;
    case FunctionKickDefaultDevice:
        trace.warning(kickDefaultDeviceError);
        m_client->onDefaultDeviceKicked(0);
        break;
    case FunctionSetDeviceTrust:
        trace.warning(setDeviceTrustError);
        m_client->onDeviceTrustSet(0);
        break;
    case FunctionInquiryMode:
        trace.warning(inquiryModeError);
        break;
    case FunctionServiceListGet:
        trace.warning(serviceListGetError);
        break;
    case FunctionHwswInfo:
        trace.warning(hwswInfoError);
        break;
    case FunctionConnectionsStatusList:
        trace.warning(connectionsStatusListError);
        break;
    case FunctionServiceListUpdate:
        trace.error(serviceListUpdateError);
        break;
    default:
        trace.warning(unknownError, event.m_function);
        break;
    }
}

void CGBTLogDevListener::onStatus(const CHBLogDevEvent &event)
{
    CHBTrace trace(&traceLogDevListener);
    switch (event.m_function) {
    case FunctionBluetoothStatus:
        trace.info(bluetoothStatusStatus);
        switch (m_device->bluetoothStatus()->m_status.get()) {
        case 1:
            m_client->onBluetoothStatus(1);
            break;
        case 0:
            m_client->onBluetoothStatus(2);
            break;
        case 2:
            m_client->onBluetoothStatus(0);
            break;
        default:
            trace.error(invalidParameter);
            break;
        }
        break;
    case FunctionBdAddress: {
        CBTDeviceAddress address(m_device->bdAddress()->m_address.get());
        trace.info(bdAddressStatus);
        m_client->onAddress(address);
        break;
    }
    case FunctionDeviceList:
        trace.info(deviceListStatus);
        if (!m_deviceListHandler) {
            hbAssertFailed(169, logDevListenerSource);
            trace.error(listHandlerMissing);
        } else {
            m_deviceListHandler->onDeviceList(m_inquiryRunning);
        }
        break;
    case FunctionClassOfDevice: {
        trace.info(classOfDeviceStatus);
        CBTClassOfDevice deviceClass(m_device->classOfDevice()->m_class.get());
        m_client->onClassOfDevice(deviceClass);
        break;
    }
    case FunctionUserFriendlyName: {
        trace.info(userFriendlyNameStatus);
        const CHBString &name = m_device->userFriendlyName()->m_name.get();
        m_client->onUserFriendlyName(name);
        break;
    }
    case FunctionAccessibleMode:
        trace.info(accessibleStatus);
        switch (m_device->accessibleMode()->m_mode.get()) {
        case 0:
            m_client->onAccessibleMode(0);
            break;
        case 1:
            m_client->onAccessibleMode(1);
            break;
        case 2:
            m_client->onAccessibleMode(2);
            break;
        default:
            trace.error(invalidParameter);
            break;
        }
        break;
    case FunctionPasskeyRequired: {
        trace.info(passkeyRequiredStatus);
        m_device->passkeyRequired()->m_type.get();
        CBTDeviceAddress address(m_device->passkeyRequired()->m_address.get());
        unsigned char type = m_device->passkeyRequired()->m_type.get();
        const CHBString &name = m_device->passkeyRequired()->m_name.get();
        m_client->onPasskeyRequired(address, type, name);
        break;
    }
    case FunctionTranslate:
        trace.info(translateStatus);
        if (!m_deviceListHandler) {
            hbAssertFailed(234, logDevListenerSource);
            trace.error(listHandlerMissing);
        } else {
            m_deviceListHandler->onTranslate();
        }
        break;
    case FunctionServiceRequest: {
        trace.info(serviceRequestStatus);
        CBTDeviceAddress address(m_device->serviceRequest()->m_address.get());
        const CMostPayload &source = m_device->serviceRequest()->m_service.get();
        CMostPayload payload(source);
        unsigned short service = serviceUuid(payload);
        int incoming = m_device->serviceRequest()->m_flags.get(0);
        m_client->onServiceRequested(address, service, incoming);
        break;
    }
    case FunctionSecurityMode:
        trace.info(securityModeStatus);
        switch (m_device->securityMode()->m_mode.get()) {
        case 0:
            m_client->onSecurityMode(0);
            break;
        case 1:
            m_client->onSecurityMode(1);
            break;
        case 2:
            m_client->onSecurityMode(2);
            break;
        case 3:
            m_client->onSecurityMode(3);
            break;
        default:
            trace.error(illegalSecurityMode, m_device->securityMode()->m_mode.get());
            break;
        }
        break;
    case FunctionLinkPolicy: {
        trace.info(linkPolicyStatus);
        CBTLinkPolicy supported;
        CBTLinkPolicy enabled;
        supported.m_roleSwitch = m_device->linkPolicy()->m_supported.get(0);
        supported.m_hold = m_device->linkPolicy()->m_supported.get(1);
        supported.m_sniff = m_device->linkPolicy()->m_supported.get(2);
        supported.m_park = m_device->linkPolicy()->m_supported.get(3);
        enabled.m_roleSwitch = m_device->linkPolicy()->m_enabled.get(0);
        enabled.m_hold = m_device->linkPolicy()->m_enabled.get(1);
        enabled.m_sniff = m_device->linkPolicy()->m_enabled.get(2);
        enabled.m_park = m_device->linkPolicy()->m_enabled.get(3);
        m_client->onLinkPolicy(supported, enabled);
        break;
    }
    case FunctionConnectionRole:
        trace.info(connectionRoleStatus);
        switch (m_device->connectionRole()->m_role.get()) {
        case 0:
            m_client->onConnectionRole(0);
            break;
        case 1:
            m_client->onConnectionRole(1);
            break;
        default:
            trace.error(illegalConnectionRole, m_device->connectionRole()->m_role.get());
            break;
        }
        break;
    case FunctionInquiryMode:
        trace.info(inquiryModeStatus);
        switch (m_device->inquiryMode()->m_mode.get()) {
        case 0:
            m_client->onInquiryMode(0);
            break;
        case 1:
            m_client->onInquiryMode(1);
            break;
        case 2:
            m_client->onInquiryMode(2);
            break;
        default:
            trace.error(illegalInquiryMode, m_device->inquiryMode()->m_mode.get());
            break;
        }
        break;
    case FunctionHwswInfo: {
        trace.info(hwswInfoStatus);
        const CHBString &hardware = m_device->hwswInfo()->m_hardware.get();
        const CHBString &software = m_device->hwswInfo()->m_software.get();
        const CHBString &module = m_device->hwswInfo()->m_module.get();
        m_client->onVersions(hardware, software, module);
        break;
    }
    case FunctionConnectionsStatusList: {
        trace.info(connectionsStatusListStatus);
        CHBString modeName;
        unsigned rows = m_device->connectionsStatusList()->m_rows;
        CBTConnectionStatus status;
        m_connections.clear();
        for (unsigned char row = 0; row < rows; row++) {
            CConnectionsStatusListFunction *list = m_device->connectionsStatusList();
            int mode = list->number(list->m_role, row);
            switch (mode) {
            case 0:
                modeName = modeUnknown;
                status.m_mode = mode;
                break;
            case 1:
                modeName = modeMaster;
                status.m_mode = mode;
                break;
            case 2:
                modeName = modeSlave;
                status.m_mode = mode;
                break;
            default:
                hbFatal(395, logDevListenerSource, unhandledConnectionMode);
                break;
            }
            list = m_device->connectionsStatusList();
            status.m_address = list->payload(list->m_address, row);
            list = m_device->connectionsStatusList();
            status.m_signalStrength = (signed char)list->byte(list->m_signalStrength, row);
            list = m_device->connectionsStatusList();
            status.m_linkQuality = (signed char)list->byte(list->m_linkQuality, row);
            m_connections.append(status);
        }
        m_client->onConnectionStatusList(m_connections);
        break;
    }
    case FunctionServiceListUpdate:
        trace.info(serviceListUpdateStatus);
        if (!m_deviceListHandler) {
            hbAssertFailed(418, logDevListenerSource);
            trace.error(listHandlerMissing);
        } else {
            m_deviceListHandler->onServiceListUpdate();
        }
        break;
    default:
        trace.error(unknownStatus, event.m_function);
        break;
    }
}
