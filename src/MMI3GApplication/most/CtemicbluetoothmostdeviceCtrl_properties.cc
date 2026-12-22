/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN16CtemicMostHandleC1ERK12CMostMessage=0x089ed5cc _ZN16CtemicMostHandleD1Ev=0x089ed728 _ZN11CHBByteListC2Ev=0x08085636 _ZN17CBluetoothAddressC1Ev=0x089d605c _ZN17CBluetoothAddressC1ERKS_=0x089d6094 _ZN17CBluetoothAddressC1ERK12CMostPayload=0x089d6348 _ZN17CBluetoothAddressD1Ev=0x089d6044 _ZN21CBluetoothDeviceClassC1Ev=0x089d5f1c _ZN20CtemicMostDeviceInfoC2Ev=0x089ed5b0 _ZN20CtemicMostDeviceInfoC2EPK12CMostMessage=0x089ed68c _ZTV25CtemicbluetoothDeviceInfo=0x09722e64 _ZN25CtemicbluetoothDeviceInfoC1Ev=0x089d5c40 _ZN25CtemicbluetoothDeviceInfoC1EPK12CMostMessage=0x089d5bdc _Znwj=0x0807e738 _ZN12CMostPayloadC1Ei=0x0807dc60 _ZN27CTemicBTConnectionListEntryC1Ev=0x089d639c _ZN27CTemicBTConnectionListEntryC1ERK17CBluetoothAddressth=0x089d63e0 _ZN27CTemicBTConnectionListEntryD1Ev=0x089d6430 _ZN22CTemicBTConnectionListD1Ev=0x089d664c _ZN13CHBStringListC1Ei=0x0806c468 _ZN13CHBStringListD1Ev=0x0804d4b0 _ZN25CBluetoothServiceInstanceC1Ev=0x089cd4a0 _ZN25CBluetoothServiceInstanceD1Ev=0x089cd4b8 _ZN26CBluetoothServiceInstancesD1Ev=0x089d1e9c _ZN21CBluetoothPendingListD1Ev=0x089d1e44 _ZN12CHBMutexPairD1Ev=0x080847ec _ZN21CBluetoothDeviceClassD1Ev=0x089d5f2e _ZN11CSyncClientD2Ev=0x09031c80 _ZN28CtemicbluetoothserviceClientD2Ev=0x0922de90 _ZN14CMostSubSystemD2Ev=0x089ed970 _ZTV29CtemicbluetoothmostdeviceCtrl=0x0971e140 _ZN29CtemicbluetoothmostdeviceCtrlD1Ev=0x089d21fc _ZN29CtemicbluetoothmostdeviceCtrlD0Ev=0x089d1f0c _ZdlPv=0x0807e414 _ZN17CBluetoothPendingC1Ev=0x089cd4e0 _ZN17CBluetoothPendingD1Ev=0x089cd504 _ZN25CtemicbluetoothDeviceInfoD1Ev=0x089d5ca4 _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN14CMostSubSystemC2EPKc=0x089ed9b4 _ZN23CtemicbluetoothListenerC2Ev=0x089d0848 _ZN28CtemicbluetoothserviceClientC2Ev=0x0922de6c _ZN11CSyncClientC2Ev=0x09031c5c _ZN29CtemicbluetoothmostdeviceCtrlC1EPKc=0x089d2864 _ZN22CTemicBTConnectionListC1Ev=0x089d66a0 _ZN21CBluetoothPendingListC1Ei=0x089d25e4 _ZN26CBluetoothServiceInstancesC1Ev=0x089d0860 _ZN21CBluetoothDeviceClassC1Ei=0x089d5f80 _ZN12CHBMutexPairC1Eii=0x080847d8 _ZN13CHBStringListC1Ev=0x080642b0 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN21CBluetoothDeviceClassC1ERK12CMostPayload=0x089d5f3c */
#include "CtemicbluetoothmostdeviceCtrl.h"

extern const char respClose[] __asm__("s_0971f214");
extern const char respAddress[] __asm__("s_0971f260");
extern const char respDeviceSearch[] __asm__("s_0971f2c4");
extern const char respDeviceList[] __asm__("s_0971f49c");
extern const char respRemoveAuthentication[] __asm__("s_0971f514");
extern const char initProgress[] __asm__("s_0971f5c0");
extern const char initDone[] __asm__("s_0971f650");
extern const char respName[] __asm__("s_0971f6b0");
extern const char respClass[] __asm__("s_0971f708");
extern const char respAccessibility[] __asm__("s_0971f75c");
extern const char respSecurityMode[] __asm__("s_0971f7b0");
extern const char respLinkPolicy[] __asm__("s_0971f804");
extern const char respConnectionRole[] __asm__("s_0971f854");
extern const char respDeviceTrust[] __asm__("s_0971f8a8");
extern const char respDeviceName[] __asm__("s_0971f8fc");
extern const char respServiceList[] __asm__("s_0971fc4c");
extern const char respRadioStatus[] __asm__("s_0971fcf4");
extern const char invalidRole[] __asm__("s_0971fd7c");
extern const char respDeviceConnect[] __asm__("s_0971fdcc");

