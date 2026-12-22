/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN16CtemicMostHandleC1ERK12CMostMessage=0x089ed5cc _ZN16CtemicMostHandleD1Ev=0x089ed728 _ZN11CHBByteListC2Ev=0x08085636 _ZN17CBluetoothAddressC1Ev=0x089d605c _ZN17CBluetoothAddressC1ERKS_=0x089d6094 _ZN17CBluetoothAddressC1ERK12CMostPayload=0x089d6348 _ZN17CBluetoothAddressD1Ev=0x089d6044 _ZN21CBluetoothDeviceClassC1Ev=0x089d5f1c _ZN20CtemicMostDeviceInfoC2Ev=0x089ed5b0 _ZN20CtemicMostDeviceInfoC2EPK12CMostMessage=0x089ed68c _ZTV25CtemicbluetoothDeviceInfo=0x09722e64 _ZN25CtemicbluetoothDeviceInfoC1Ev=0x089d5c40 _ZN25CtemicbluetoothDeviceInfoC1EPK12CMostMessage=0x089d5bdc _Znwj=0x0807e738 _ZN12CMostPayloadC1Ei=0x0807dc60 _ZN27CTemicBTConnectionListEntryC1Ev=0x089d639c _ZN27CTemicBTConnectionListEntryC1ERK17CBluetoothAddressth=0x089d63e0 _ZN27CTemicBTConnectionListEntryD1Ev=0x089d6430 _ZN22CTemicBTConnectionListD1Ev=0x089d664c _ZN13CHBStringListC1Ei=0x0806c468 _ZN13CHBStringListD1Ev=0x0804d4b0 _ZN25CBluetoothServiceInstanceC1Ev=0x089cd4a0 _ZN25CBluetoothServiceInstanceD1Ev=0x089cd4b8 _ZN26CBluetoothServiceInstancesD1Ev=0x089d1e9c _ZN21CBluetoothPendingListD1Ev=0x089d1e44 _ZN12CHBMutexPairD1Ev=0x080847ec _ZN21CBluetoothDeviceClassD1Ev=0x089d5f2e _ZN11CSyncClientD2Ev=0x09031c80 _ZN28CtemicbluetoothserviceClientD2Ev=0x0922de90 _ZN14CMostSubSystemD2Ev=0x089ed970 _ZTV29CtemicbluetoothmostdeviceCtrl=0x0971e140 _ZN29CtemicbluetoothmostdeviceCtrlD1Ev=0x089d21fc _ZN29CtemicbluetoothmostdeviceCtrlD0Ev=0x089d1f0c _ZdlPv=0x0807e414 _ZN17CBluetoothPendingC1Ev=0x089cd4e0 _ZN17CBluetoothPendingD1Ev=0x089cd504 _ZN25CtemicbluetoothDeviceInfoD1Ev=0x089d5ca4 _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN14CMostSubSystemC2EPKc=0x089ed9b4 _ZN23CtemicbluetoothListenerC2Ev=0x089d0848 _ZN28CtemicbluetoothserviceClientC2Ev=0x0922de6c _ZN11CSyncClientC2Ev=0x09031c5c _ZN29CtemicbluetoothmostdeviceCtrlC1EPKc=0x089d2864 _ZN22CTemicBTConnectionListC1Ev=0x089d66a0 _ZN21CBluetoothPendingListC1Ei=0x089d25e4 _ZN26CBluetoothServiceInstancesC1Ev=0x089d0860 _ZN21CBluetoothDeviceClassC1Ei=0x089d5f80 _ZN12CHBMutexPairC1Eii=0x080847d8 _ZN13CHBStringListC1Ev=0x080642b0 _ZN9CHBStringC1ERKS_=0x08078b38 */
#include "CtemicbluetoothmostdeviceCtrl.h"

void *hbMemset(void *p, int value, unsigned size) __asm__("FUN_0804b7cc");
extern const char evntDeviceListChanged[] __asm__("s_0971fef8");
extern const char evntServiceConnect[] __asm__("s_0971fe78");
extern const char evntPasskeyRequired[] __asm__("s_0971ff78");
extern const char evntPairingComplete[] __asm__("s_0971ffe0");
extern const char evntPairingError[] __asm__("s_09720048");
extern const char emptyName[] __asm__("d_0971ebbc");
extern const char evntServiceListChanged[] __asm__("s_097200b8");
extern const char evntSendData[] __asm__("s_09720674");
extern const char sendDataInstance[] __asm__("s_097206e4");
extern const char evntServiceState[] __asm__("s_09720ad8");
extern const char serviceDisconnected[] __asm__("s_09720c00");
extern const char serviceConnecting[] __asm__("s_09720b68");
extern const char serviceConnected[] __asm__("s_09720bb4");
extern const char serviceUnknown[] __asm__("s_09720c54");
extern const char evntServiceRequest[] __asm__("s_09722b50");
extern const char serviceNotHandled[] __asm__("s_09722be0");
void *hbMemcpy(void *d, const void *s, unsigned n) __asm__("FUN_08049910");
int hbStrcmp(const char *a, const char *b) __asm__("FUN_0804bcd4");

struct CBluetoothServiceName {
    const char *m_name;
    const char *m_service;
    const char *m_profile;
    const char *m_group;
    unsigned char m_uuid[4];
};

extern const CBluetoothServiceName serviceNames[] __asm__("d_09722cac");

