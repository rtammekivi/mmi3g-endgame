/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN16CtemicMostHandleC1ERK12CMostMessage=0x089ed5cc _ZN16CtemicMostHandleD1Ev=0x089ed728 _ZN11CHBByteListC2Ev=0x08085636 _ZN17CBluetoothAddressC1Ev=0x089d605c _ZN17CBluetoothAddressC1ERKS_=0x089d6094 _ZN17CBluetoothAddressC1ERK12CMostPayload=0x089d6348 _ZN17CBluetoothAddressD1Ev=0x089d6044 _ZN21CBluetoothDeviceClassC1Ev=0x089d5f1c _ZN20CtemicMostDeviceInfoC2Ev=0x089ed5b0 _ZN20CtemicMostDeviceInfoC2EPK12CMostMessage=0x089ed68c _ZTV25CtemicbluetoothDeviceInfo=0x09722e64 _ZN25CtemicbluetoothDeviceInfoC1Ev=0x089d5c40 _ZN25CtemicbluetoothDeviceInfoC1EPK12CMostMessage=0x089d5bdc _Znwj=0x0807e738 _ZN12CMostPayloadC1Ei=0x0807dc60 _ZN27CTemicBTConnectionListEntryC1Ev=0x089d639c _ZN27CTemicBTConnectionListEntryC1ERK17CBluetoothAddressth=0x089d63e0 _ZN27CTemicBTConnectionListEntryD1Ev=0x089d6430 _ZN22CTemicBTConnectionListD1Ev=0x089d664c _ZN13CHBStringListC1Ei=0x0806c468 _ZN13CHBStringListD1Ev=0x0804d4b0 _ZN25CBluetoothServiceInstanceC1Ev=0x089cd4a0 _ZN25CBluetoothServiceInstanceD1Ev=0x089cd4b8 _ZN26CBluetoothServiceInstancesD1Ev=0x089d1e9c _ZN21CBluetoothPendingListD1Ev=0x089d1e44 _ZN12CHBMutexPairD1Ev=0x080847ec _ZN21CBluetoothDeviceClassD1Ev=0x089d5f2e _ZN11CSyncClientD2Ev=0x09031c80 _ZN28CtemicbluetoothserviceClientD2Ev=0x0922de90 _ZN14CMostSubSystemD2Ev=0x089ed970 _ZTV29CtemicbluetoothmostdeviceCtrl=0x0971e140 _ZN29CtemicbluetoothmostdeviceCtrlD1Ev=0x089d21fc _ZN29CtemicbluetoothmostdeviceCtrlD0Ev=0x089d1f0c _ZdlPv=0x0807e414 _ZN17CBluetoothPendingC1Ev=0x089cd4e0 _ZN17CBluetoothPendingD1Ev=0x089cd504 _ZN25CtemicbluetoothDeviceInfoD1Ev=0x089d5ca4 _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN14CMostSubSystemC2EPKc=0x089ed9b4 _ZN23CtemicbluetoothListenerC2Ev=0x089d0848 _ZN28CtemicbluetoothserviceClientC2Ev=0x0922de6c _ZN11CSyncClientC2Ev=0x09031c5c _ZN29CtemicbluetoothmostdeviceCtrlC1EPKc=0x089d2864 _ZN22CTemicBTConnectionListC1Ev=0x089d66a0 _ZN21CBluetoothPendingListC1Ei=0x089d25e4 _ZN26CBluetoothServiceInstancesC1Ev=0x089d0860 _ZN21CBluetoothDeviceClassC1Ei=0x089d5f80 _ZN12CHBMutexPairC1Eii=0x080847d8 _ZN13CHBStringListC1Ev=0x080642b0 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN21CBluetoothDeviceClassC1ERK12CMostPayload=0x089d5f3c */
#include "CtemicbluetoothmostdeviceCtrl.h"

