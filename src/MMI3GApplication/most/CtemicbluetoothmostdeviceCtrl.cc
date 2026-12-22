/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN16CtemicMostHandleC1ERK12CMostMessage=0x089ed5cc _ZN16CtemicMostHandleD1Ev=0x089ed728 _ZN11CHBByteListC2Ev=0x08085636 _ZN17CBluetoothAddressC1Ev=0x089d605c _ZN17CBluetoothAddressC1ERKS_=0x089d6094 _ZN17CBluetoothAddressC1ERK12CMostPayload=0x089d6348 _ZN17CBluetoothAddressD1Ev=0x089d6044 _ZN21CBluetoothDeviceClassC1Ev=0x089d5f1c _ZN20CtemicMostDeviceInfoC2Ev=0x089ed5b0 _ZN20CtemicMostDeviceInfoC2EPK12CMostMessage=0x089ed68c _ZTV25CtemicbluetoothDeviceInfo=0x09722e64 _ZN25CtemicbluetoothDeviceInfoC1Ev=0x089d5c40 _ZN25CtemicbluetoothDeviceInfoC1EPK12CMostMessage=0x089d5bdc _Znwj=0x0807e738 _ZN12CMostPayloadC1Ei=0x0807dc60 _ZN27CTemicBTConnectionListEntryC1Ev=0x089d639c _ZN27CTemicBTConnectionListEntryC1ERK17CBluetoothAddressth=0x089d63e0 _ZN27CTemicBTConnectionListEntryD1Ev=0x089d6430 _ZN22CTemicBTConnectionListD1Ev=0x089d664c _ZN13CHBStringListC1Ei=0x0806c468 _ZN13CHBStringListD1Ev=0x0804d4b0 _ZN25CBluetoothServiceInstanceC1Ev=0x089cd4a0 _ZN25CBluetoothServiceInstanceD1Ev=0x089cd4b8 _ZN26CBluetoothServiceInstancesD1Ev=0x089d1e9c _ZN21CBluetoothPendingListD1Ev=0x089d1e44 _ZN12CHBMutexPairD1Ev=0x080847ec _ZN21CBluetoothDeviceClassD1Ev=0x089d5f2e _ZN11CSyncClientD2Ev=0x09031c80 _ZN28CtemicbluetoothserviceClientD2Ev=0x0922de90 _ZN14CMostSubSystemD2Ev=0x089ed970 _ZTV29CtemicbluetoothmostdeviceCtrl=0x0971e140 _ZN29CtemicbluetoothmostdeviceCtrlD1Ev=0x089d21fc _ZN29CtemicbluetoothmostdeviceCtrlD0Ev=0x089d1f0c _ZdlPv=0x0807e414 _ZN17CBluetoothPendingC1Ev=0x089cd4e0 _ZN17CBluetoothPendingD1Ev=0x089cd504 _ZN25CtemicbluetoothDeviceInfoD1Ev=0x089d5ca4 _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN14CMostSubSystemC2EPKc=0x089ed9b4 _ZN23CtemicbluetoothListenerC2Ev=0x089d0848 _ZN28CtemicbluetoothserviceClientC2Ev=0x0922de6c _ZN11CSyncClientC2Ev=0x09031c5c _ZN29CtemicbluetoothmostdeviceCtrlC1EPKc=0x089d2864 _ZN22CTemicBTConnectionListC1Ev=0x089d66a0 _ZN21CBluetoothPendingListC1Ei=0x089d25e4 _ZN26CBluetoothServiceInstancesC1Ev=0x089d0860 _ZN21CBluetoothDeviceClassC1Ei=0x089d5f80 _ZN12CHBMutexPairC1Eii=0x080847d8 _ZN13CHBStringListC1Ev=0x080642b0 _ZN9CHBStringC1ERKS_=0x08078b38 */
#include "CtemicbluetoothmostdeviceCtrl.h"