int CtemicbluetoothmostdeviceCtrl::EvntServiceConnect(int result, const CHBString &instance, const CHBString &address, const CHBString &service, CHBDeviceInfoData *info)
{
    {
        CHBTrace trace(&bluetoothTrace);
        trace.info(evntServiceConnect, result, instance.c_str(), address.c_str(), service.c_str(), info);
    }
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::EvntPasskeyRequired(int result, const CHBString &address, const CHBString &name, CHBDeviceInfoData *info)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(evntPasskeyRequired, result, address.c_str(), info);
    const CMostMessage *msg = messageOf(info);
    CBluetoothAddress device;
    device.fromString(address.c_str());
    m_fblock->passkeyRequired.setRequired(1);
    m_fblock->passkeyRequired.setAddress(device.payload());
    m_fblock->passkeyRequired.setName(name);
    if (msg)
        m_fblock->passkeyRequired.setReceiver(msg->m_sender);
    m_fblock->passkeyRequired.send();
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::EvntPairingComplete(int result, const CHBString &address, CHBDeviceInfoData *info)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(evntPairingComplete, result, address.c_str(), info);
    CBluetoothAddress device;
    CHBString name(emptyName);
    device.fromString(address.c_str());
    m_fblock->passkeyRequired.setRequired(0);
    m_fblock->passkeyRequired.setAddress(device.payload());
    m_fblock->passkeyRequired.setName(name);
    m_fblock->passkeyRequired.send();
    m_fblock->setPasskey.setPending(0);
    m_fblock->setPasskey.send();
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::EvntPairingError(int result, const CHBString &address, int reason, CHBDeviceInfoData *info)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(evntPairingError, result, address.c_str(), reason, info);
    CBluetoothAddress device;
    CHBString name(emptyName);
    device.fromString(address.c_str());
    m_fblock->passkeyRequired.setRequired(0);
    m_fblock->passkeyRequired.setAddress(device.payload());
    m_fblock->passkeyRequired.setName(name);
    m_fblock->passkeyRequired.send();
    int error = pairingError(result, reason);
    m_fblock->setPasskey.setOpType(32);
    m_fblock->setPasskey.setData(error);
    m_fblock->setPasskey.send();
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::EvntServiceListChanged(int result, const CHBString &address, const CBluetoothProfileEntry *profiles, unsigned profileCount, const char *const *services, unsigned serviceCount, CHBDeviceInfoData *info)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(evntServiceListChanged, result, address.c_str(), info);
    if (result == 0) {
        const CMostMessage *msg = messageOf(info);
        CBluetoothAddress device;
        CMostPayload payload(60);
        createServiceListStream(payload, profiles, profileCount, services, serviceCount);
        device.fromString(address.c_str());
        m_fblock->serviceList.setPending(0);
        m_fblock->serviceList.setAddress(device.payload());
        m_fblock->serviceList.setServices(payload);
        if (msg)
            m_fblock->serviceList.setReceiver(msg->m_sender);
        m_fblock->serviceList.send();
        return 0;
    }
    return 1;
}

int CtemicbluetoothmostdeviceCtrl::EvntSendData(int result, const CBluetoothSendData *data, unsigned length, int info)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(evntSendData, result, data, length, info);
    if (data) {
        for (unsigned i = 0; i < length; i++) {
            unsigned char profile = data[i].m_profile;
            unsigned short instance = (profile << 8) + data[i].m_instance;
            trace.info(sendDataInstance, instance, data[i].m_name);
            setInstanceName(instance, data[i].m_name, 0);
        }
    }
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::EvntServiceState(int result, const CHBString &name, const CHBString &address, const CHBString &service, int state, int info)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(evntServiceState, result, name.c_str(), address.c_str(), service.c_str(), state, info);
    CBluetoothAddress device;
    device.fromString(address.c_str());
    switch (state) {
    case 2:
        setConnectionState(device, name, service, 2);
        trace.info(serviceConnecting);
        break;
    case 3:
        setConnectionState(device, name, service, 3);
        trace.info(serviceConnected);
        break;
    case 0:
    case 1:
    case 4:
        trace.info(serviceDisconnected);
        setConnectionState(device, name, service, 0);
        break;
    default:
        trace.warning(serviceUnknown);
        setConnectionState(device, name, service, 0);
        break;
    }
    sendConnections();
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::EvntServiceRequest(int result, const CHBString &name, const CHBString &address, const CHBString &service, int state, CHBDeviceInfoData *info)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(evntServiceRequest, result, name.c_str(), address.c_str(), service.c_str(), state, info);
    const CMostMessage *msg = messageOf(info);
    CBluetoothServiceRequestProperty &property = m_fblock->serviceRequest;
    CBluetoothAddress device;
    device.fromString(address.c_str());
    property.setAddress(device.payload());
    if (state == 0)
        property.setRequired(1);
    else
        property.setRequired(0);
    unsigned i;
    for (i = 0; i < 22; i++) {
        if (serviceNames[i].m_service && hbStrcmp(service.c_str(), serviceNames[i].m_service) == 0) {
            unsigned char uuid[16];
            CMostPayload payload(16);
            hbMemset(uuid, 0, sizeof(uuid));
            hbMemcpy(uuid, serviceNames[i].m_uuid, 2);
            payload.append(uuid, sizeof(uuid));
            property.setService(payload);
            break;
        }
    }
    if (i == 22) {
        trace.warning(serviceNotHandled, service.c_str());
    } else {
        CBluetoothServiceInstance instance;
        instance.m_address = address;
        instance.m_service = service;
        m_serviceInstances.append(instance);
        if (msg)
            property.setReceiver(msg->m_sender);
        property.send();
    }
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::EvntDeviceListChanged(int result, const CBluetoothDeviceRecord *devices, int count, int info)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(evntDeviceListChanged, result, devices, count, info);
    int none = -1;
    if (count)
        none = -1;
    UpdateDeviceList(0, none, none, none, devices, count);
    int handled = 0;
    return handled;
}