extern const char bluetoothStatusCtrl[] __asm__("s_0971e630");
extern const char bluetoothStatusReason[] __asm__("s_0971e66c");
extern const char connectionsStatusCtrl[] __asm__("s_0971e6bc");
extern const char connectionsStatusReason[] __asm__("s_0971e700");
extern const char deviceListCtrl[] __asm__("s_0971e758");
extern const char deviceListPosition[] __asm__("s_0971e790");
extern const char deviceListReason[] __asm__("s_0971e7e4");
extern const char addressCtrl[] __asm__("s_0971e834");
extern const char addressReason[] __asm__("s_0971e86c");
extern const char inquiryCtrl[] __asm__("s_0971e8bc");
extern const char inquiryReason[] __asm__("s_0971e8f0");
extern const char removeAuthenticationCtrl[] __asm__("s_0971e93c");
extern const char removeAuthenticationReason[] __asm__("s_0971e980");
extern const char setPasskeyCtrl[] __asm__("s_0971e9d8");
extern const char setPasskeyReason[] __asm__("s_0971ea10");
extern const char classOfDeviceCtrl[] __asm__("s_0971ea60");
extern const char classOfDeviceReason[] __asm__("s_0971ea9c");
extern const char userFriendlyNameCtrl[] __asm__("s_0971eaec");
extern const char userFriendlyNameReason[] __asm__("s_0971eb2c");
extern const char passkeyRequiredCtrl[] __asm__("s_0971eb80");
extern const char emptyName[] __asm__("d_0971ebbc");
extern const char accessibleModeCtrl[] __asm__("s_0971ebc0");
extern const char accessibleModeReason[] __asm__("s_0971ebfc");
extern const char connectDeviceCtrl[] __asm__("s_0971ec50");
extern const char connectDeviceReason[] __asm__("s_0971ec8c");
extern const char disconnectDeviceCtrl[] __asm__("s_0971ecdc");
extern const char disconnectDeviceReason[] __asm__("s_0971ed1c");
extern const char setEnableCtrl[] __asm__("s_0971ed70");
extern const char setEnableReason[] __asm__("s_0971edb0");
extern const char securityModeCtrl[] __asm__("s_0971ee3c");
extern const char securityModeReason[] __asm__("s_0971ee78");
extern const char linkPolicyCtrl[] __asm__("s_0971eec8");
extern const char linkPolicyReason[] __asm__("s_0971ef00");
extern const char connectionRoleCtrl[] __asm__("s_0971ef50");
extern const char connectionRoleReason[] __asm__("s_0971ef8c");
extern const char setDeviceNameCtrl[] __asm__("s_0971efe0");
extern const char setDeviceNameReason[] __asm__("s_0971f01c");
extern const char setDeviceTrustCtrl[] __asm__("s_0971f06c");
extern const char setDeviceTrustReason[] __asm__("s_0971f0a8");
extern const char inquiryModeCtrl[] __asm__("s_0971f0fc");
extern const char inquiryModeReason[] __asm__("s_0971f134");
extern const char serviceListCtrl[] __asm__("s_0971f184");
extern const char serviceListReason[] __asm__("s_0971f1c0");
bool operator==(const CMostPayload &a, const CMostPayload &b) __asm__("FUN_0807d8e4");
inline int operator!=(const CMostPayload &a, const CMostPayload &b) { return (a == b) ^ 1; }