void *hbMemset(void *p, int value, unsigned size) __asm__("FUN_0804b7cc");
extern const char emptyName[] __asm__("d_0971ebbc");
extern const char responseGetAddress[] __asm__("s_09720488");
extern const char addressValue[] __asm__("s_097204fc");
extern const char addressState[] __asm__("s_09720558");
extern const char addressResult[] __asm__("s_097205bc");
extern const char unknownEvent[] __asm__("s_09720614");
extern const char softwareVersion[] __asm__("s_09720ddc");
extern const char hardwareVersion[] __asm__("d_09720de4");
extern const char diagOpenFailed[] __asm__("s_09721694");
extern const char sendReturns[] __asm__("s_097216d4");
extern const char textTrue[] __asm__("s_09721714");
extern const char textFalse[] __asm__("s_0972171c");
extern const char invalidValueList[] __asm__("s_09721724");
extern const char answerOk[] __asm__("d_09721770");
extern const char answerShortcut[] __asm__("s_09721774");
extern const char answerNotConnected[] __asm__("s_09721780");
extern const char answerCircuitError[] __asm__("s_09721790");
extern const char unknownAnswer[] __asm__("s_097217ac");
extern const char diagExecuteFailed[] __asm__("s_09721800");
extern const char diagCloseFailed[] __asm__("s_0972183c");
extern const char onCommandCalled[] __asm__("s_09722a5c");
extern const char unknownFblock[] __asm__("s_09722af8");
extern const char unknownFunction[] __asm__("s_09722aa8");
extern const char nameless[] __asm__("s_09720f6c");
extern const char syncServiceName[] __asm__("s_09720f78");
extern const char phoneFblock[] __asm__("s_09720f8c");
extern const char phonebookFblock[] __asm__("s_09720f94");
extern const char objectPushFblock[] __asm__("s_09720fa0");
extern const char providerCount[] __asm__("s_09720fac");
extern const char fileName[] __asm__("s_09720f48");
extern const char noProvider[] __asm__("s_097210b4");
extern const char requestingAddress[] __asm__("s_09721020");
int hbStrcmp(const char *a, const char *b) __asm__("FUN_0804bcd4");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void createFblock(const char *name) __asm__("FUN_08085020");

CtemicbluetoothmostdeviceCtrl::CtemicbluetoothmostdeviceCtrl(const char *name)
    : CMostSubSystem(name), m_44(0), m_enabled(0), m_fblock(fblock(1, this, 0)), m_connecting(1), m_disconnecting(1), m_visibility(0), m_deviceClass(0x200408), m_accessibility(1), m_power(0), m_autoConnect(2), m_name(nameless), m_connection(0), m_128(0), m_addressValid(0), m_connectState(0), m_connectInfo(0), m_connectAddress(emptyName), m_connectName(emptyName), m_connectService(emptyName), m_connectInstance(0), m_servicesState(0), m_servicesInfo(0), m_servicesAddress(emptyName), m_enableState(0), m_enableInfo(0), m_mutex(1, 0), m_service(findSyncService(syncServiceName))
{
    CHBTrace trace(&bluetoothTrace);
    CBluetoothPending pending;
    m_connecting.setDefault(pending);
    m_disconnecting.setDefault(pending);
    createFblock(phoneFblock);
    createFblock(phonebookFblock);
    createFblock(objectPushFblock);
    m_address.clear();
    CHBStringList providers;
    CSyncConnection::list(providers);
    trace.info(providerCount, providers.count());
    if (providers.count() != 1)
        hbAssertFailed(5108, fileName);
    if (providers.count()) {
        trace.info(requestingAddress, providers[0].c_str());
        m_connection = CSyncConnection::open(providers[0].c_str());
        m_connection->setClient(this);
    } else {
        CBluetoothAddress none;
        trace.warning(noProvider);
        updateLocalAddress(none);
    }
    m_notify[0] = 0;
    m_notify[1] = 0;
    m_notify[2] = 0;
    m_notify[3] = 0;
    m_notify[4] = 0;
    m_notify[5] = 0;
    m_notify[6] = 0;
    clearDeviceLists();
    m_fblock->bluetoothStatus.registerClient(this);
    m_fblock->bdAddress.registerClient(this);
    m_fblock->inquiry.registerClient(this);
    m_fblock->deviceList.registerClient(this);
    m_fblock->removeAuthentication.registerClient(this);
    m_fblock->setPasskey.registerClient(this);
    m_fblock->classOfDevice.registerClient(this);
    m_fblock->userFriendlyName.registerClient(this);
    m_fblock->passkeyRequired.registerClient(this);
    m_fblock->accessibleMode.registerClient(this);
    m_fblock->connectService.registerClient(this);
    m_fblock->disconnectService.registerClient(this);
    m_fblock->connections.registerClient(this);
    m_fblock->connectDevice.registerClient(this);
    m_fblock->disconnectDevice.registerClient(this);
    m_fblock->serviceRequest.registerClient(this);
    m_fblock->serviceResponse.registerClient(this);
    m_fblock->setBluetoothEnable.registerClient(this);
    m_fblock->securityMode.registerClient(this);
    m_fblock->linkPolicy.registerClient(this);
    m_fblock->connectionRole.registerClient(this);
    m_fblock->setDeviceName.registerClient(this);
    m_fblock->addDevice.registerClient(this);
    m_fblock->setDefaultDevice.registerClient(this);
    m_fblock->kickDefaultDevice.registerClient(this);
    m_fblock->setDeviceTrust.registerClient(this);
    m_fblock->inquiryMode.registerClient(this);
    m_fblock->serviceListGet.registerClient(this);
    m_fblock->hwSwInfo.registerClient(this);
    m_fblock->connectionsStatusList.registerClient(this);
    m_fblock->connectPhoneConnector.registerClient(this);
    m_fblock->disconnectPhoneConnector.registerClient(this);
    m_fblock->checkAntennaStatus.registerClient(this);
}