static inline CtemicbluetoothDeviceInfo *deviceInfo(CHBDeviceInfoData *info)
{
    return info ? (CtemicbluetoothDeviceInfo *)info->data() : 0;
}

int CtemicbluetoothmostdeviceCtrl::RespClose(int result, CHBDeviceInfoData *info)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(respClose, result, info);
    const CMostMessage *msg = messageOf(info);
    if (result == 0) {
        m_fblock->setBluetoothEnable.setEnabled(0);
        if (msg)
            m_fblock->setBluetoothEnable.setReceiver(msg->m_sender);
        m_fblock->setBluetoothEnable.send();
        m_fblock->bluetoothStatus.setState(0);
        if (msg)
            m_fblock->bluetoothStatus.setReceiver(msg->m_sender);
        m_fblock->bluetoothStatus.send();
        m_enabled = 0;
    }
    finishClose();
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::RespBD_Address(int result, const CHBString &address, CHBDeviceInfoData *info)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(respAddress, result, address.c_str(), info);
    const CMostMessage *msg = messageOf(info);
    if (result == 0) {
        CBluetoothAddress device;
        device.fromString(address.c_str());
        m_fblock->bdAddress.setPending(0);
        m_fblock->bdAddress.setAddress(device.payload());
        if (msg)
            m_fblock->bdAddress.setReceiver(msg->m_sender);
        m_fblock->bdAddress.send();
    } else {
        m_fblock->bdAddress.setOpType(32);
        m_fblock->bdAddress.setData(31);
        if (msg)
            m_fblock->bdAddress.setReceiver(msg->m_sender);
        m_fblock->bdAddress.send();
    }
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::RespDeviceSearch(int result, int count, CHBDeviceInfoData *info)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(respDeviceSearch, result, count, info);
    const CMostMessage *msg = messageOf(info);
    if (result == 0) {
        m_fblock->inquiry.setPending(0);
        m_fblock->inquiry.setResultCount(count);
        if (msg)
            m_fblock->inquiry.setReceiver(msg->m_sender);
        m_fblock->inquiry.send();
    } else {
        m_fblock->inquiry.setOpType(32);
        m_fblock->inquiry.setData(31);
        if (msg)
            m_fblock->inquiry.setReceiver(msg->m_sender);
        m_fblock->inquiry.send();
    }
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::RespDeviceList(int result, const CBluetoothDeviceRecord *devices, int count, CHBDeviceInfoData *info)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(respDeviceList, result, devices, count, info);
    const CMostMessage *msg = messageOf(info);
    int field = -1;
    int index = -1;
    int receiver = -1;
    if (msg) {
        if (msg->m_opType != 17) {
            field = msg->m_position;
            index = msg->m_c;
        }
        receiver = msg->m_sender;
    }
    UpdateDeviceList(result, field, index, receiver, devices, count);
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::RespRemoveAuthentication(int result, CHBDeviceInfoData *info)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(respRemoveAuthentication, result, info);
    const CMostMessage *msg = messageOf(info);
    if (result == 0) {
        m_fblock->removeAuthentication.setPending(0);
        if (msg)
            m_fblock->removeAuthentication.setReceiver(msg->m_sender);
        m_fblock->removeAuthentication.send();
    } else {
        m_fblock->removeAuthentication.setOpType(32);
        m_fblock->removeAuthentication.setData(31);
        if (msg)
            m_fblock->removeAuthentication.setReceiver(msg->m_sender);
        m_fblock->removeAuthentication.send();
    }
    return 0;
}

void CtemicbluetoothmostdeviceCtrl::checkInitDeviceProperties()
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(initProgress, m_notify[6], m_notify[0], m_notify[1], m_notify[2], m_notify[3], m_notify[4], m_notify[5]);
    if (m_notify[6] && !m_notify[0] && !m_notify[1] && !m_notify[2] && !m_notify[3] && !m_notify[4] && !m_notify[5]) {
        trace.info(initDone);
        m_notify[6] = 0;
        m_fblock->bluetoothStatus.setState(1);
        m_fblock->bluetoothStatus.send();
        m_fblock->setBluetoothEnable.setEnabled(1);
        m_fblock->setBluetoothEnable.send();
        m_enabled = 1;
    }
}