int CtemicbluetoothmostdeviceCtrl::processBluetoothStatusCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(bluetoothStatusCtrl);
    CBluetoothStatusProperty &property = m_fblock->bluetoothStatus;
    int reason = msg.m_opType;
    switch (reason) {
    case 1:
    case 16:
    case 17:
        if (m_enabled == 1)
            property.setState(1);
        else
            property.setState(0);
        property.setReceiver(msg.m_sender);
        property.send();
        break;
    default:
        trace.error(bluetoothStatusReason, reason);
        break;
    }
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::processConnectionsStatusListCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(connectionsStatusCtrl);
    CtemicbluetoothDeviceInfo info(&msg);
    CBluetoothConnectionsStatusListProperty &property = m_fblock->connectionsStatusList;
    int reason = msg.m_opType;
    switch (reason) {
    case 1:
        if (!api->requestRadioStatus(&info)) {
            property.setOpType(32);
            property.setData(31);
            property.setReceiver(msg.m_sender);
            property.send();
        } else {
            property.setPending(0);
        }
        break;
    default:
        trace.error(connectionsStatusReason, reason);
        break;
    }
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::processDeviceListCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg)
{
    int error = 0;
    CHBTrace trace(&bluetoothTrace);
    trace.info(deviceListCtrl);
    CtemicbluetoothDeviceInfo info(&msg);
    int reason = msg.m_opType;
    switch (reason) {
    case 1:
    case 16:
    case 17:
        trace.info(deviceListPosition, msg.m_position, msg.m_c);
        if (!api->requestDeviceList(&info))
            error = 32;
        if (error) {
            m_fblock->deviceList.setOpType(error);
            m_fblock->deviceList.setData(31);
            m_fblock->deviceList.setReceiver(msg.m_sender);
            m_fblock->deviceList.send();
        } else {
            CBluetoothFblock *fblock = m_fblock;
            fblock->deviceList.setPending(0);
        }
        break;
    default:
        trace.error(deviceListReason, reason);
        break;
    }
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::processBD_AddressCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(addressCtrl);
    CtemicbluetoothDeviceInfo info(&msg);
    CBluetoothBdAddressProperty &property = m_fblock->bdAddress;
    int pending = 0;
    int reason = msg.m_opType;
    switch (reason) {
    case 1:
    case 16:
    case 17:
        if (m_enabled == 0) {
            unsigned char address[6] = { 0 };
            CMostPayload payload(sizeof(address));
            payload.append(address, sizeof(address));
            property.setAddress(payload);
            property.setReceiver(msg.m_sender);
            property.send();
        } else if (!api->requestAddress(&info)) {
            property.setOpType(32);
            property.setData(31);
            property.setReceiver(msg.m_sender);
            property.send();
        } else {
            property.setPending(pending);
        }
        break;
    default:
        trace.error(addressReason, reason);
        break;
    }
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::processInquiryCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(inquiryCtrl);
    CtemicbluetoothDeviceInfo info(&msg);
    int pending = 0;
    CBluetoothInquiryProperty &property = m_fblock->inquiry;
    int reason = msg.m_opType;
    switch (reason) {
    case 8: {
        int duration = property.duration();
        int maxResponses = property.maxResponses();
        property.setReceiver(msg.m_sender);
        duration = (short)(duration / 100);
        int mode = 1;
        switch (m_autoConnect) {
        case 0:
            mode = 0;
            break;
        case 1:
            mode = 1;
            break;
        case 2:
            mode = 2;
            break;
        }
        if (!api->startInquiry(&info, mode, duration, maxResponses)) {
            property.setOpType(32);
            property.setData(31);
            property.setReceiver(msg.m_sender);
            property.send();
        } else {
            property.setPending(pending);
        }
        break;
    }
    case 7:
        if (!api->stopInquiry(&info)) {
            property.setOpType(32);
            property.setData(31);
            property.setReceiver(msg.m_sender);
            property.send();
        } else {
            property.setPending(pending);
        }
        break;
    default:
        trace.error(inquiryReason, reason);
        break;
    }
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::processRemoveAuthenticationCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(removeAuthenticationCtrl);
    CtemicbluetoothDeviceInfo info(&msg);
    int error = 0;
    int reason = msg.m_opType;
    switch (reason) {
    case 8: {
        const CMostPayload &payload = m_fblock->removeAuthentication.address();
        CBluetoothAddress address(payload);
        m_fblock->removeAuthentication.setReceiver(msg.m_sender);
        CHBString text = address.toString();
        if (!api->removeAuthentication(&info, text))
            error = 32;
        if (error) {
            m_fblock->removeAuthentication.setOpType(error);
            m_fblock->removeAuthentication.setData(31);
            m_fblock->removeAuthentication.setReceiver(msg.m_sender);
            m_fblock->removeAuthentication.send();
        } else {
            m_fblock->removeAuthentication.setPending(0);
        }
        break;
    }
    default:
        trace.error(removeAuthenticationReason, reason);
        break;
    }
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::processSetPasskeyCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(setPasskeyCtrl);
    CtemicbluetoothDeviceInfo info(&msg);
    CBluetoothSetPasskeyProperty &property = m_fblock->setPasskey;
    int reason = msg.m_opType;
    switch (reason) {
    case 8: {
        CHBString passkey(property.passkey());
        CBluetoothAddress address(property.address());
        int accepted = property.accepted();
        int stored = property.stored();
        property.setReceiver(msg.m_sender);
        CHBString text = address.toString();
        if (!api->setPasskey(&info, passkey, text, accepted, stored)) {
            property.setOpType(32);
            property.setData(31);
            property.send();
        } else {
            property.setPending(0);
        }
        break;
    }
    case 7: {
        CBluetoothAddress address(property.address());
        CHBString text = address.toString();
        if (!api->disconnectDevice(&info, text)) {
            property.setOpType(32);
            property.setData(31);
            property.send();
        } else {
            property.setPending(0);
        }
        break;
    }
    default:
        trace.error(setPasskeyReason, reason);
        break;
    }
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::processClassOfDeviceCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(classOfDeviceCtrl);
    CtemicbluetoothDeviceInfo info(&msg);
    CBluetoothClassOfDeviceProperty &property = m_fblock->classOfDevice;
    int reason = msg.m_opType;
    switch (reason) {
    case 0:
    case 2:
        if (property.deviceClass() != m_deviceClass.payload()) {
            CBluetoothDeviceClass deviceClass(property.deviceClass());
            info.setDeviceClass(deviceClass);
            if (!api->setDeviceClass(&info, deviceClass.value())) {
                property.setOpType(32);
                property.setData(31);
                property.setReceiver(msg.m_sender);
                property.send();
            } else {
                property.setPending(0);
            }
        } else {
            if (msg.m_opType == 2)
                property.setReceiver(msg.m_sender);
            property.send();
        }
        break;
    case 1:
        property.setReceiver(msg.m_sender);
        property.send();
        break;
    default:
        trace.error(classOfDeviceReason, reason);
        break;
    }
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::processUserFriendlyNameCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(userFriendlyNameCtrl);
    CtemicbluetoothDeviceInfo info(&msg);
    int pending = 0;
    CBluetoothUserFriendlyNameProperty &property = m_fblock->userFriendlyName;
    switch (msg.m_opType) {
    case 0:
        if (property.name() != m_name) {
            CHBString name(property.name());
            info.setName(name);
            if (!api->setName(&info, name)) {
                property.setOpType(32);
                property.setData(31);
                property.setReceiver(msg.m_sender);
                property.send();
            } else {
                property.setPending(pending);
            }
        } else {
            property.setPending(pending);
            property.setName(property.name());
            property.send();
        }
        break;
    default:
        trace.error(userFriendlyNameReason, msg.m_opType);
        break;
    }
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::processPasskeyRequiredCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(passkeyRequiredCtrl);
    m_fblock->passkeyRequired.setRequired(0);
    unsigned char address[6] = { 0 };
    CMostPayload payload(sizeof(address));
    payload.append(address, sizeof(address));
    m_fblock->passkeyRequired.setAddress(payload);
    m_fblock->passkeyRequired.setName(emptyName);
    m_fblock->passkeyRequired.send();
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::processAccessibleModeCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(accessibleModeCtrl);
    CtemicbluetoothDeviceInfo info(&msg);
    int value = 0;
    CBluetoothAccessibleModeProperty &property = m_fblock->accessibleMode;
    int reason = msg.m_opType;
    switch (reason) {
    case 0:
        if (property.visibility() != m_visibility) {
            switch (property.visibility()) {
            case 2:
                value = 2;
                break;
            case 1:
                value = 1;
                break;
            case 0:
                value = 0;
                break;
            }
            info.setVisibility(property.visibility());
            if (!api->setVisibility(&info, value)) {
                property.setOpType(32);
                property.setData(31);
                property.setReceiver(msg.m_sender);
                property.send();
            } else {
                property.setPending(0);
            }
        } else {
            property.send();
        }
        break;
    default:
        trace.error(accessibleModeReason, reason);
        break;
    }
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::processConnectDeviceCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(connectDeviceCtrl);
    CtemicbluetoothDeviceInfo info(&msg);
    CBluetoothConnectDeviceProperty &property = m_fblock->connectDevice;
    CBluetoothAddress address(property.address());
    CHBString text = address.toString();
    int reason = msg.m_opType;
    switch (reason) {
    case 8:
        property.setReceiver(msg.m_sender);
        if (!api->connectDevice(&info, text)) {
            property.setOpType(32);
            property.setData(31);
            property.setReceiver(msg.m_sender);
            property.send();
        } else {
            property.setPending(0);
        }
        break;
    default:
        trace.error(connectDeviceReason, reason);
        break;
    }
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::processDisconnectDeviceCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(disconnectDeviceCtrl);
    CtemicbluetoothDeviceInfo info(&msg);
    CBluetoothDisconnectDeviceProperty &property = m_fblock->disconnectDevice;
    CBluetoothAddress address(property.address());
    CHBString text = address.toString();
    int reason = msg.m_opType;
    switch (reason) {
    case 8:
        property.setReceiver(msg.m_sender);
        if (!api->disconnectDevice(&info, text)) {
            property.setOpType(32);
            property.setData(31);
            property.setReceiver(msg.m_sender);
            property.send();
        } else {
            property.setPending(0);
        }
        break;
    default:
        trace.error(disconnectDeviceReason, reason);
        break;
    }
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::processSetBluetoothEnableCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg)
{
    int error = 0;
    CHBTrace trace(&bluetoothTrace);
    trace.info(setEnableCtrl);
    CtemicbluetoothDeviceInfo info(&msg);
    CBluetoothSetEnableProperty &property = m_fblock->setBluetoothEnable;
    int reason = msg.m_opType;
    switch (reason) {
    case 8: {
        property.setReceiver(msg.m_sender);
        int enable = property.enable();
        if (m_address.isEmpty())
            error = 32;
        else if (!setBluetoothEnabled(&info, enable))
            error = 32;
        if (error) {
            property.setOpType(error);
            property.setData(31);
            property.send();
        } else {
            property.setPending(0);
        }
        break;
    }
    default:
        trace.error(setEnableReason, reason);
        break;
    }
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::processSecurityModeCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(securityModeCtrl);
    CtemicbluetoothDeviceInfo info(&msg);
    int value = 1;
    CBluetoothSecurityModeProperty &property = m_fblock->securityMode;
    int reason = msg.m_opType;
    switch (reason) {
    case 0:
        if (property.accessibility() != m_accessibility) {
            switch (property.accessibility()) {
            case 0:
                value = 0;
                break;
            case 1:
                value = 1;
                break;
            case 2:
                value = 2;
                break;
            case 3:
                value = 3;
                break;
            }
            info.setAccessibility(property.accessibility());
            if (!api->setAccessibility(&info, value)) {
                property.setOpType(32);
                property.setData(31);
                property.setReceiver(msg.m_sender);
                property.send();
            } else {
                property.setPending(0);
            }
        } else {
            property.send();
        }
        break;
    default:
        trace.error(securityModeReason, reason);
        break;
    }
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::processLinkPolicyCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(linkPolicyCtrl);
    CtemicbluetoothDeviceInfo info(&msg);
    int error = 0;
    switch (msg.m_opType) {
    case 0: {
        CBluetoothLinkPolicyProperty &property = m_fblock->linkPolicy;
        CBluetoothDeviceFlags supported;
        CBluetoothDeviceFlags active;
        supported.a = property.profile0() == 1;
        supported.b = property.profile1() == 1;
        supported.c = property.profile2() == 1;
        supported.d = property.profile3() == 1;
        active.a = property.profile4() == 1;
        active.b = property.profile5() == 1;
        active.c = property.profile6() == 1;
        active.d = property.profile7() == 1;
        info.setSupported(supported);
        info.setActive(active);
        if (!api->setProfiles(&info, supported, active))
            error = 32;
        if (error) {
            property.setOpType(error);
            property.setData(31);
            property.setReceiver(msg.m_sender);
            property.send();
        } else {
            property.setPending(error);
        }
        break;
    }
    default:
        trace.error(linkPolicyReason, msg.m_opType);
        break;
    }
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::processConnectionRoleCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(connectionRoleCtrl);
    CtemicbluetoothDeviceInfo info(&msg);
    int value = 1;
    CBluetoothConnectionRoleProperty &property = m_fblock->connectionRole;
    int reason = msg.m_opType;
    switch (reason) {
    case 0:
    case 2:
        if (property.power() != m_power) {
            switch (property.power()) {
            case 0:
                value = 1;
                break;
            case 1:
                value = 0;
                break;
            }
            info.setPower(property.power());
            if (!api->setPower(&info, value)) {
                property.setOpType(32);
                property.setData(31);
                property.setReceiver(msg.m_sender);
                property.send();
            } else {
                property.setPending(0);
            }
        } else {
            property.send();
        }
        break;
    default:
        trace.error(connectionRoleReason, reason);
        break;
    }
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::processSetDeviceNameCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg)
{
    int error = 0;
    CHBTrace trace(&bluetoothTrace);
    trace.info(setDeviceNameCtrl);
    CtemicbluetoothDeviceInfo info(&msg);
    int reason = msg.m_opType;
    switch (reason) {
    case 8: {
        CBluetoothAddress address(m_fblock->setDeviceName.address());
        CHBString name(m_fblock->setDeviceName.name());
        m_fblock->setDeviceName.setReceiver(msg.m_sender);
        CHBString text = address.toString();
        if (!api->setDeviceName(&info, text, name))
            error = 32;
        if (error) {
            m_fblock->setDeviceName.setOpType(error);
            m_fblock->setDeviceName.setData(31);
            m_fblock->setDeviceName.setReceiver(msg.m_sender);
            m_fblock->setDeviceName.send();
        } else {
            m_fblock->setDeviceName.setPending(0);
        }
        break;
    }
    default:
        trace.error(setDeviceNameReason, reason);
        break;
    }
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::processSetDeviceTrustCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(setDeviceTrustCtrl);
    CtemicbluetoothDeviceInfo info(&msg);
    int reason = msg.m_opType;
    switch (reason) {
    case 8: {
        CBluetoothAddress address(m_fblock->setDeviceTrust.address());
        int trusted = m_fblock->setDeviceTrust.trusted();
        m_fblock->setDeviceTrust.setReceiver(msg.m_sender);
        CHBString text = address.toString();
        if (!api->setDeviceTrust(&info, text, trusted)) {
            m_fblock->setDeviceTrust.setOpType(32);
            m_fblock->setDeviceTrust.setData(31);
            m_fblock->setDeviceTrust.setReceiver(msg.m_sender);
            m_fblock->setDeviceTrust.send();
        }
        break;
    }
    default:
        trace.error(setDeviceTrustReason, reason);
        break;
    }
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::processInquiryModeCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(inquiryModeCtrl);
    CBluetoothInquiryModeProperty &property = m_fblock->inquiryMode;
    int reason = msg.m_opType;
    switch (reason) {
    case 0:
    case 2:
        m_autoConnect = property.autoConnect();
        property.setAutoConnect(m_autoConnect);
        property.send();
        break;
    default:
        trace.error(inquiryModeReason, reason);
        break;
    }
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::processServiceListGetCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(serviceListCtrl);
    CtemicbluetoothDeviceInfo info(&msg);
    int reason = msg.m_opType;
    switch (reason) {
    case 8: {
        CBluetoothAddress address(m_fblock->serviceListGet.address());
        CHBString text = address.toString();
        if (!requestServices(&info, text)) {
            m_fblock->serviceListGet.setOpType(32);
            m_fblock->serviceListGet.setData(31);
            m_fblock->serviceListGet.setReceiver(msg.m_sender);
            m_fblock->serviceListGet.send();
        }
        break;
    }
    default:
        trace.error(serviceListReason, reason);
        break;
    }
    return 0;
}