CtemicbluetoothmostdeviceCtrl::~CtemicbluetoothmostdeviceCtrl()
{
    m_fblock->bluetoothStatus.unregisterClient(this);
    m_fblock->bdAddress.unregisterClient(this);
    m_fblock->inquiry.unregisterClient(this);
    m_fblock->deviceList.unregisterClient(this);
    m_fblock->removeAuthentication.unregisterClient(this);
    m_fblock->setPasskey.unregisterClient(this);
    m_fblock->classOfDevice.unregisterClient(this);
    m_fblock->userFriendlyName.unregisterClient(this);
    m_fblock->passkeyRequired.unregisterClient(this);
    m_fblock->accessibleMode.unregisterClient(this);
    m_fblock->connectService.unregisterClient(this);
    m_fblock->disconnectService.unregisterClient(this);
    m_fblock->connections.unregisterClient(this);
    m_fblock->connectDevice.unregisterClient(this);
    m_fblock->disconnectDevice.unregisterClient(this);
    m_fblock->serviceRequest.unregisterClient(this);
    m_fblock->serviceResponse.unregisterClient(this);
    m_fblock->setBluetoothEnable.unregisterClient(this);
    m_fblock->securityMode.unregisterClient(this);
    m_fblock->linkPolicy.unregisterClient(this);
    m_fblock->connectionRole.unregisterClient(this);
    m_fblock->setDeviceName.unregisterClient(this);
    m_fblock->addDevice.unregisterClient(this);
    m_fblock->setDefaultDevice.unregisterClient(this);
    m_fblock->kickDefaultDevice.unregisterClient(this);
    m_fblock->setDeviceTrust.unregisterClient(this);
    m_fblock->inquiryMode.unregisterClient(this);
    m_fblock->serviceListGet.unregisterClient(this);
    m_fblock->hwSwInfo.unregisterClient(this);
    m_fblock->connectionsStatusList.unregisterClient(this);
    m_fblock->connectPhoneConnector.unregisterClient(this);
    m_fblock->disconnectPhoneConnector.unregisterClient(this);
    m_fblock->checkAntennaStatus.unregisterClient(this);
    if (m_connection)
        m_connection->close();
    m_fblock->unregisterClient(this);
}