int CtemicbluetoothmostdeviceCtrl::RespUserFriendlyName(int result, CHBDeviceInfoData *info)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(respName, result, info);
    const CMostMessage *msg = messageOf(info);
    CtemicbluetoothDeviceInfo *data = deviceInfo(info);
    if (result == 0) {
        if (data) {
            m_fblock->userFriendlyName.setPending(0);
            data->getName(m_name);
            m_fblock->userFriendlyName.setName(m_name);
            m_fblock->userFriendlyName.send();
        }
    } else {
        m_fblock->userFriendlyName.setOpType(32);
        m_fblock->userFriendlyName.setData(31);
        if (msg)
            m_fblock->userFriendlyName.setReceiver(msg->m_sender);
        m_fblock->userFriendlyName.send();
    }
    m_notify[0] = 0;
    checkInitDeviceProperties();
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::RespClassofDevice(int result, CHBDeviceInfoData *info)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(respClass, result, info);
    const CMostMessage *msg = messageOf(info);
    CtemicbluetoothDeviceInfo *data = deviceInfo(info);
    if (result == 0) {
        if (data) {
            CBluetoothDeviceClass deviceClass;
            data->getDeviceClass(deviceClass);
            m_deviceClass = deviceClass;
            m_fblock->classOfDevice.setPending(0);
            m_fblock->classOfDevice.setDeviceClass(deviceClass.payload());
            m_fblock->classOfDevice.send();
        }
    } else {
        m_fblock->classOfDevice.setOpType(32);
        m_fblock->classOfDevice.setData(31);
        if (msg)
            m_fblock->classOfDevice.setReceiver(msg->m_sender);
        m_fblock->classOfDevice.send();
    }
    m_notify[1] = 0;
    checkInitDeviceProperties();
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::RespAccessibility(int result, CHBDeviceInfoData *info)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(respAccessibility, result, info);
    const CMostMessage *msg = messageOf(info);
    CBluetoothAccessibleModeProperty &property = m_fblock->accessibleMode;
    CtemicbluetoothDeviceInfo *data = deviceInfo(info);
    if (result == 0) {
        if (data) {
            property.setPending(0);
            m_visibility = data->visibility();
            property.setVisibility(m_visibility);
            property.send();
        }
    } else {
        property.setOpType(32);
        property.setData(31);
        if (msg)
            property.setReceiver(msg->m_sender);
        property.send();
    }
    m_notify[2] = 0;
    checkInitDeviceProperties();
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::RespSecurityMode(int result, CHBDeviceInfoData *info)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(respSecurityMode, result, info);
    const CMostMessage *msg = messageOf(info);
    CBluetoothSecurityModeProperty &property = m_fblock->securityMode;
    CtemicbluetoothDeviceInfo *data = deviceInfo(info);
    if (result == 0) {
        if (data) {
            m_accessibility = data->accessibility();
            property.setPending(0);
            property.setAccessibility(m_accessibility);
            property.send();
        }
    } else {
        property.setOpType(32);
        property.setData(31);
        if (msg)
            property.setReceiver(msg->m_sender);
        property.send();
    }
    m_notify[3] = 0;
    checkInitDeviceProperties();
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::RespLinkPolicy(int result, CHBDeviceInfoData *info)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(respLinkPolicy, result, info);
    const CMostMessage *msg = messageOf(info);
    CBluetoothLinkPolicyProperty &property = m_fblock->linkPolicy;
    CtemicbluetoothDeviceInfo *data = deviceInfo(info);
    if (result == 0) {
        property.setPending(0);
        if (data) {
            CBluetoothDeviceFlags supported = data->supported();
            if (supported.a)
                property.setProfile0(1);
            else
                property.setProfile0(0);
            if (supported.b)
                property.setProfile1(1);
            else
                property.setProfile1(0);
            if (supported.c)
                property.setProfile2(1);
            else
                property.setProfile2(0);
            if (supported.d)
                property.setProfile3(1);
            else
                property.setProfile3(0);
            CBluetoothDeviceFlags active = data->active();
            if (active.a)
                property.setProfile4(1);
            else
                property.setProfile4(0);
            if (active.b)
                property.setProfile5(1);
            else
                property.setProfile5(0);
            if (active.c)
                property.setProfile6(1);
            else
                property.setProfile6(0);
            if (active.d)
                property.setProfile7(1);
            else
                property.setProfile7(0);
        }
        if (msg)
            property.setReceiver(msg->m_sender);
        property.send();
    } else {
        property.setOpType(32);
        property.setData(31);
        if (msg)
            property.setReceiver(msg->m_sender);
        property.send();
    }
    m_notify[4] = 0;
    checkInitDeviceProperties();
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::RespConnectionRole(int result, CHBDeviceInfoData *info)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(respConnectionRole, result, info);
    const CMostMessage *msg = messageOf(info);
    CBluetoothConnectionRoleProperty &property = m_fblock->connectionRole;
    CtemicbluetoothDeviceInfo *data = deviceInfo(info);
    if (result == 0) {
        if (data) {
            m_power = data->power();
            property.setPending(0);
            property.setPower(m_power);
            property.send();
        }
    } else {
        property.setOpType(32);
        property.setData(31);
        if (msg)
            property.setReceiver(msg->m_sender);
        property.send();
    }
    m_notify[5] = 0;
    checkInitDeviceProperties();
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::RespDeviceTrust(int result, CHBDeviceInfoData *info)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(respDeviceTrust, result, info);
    const CMostMessage *msg = messageOf(info);
    if (result == 0) {
        if (msg)
            m_fblock->setDeviceTrust.setReceiver(msg->m_sender);
        m_fblock->setDeviceTrust.setPending(0);
        m_fblock->setDeviceTrust.send();
    } else {
        m_fblock->setDeviceTrust.setOpType(32);
        m_fblock->setDeviceTrust.setData(31);
        if (msg)
            m_fblock->setDeviceTrust.setReceiver(msg->m_sender);
        m_fblock->setDeviceTrust.send();
    }
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::RespDeviceName(int result, CHBDeviceInfoData *info)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(respDeviceName, result, info);
    const CMostMessage *msg = messageOf(info);
    if (result == 0) {
        m_fblock->setDeviceName.setPending(0);
        if (msg)
            m_fblock->setDeviceName.setReceiver(msg->m_sender);
        m_fblock->setDeviceName.send();
    } else {
        m_fblock->setDeviceName.setOpType(32);
        m_fblock->setDeviceName.setData(31);
        if (msg)
            m_fblock->setDeviceName.setReceiver(msg->m_sender);
        m_fblock->setDeviceName.send();
    }
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::RespServiceListGet(int result, const CBluetoothProfileEntry *profiles, unsigned profileCount, const char *const *services, unsigned serviceCount, CHBDeviceInfoData *info)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(respServiceList, result, profiles, profileCount, services, serviceCount, info);
    const CMostMessage *msg = messageOf(info);
    if (result == 0) {
        CMostPayload payload(60);
        createServiceListStream(payload, profiles, profileCount, services, serviceCount);
        CBluetoothAddress address(m_fblock->serviceListGet.address());
        m_fblock->serviceListGet.setPending(0);
        m_fblock->serviceListGet.setAddress(address.payload());
        m_fblock->serviceListGet.setServices(payload);
        if (msg)
            m_fblock->serviceListGet.setReceiver(msg->m_sender);
        m_fblock->serviceListGet.send();
    } else {
        m_fblock->serviceListGet.setOpType(32);
        m_fblock->serviceListGet.setData(31);
        if (msg)
            m_fblock->serviceListGet.setReceiver(msg->m_sender);
        m_fblock->serviceListGet.send();
    }
    finishServiceRequest();
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::RespRadioStatusGet(int result, const CBluetoothRadioStatus *status, int count, CHBDeviceInfoData *info)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(respRadioStatus, result, status, count, info);
    const CMostMessage *msg = messageOf(info);
    CBluetoothConnectionsStatusListProperty &property = m_fblock->connectionsStatusList;
    if (msg)
        property.setReceiver(msg->m_sender);
    if (result == 0) {
        property.setPending(0);
        for (int i = 0; i < count; i++) {
            if (status) {
                int state;
                int role = status[i].m_role;
                switch (role) {
                case 0:
                    state = 0;
                    break;
                case 1:
                    state = 1;
                    break;
                case 2:
                    state = 2;
                    break;
                default:
                    trace.warning(invalidRole, role);
                    state = 0;
                    break;
                }
                property.setState(i, state);
                CBluetoothAddress address;
                address.fromString(status[i].m_address);
                property.setAddress(i, address.payload());
                property.setProfile(i, status[i].m_profile);
                property.setInstance(i, status[i].m_instance);
            }
        }
        property.clear(count);
    } else {
        property.setOpType(32);
        property.setData(31);
    }
    property.send();
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::RespDeviceConnect(int result, CHBDeviceInfoData *info)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(respDeviceConnect, result, info);
    if (result == 0) {
        m_fblock->connectDevice.setPending(0);
        m_fblock->connectDevice.send();
    } else {
        m_fblock->connectDevice.setOpType(32);
        m_fblock->connectDevice.setData(31);
        m_fblock->connectDevice.send();
    }
    return 0;
}