void CtemicbluetoothmostdeviceCtrl::processSyncResponse(const CHBSyncEvent &event)
{
    CHBTrace trace(&bluetoothTrace);
    if (event.m_type == (int)0x80000000) {
        trace.info(responseGetAddress);
        CBluetoothAddress address;
        address.clear();
        if (event.m_request == 0x200) {
            CHBString value;
            int status = m_connection->m_status;
            value = m_connection->m_value;
            if (status == 2) {
                trace.info(addressValue, value.c_str());
                address.fromString(value.c_str());
            } else {
                trace.warning(addressState, status);
            }
        } else {
            trace.warning(addressResult, event.m_request);
        }
        updateLocalAddress(address);
    } else {
        trace.info(unknownEvent, event.m_type);
    }
}

void CtemicbluetoothmostdeviceCtrl::initProperties()
{
    CtemicbluetoothPlatform *api = platform();
    if (!api)
        return;
    unsigned char noAddress[6] = { 0 };
    CMostPayload address(sizeof(noAddress));
    address.append(noAddress, sizeof(noAddress));
    CHBString name(emptyName);
    m_notify[0] = 1;
    m_notify[1] = 1;
    m_notify[2] = 1;
    m_notify[3] = 1;
    m_notify[4] = 1;
    m_notify[5] = 1;
    m_notify[6] = 1;
    m_fblock->bdAddress.setAddress(address);
    m_fblock->bdAddress.send();
    m_fblock->userFriendlyName.setName(m_name);
    m_fblock->userFriendlyName.send();
    api->setName(0, m_name);
    m_fblock->classOfDevice.setDeviceClass(m_deviceClass.payload());
    m_fblock->classOfDevice.send();
    api->setDeviceClass(0, m_deviceClass.value());
    m_fblock->passkeyRequired.setRequired(0);
    m_fblock->passkeyRequired.setAddress(address);
    m_fblock->passkeyRequired.setName(name);
    m_fblock->passkeyRequired.send();
    unsigned char noService[16];
    hbMemset(noService, 0, sizeof(noService));
    noService[0] = 0xff;
    noService[1] = 0xff;
    CMostPayload service(sizeof(noService));
    service.append(noService, sizeof(noService));
    m_fblock->serviceRequest.setAddress(address);
    m_fblock->serviceRequest.setRequired(0);
    m_fblock->serviceRequest.setService(service);
    m_fblock->serviceRequest.send();
    unsigned char count;
    CBluetoothFblock *fblock = m_fblock;
    count = fblock->connections.count();
    for (unsigned char i = 0; i < count; i++) {
        m_fblock->connections.setState(i, 0);
        m_fblock->connections.setConnectReason(i, 0);
        m_fblock->connections.setDisconnectReason(i, 0);
        m_fblock->connections.setAddress(i, address);
        m_fblock->connections.setProfile(i, 0);
        m_fblock->connections.setInstance(i, 0);
    }
    m_fblock->connections.clear(0);
    m_fblock->connections.notify(12, -1, -1);
    int visibility;
    visibility = 1;
    if (m_visibility != 1) {
        visibility = 2;
        if (m_visibility != 2) {
            visibility = 0;
            m_visibility = 0;
        }
    }
    m_fblock->accessibleMode.setVisibility(m_visibility);
    m_fblock->accessibleMode.send();
    api->setVisibility(0, visibility);
    int accessibility;
    switch (m_accessibility) {
    case 0:
        accessibility = 0;
        break;
    case 1:
        accessibility = 1;
        break;
    case 3:
        accessibility = 3;
        break;
    default:
        accessibility = 2;
        m_accessibility = 2;
        break;
    }
    m_fblock->securityMode.setAccessibility(m_accessibility);
    m_fblock->securityMode.send();
    api->setAccessibility(0, accessibility);
    CBluetoothDeviceFlags supported;
    CBluetoothDeviceFlags active;
    supported.a = 0;
    supported.b = 0;
    supported.c = 0;
    supported.d = 0;
    active.a = 0;
    active.b = 0;
    active.c = 0;
    active.d = 0;
    m_fblock->linkPolicy.setProfile0(0);
    m_fblock->linkPolicy.setProfile1(0);
    m_fblock->linkPolicy.setProfile2(0);
    m_fblock->linkPolicy.setProfile3(0);
    m_fblock->linkPolicy.setProfile4(0);
    m_fblock->linkPolicy.setProfile5(0);
    m_fblock->linkPolicy.setProfile6(0);
    m_fblock->linkPolicy.setProfile7(0);
    m_fblock->linkPolicy.send();
    api->setProfiles(0, supported, active);
    m_power = 0;
    m_fblock->connectionRole.setPower(0);
    m_fblock->connectionRole.send();
    api->setPower(0, 1);
    m_fblock->inquiryMode.setAutoConnect(m_autoConnect);
    m_fblock->inquiryMode.send();
    m_fblock->hwSwInfo.setSoftware(softwareVersion);
    m_fblock->hwSwInfo.setHardware(hardwareVersion);
    m_fblock->hwSwInfo.setStack(hardwareVersion);
    m_fblock->hwSwInfo.send();
    CBluetoothFblock *block = m_fblock;
    count = block->connectionsStatusList.count();
    for (unsigned char i = 0; i < count; i++) {
        m_fblock->connectionsStatusList.setState(i, 0);
        m_fblock->connectionsStatusList.setAddress(i, address);
        m_fblock->connectionsStatusList.setProfile(i, 0);
        m_fblock->connectionsStatusList.setInstance(i, 0);
    }
    m_fblock->connectionsStatusList.clear(0);
    m_fblock->connectionsStatusList.notify(12, -1, -1);
    api->requestAddress(0);
}

void CtemicbluetoothmostdeviceCtrl::processEvent(const CHBSyncEvent &event)
{
    CHBTrace trace(&bluetoothTrace);
    CHBStringList values(0);
    int state;
    int status;
    switch (event.m_type) {
    case 0x80000000: {
        CtemicbluetoothserviceProxy *service = m_service;
        state = service->m_state.value();
        status = service->m_result.value();
        if (state == 1) {
            m_service->open(static_cast<CtemicbluetoothserviceClient *>(this), 0, values);
        } else if (((state == 0) & (status == 1)) != 0) {
            m_service->execute(static_cast<CtemicbluetoothserviceClient *>(this), values);
        } else {
            trace.error(diagOpenFailed);
            m_fblock->checkAntennaStatus.setOpType(32);
            m_fblock->checkAntennaStatus.setData(31);
            int sent = m_fblock->checkAntennaStatus.send();
            if (sent == 1)
                trace.info(sendReturns, textTrue);
            else
                trace.info(sendReturns, sent ? textTrue : textFalse);
        }
        break;
    }
    case 0x80000001: {
        CtemicbluetoothserviceProxy *service = m_service;
        state = service->m_state.value();
        status = service->m_result.value();
        if (((state == 0) & (status == 1)) != 0) {
            values = m_service->m_values;
            if (values.count() != 1) {
                trace.error(invalidValueList);
                m_fblock->checkAntennaStatus.setOpType(32);
                m_fblock->checkAntennaStatus.setData(31);
            } else {
                CHBString answer(values[0]);
                if (hbStrcmp(answerOk, answer.c_str()) == 0) {
                    m_fblock->checkAntennaStatus.setResult(0);
                } else if (hbStrcmp(answerShortcut, answer.c_str()) == 0) {
                    m_fblock->checkAntennaStatus.setResult(2);
                } else if (hbStrcmp(answerNotConnected, answer.c_str()) == 0) {
                    m_fblock->checkAntennaStatus.setResult(1);
                } else if (hbStrcmp(answerCircuitError, answer.c_str()) == 0) {
                    m_fblock->checkAntennaStatus.setResult(3);
                } else {
                    trace.error(unknownAnswer);
                    m_fblock->checkAntennaStatus.setResult(255);
                }
            }
        } else {
            trace.error(diagExecuteFailed);
            m_fblock->checkAntennaStatus.setOpType(32);
            m_fblock->checkAntennaStatus.setData(31);
        }
        m_service->close(static_cast<CtemicbluetoothserviceClient *>(this));
        break;
    }
    case 0x80000002: {
        CtemicbluetoothserviceProxy *service = m_service;
        state = service->m_state.value();
        status = service->m_result.value();
        if (((state != 0) | (status != 1)) != 0) {
            trace.error(diagCloseFailed);
            m_fblock->checkAntennaStatus.setOpType(32);
            m_fblock->checkAntennaStatus.setData(31);
        }
        m_fblock->checkAntennaStatus.send();
        break;
    }
    }
}

int CtemicbluetoothmostdeviceCtrl::onCommand(CtemicbluetoothPlatform *api, const CMostMessage &msg)
{
    CHBTrace trace(&bluetoothTrace);
    int fblock = msg.m_address >> 8;
    int function = msg.m_functionId;
    trace.info(onCommandCalled, fblock, function);
    if (fblock == 0x54) {
        switch (function) {
        case 0x200:
            processBluetoothStatusCtrl(api, msg);
            break;
        case 0x201:
            processBD_AddressCtrl(api, msg);
            break;
        case 0x210:
            processInquiryCtrl(api, msg);
            break;
        case 0x220:
            processDeviceListCtrl(api, msg);
            break;
        case 0x223:
            processRemoveAuthenticationCtrl(api, msg);
            break;
        case 0x224:
            processSetPasskeyCtrl(api, msg);
            break;
        case 0x401:
            processClassOfDeviceCtrl(api, msg);
            break;
        case 0x402:
            processUserFriendlyNameCtrl(api, msg);
            break;
        case 0x423:
            processPasskeyRequiredCtrl(api, msg);
            break;
        case 0x424:
            processAccessibleModeCtrl(api, msg);
            break;
        case 0x433:
            processConnectServiceCtrl(api, msg);
            break;
        case 0x434:
            processDisconnectServiceCtrl(api, msg);
            break;
        case 0x440:
            processTranslateCtrl(api, msg);
            break;
        case 0x441:
            processConnectDeviceCtrl(api, msg);
            break;
        case 0x442:
            processDisconnectDeviceCtrl(api, msg);
            break;
        case 0x444:
            processServiceRequestCtrl(api, msg);
            break;
        case 0x445:
            processServiceResponseCtrl(api, msg);
            break;
        case 0xc01:
            processSetBluetoothEnableCtrl(api, msg);
            break;
        case 0xc04:
            processSecurityModeCtrl(api, msg);
            break;
        case 0xc05:
            processLinkPolicyCtrl(api, msg);
            break;
        case 0xc06:
            processConnectionRoleCtrl(api, msg);
            break;
        case 0xc07:
            processSetDeviceNameCtrl(api, msg);
            break;
        case 0xc08:
            processAddDeviceCtrl(api, msg);
            break;
        case 0xc09:
            processSetDefaultDeviceCtrl(api, msg);
            break;
        case 0xc0a:
            processKickDefaultDeviceCtrl(api, msg);
            break;
        case 0xc0b:
            processSetDeviceTrustCtrl(api, msg);
            break;
        case 0xc0e:
            processInquiryModeCtrl(api, msg);
            break;
        case 0xc0f:
            processServiceListGetCtrl(api, msg);
            break;
        case 0xc10:
            processHWSWInfoCtrl(api, msg);
            break;
        case 0xc11:
            processConnectionsStatusListCtrl(api, msg);
            break;
        case 0xc12:
            processConnectBTPhoneConnectorCtrl(api, msg);
            break;
        case 0xc13:
            processDisconnectBTPhoneConnectorCtrl(api, msg);
            break;
        case 0xc02:
            processCheckAntennaStatusCtrl(api, msg);
            break;
        default:
            trace.error(unknownFunction, function);
            return 0;
        }
        return 1;
    } else {
        trace.error(unknownFblock, fblock);
        return 0;
    }
}
