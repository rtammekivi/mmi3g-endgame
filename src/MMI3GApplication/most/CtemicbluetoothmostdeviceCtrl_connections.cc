/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN16CtemicMostHandleC1ERK12CMostMessage=0x089ed5cc _ZN16CtemicMostHandleD1Ev=0x089ed728 _ZN11CHBByteListC2Ev=0x08085636 _ZN17CBluetoothAddressC1Ev=0x089d605c _ZN17CBluetoothAddressC1ERKS_=0x089d6094 _ZN17CBluetoothAddressC1ERK12CMostPayload=0x089d6348 _ZN17CBluetoothAddressD1Ev=0x089d6044 _ZN21CBluetoothDeviceClassC1Ev=0x089d5f1c _ZN20CtemicMostDeviceInfoC2Ev=0x089ed5b0 _ZN20CtemicMostDeviceInfoC2EPK12CMostMessage=0x089ed68c _ZTV25CtemicbluetoothDeviceInfo=0x09722e64 _ZN25CtemicbluetoothDeviceInfoC1Ev=0x089d5c40 _ZN25CtemicbluetoothDeviceInfoC1EPK12CMostMessage=0x089d5bdc _Znwj=0x0807e738 _ZN12CMostPayloadC1Ei=0x0807dc60 _ZN27CTemicBTConnectionListEntryC1Ev=0x089d639c _ZN27CTemicBTConnectionListEntryC1ERK17CBluetoothAddressth=0x089d63e0 _ZN27CTemicBTConnectionListEntryD1Ev=0x089d6430 _ZN22CTemicBTConnectionListD1Ev=0x089d664c _ZN13CHBStringListC1Ei=0x0806c468 _ZN13CHBStringListD1Ev=0x0804d4b0 _ZN25CBluetoothServiceInstanceC1Ev=0x089cd4a0 _ZN25CBluetoothServiceInstanceD1Ev=0x089cd4b8 _ZN26CBluetoothServiceInstancesD1Ev=0x089d1e9c _ZN21CBluetoothPendingListD1Ev=0x089d1e44 _ZN12CHBMutexPairD1Ev=0x080847ec _ZN21CBluetoothDeviceClassD1Ev=0x089d5f2e _ZN11CSyncClientD2Ev=0x09031c80 _ZN28CtemicbluetoothserviceClientD2Ev=0x0922de90 _ZN14CMostSubSystemD2Ev=0x089ed970 _ZTV29CtemicbluetoothmostdeviceCtrl=0x0971e140 _ZN29CtemicbluetoothmostdeviceCtrlD1Ev=0x089d21fc _ZN29CtemicbluetoothmostdeviceCtrlD0Ev=0x089d1f0c _ZdlPv=0x0807e414 _ZN17CBluetoothPendingC1Ev=0x089cd4e0 _ZN17CBluetoothPendingD1Ev=0x089cd504 _ZN25CtemicbluetoothDeviceInfoD1Ev=0x089d5ca4 _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN14CMostSubSystemC2EPKc=0x089ed9b4 _ZN23CtemicbluetoothListenerC2Ev=0x089d0848 _ZN28CtemicbluetoothserviceClientC2Ev=0x0922de6c _ZN11CSyncClientC2Ev=0x09031c5c _ZN29CtemicbluetoothmostdeviceCtrlC1EPKc=0x089d2864 _ZN22CTemicBTConnectionListC1Ev=0x089d66a0 _ZN21CBluetoothPendingListC1Ei=0x089d25e4 _ZN26CBluetoothServiceInstancesC1Ev=0x089d0860 _ZN21CBluetoothDeviceClassC1Ei=0x089d5f80 _ZN12CHBMutexPairC1Eii=0x080847d8 _ZN13CHBStringListC1Ev=0x080642b0 _ZN9CHBStringC1ERKS_=0x08078b38 */
#include "CtemicbluetoothmostdeviceCtrl.h"

void *hbMemset(void *p, int value, unsigned size) __asm__("FUN_0804b7cc");
extern const char modifyConnectionList[] __asm__("s_09720734");
extern const char modifyElement[] __asm__("s_09720790");
extern const char connectionEntry[] __asm__("s_097207d8");
extern const char connectionCount[] __asm__("s_09720864");
extern const char addressSize[] __asm__("s_097208a8");
extern const char addressInvalid[] __asm__("s_097208f8");
extern const char connectionState[] __asm__("s_09720948");
extern const char connectReason[] __asm__("s_09720994");
extern const char disconnectReason[] __asm__("s_097209e4");
extern const char profileId[] __asm__("s_09720a3c");
extern const char instanceId[] __asm__("s_09720a88");

void CtemicbluetoothmostdeviceCtrl::clearDeviceLists()
{
    unsigned char address[6] = {0};
    CMostPayload addressPayload(6);
    addressPayload.append(address, sizeof(address));
    m_fblock->deviceList.clear(0);
    m_fblock->deviceList.notify(12, -1, -1);
    unsigned char empty[60];
    CMostPayload services(60);
    hbMemset(empty, 0, sizeof(empty));
    services.append(empty, sizeof(empty));
    m_fblock->serviceList.setAddress(addressPayload);
    m_fblock->serviceList.setServices(services);
    m_fblock->serviceList.send();
}

void CtemicbluetoothmostdeviceCtrl::setInstanceName(unsigned short instance, const CHBString &name, unsigned char state)
{
    CHBTrace trace(&bluetoothTrace);
    int n = m_connections.count();
    for (int i = 0; i < n; i++) {
        CTemicBTConnectionListEntry &entry = m_connections.at(i);
        if (entry.m_instance == instance) {
            entry.m_state = state;
            entry.m_name = name;
            return;
        }
    }
    CTemicBTConnectionListEntry entry;
    entry.m_instance = instance;
    entry.m_state = state;
    entry.m_name = name;
    m_connections.add(entry);
}

void CtemicbluetoothmostdeviceCtrl::setInstanceState(unsigned short instance, unsigned char state)
{
    CHBTrace trace(&bluetoothTrace);
    int n = m_connections.count();
    for (int i = 0; i < n; i++) {
        CTemicBTConnectionListEntry &entry = m_connections.at(i);
        if (entry.m_instance == instance) {
            entry.m_state = state;
            return;
        }
    }
    CTemicBTConnectionListEntry entry;
    entry.m_instance = instance;
    entry.m_state = state;
    m_connections.add(entry);
}

void CtemicbluetoothmostdeviceCtrl::setInstanceService(unsigned short instance, const CBluetoothAddress &address, const CHBString &service, int state)
{
    CHBTrace trace(&bluetoothTrace);
    int n = m_connections.count();
    for (int i = 0; i < n; i++) {
        CTemicBTConnectionListEntry &entry = m_connections.at(i);
        if (entry.m_instance == instance) {
            entry.m_address = address;
            entry.m_service = service;
            entry.m_state = state;
            return;
        }
    }
    CTemicBTConnectionListEntry entry(address, instance, state);
    entry.m_service = service;
    m_connections.add(entry);
}

void CtemicbluetoothmostdeviceCtrl::setConnectionState(const CBluetoothAddress &address, const CHBString &name, const CHBString &service, int state)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(modifyConnectionList, address.toString().c_str(), name.c_str(), service.c_str());
    int n = m_connections.count();
    for (int i = 0; i < n; i++) {
        CTemicBTConnectionListEntry &entry = m_connections.at(i);
        if (address == entry.m_address && name == entry.m_name && service == entry.m_service) {
            trace.info(modifyElement, i);
            entry.m_state = state;
        }
    }
}

int CtemicbluetoothmostdeviceCtrl::findInstance(CTemicBTConnectionListEntry &found, unsigned short instance)
{
    CHBTrace trace(&bluetoothTrace);
    int n = m_connections.count();
    for (int i = 0; i < n; i++) {
        CTemicBTConnectionListEntry &entry = m_connections.at(i);
        trace.info(connectionEntry, i, entry.m_address.toString().c_str(), entry.m_instance, entry.m_state, entry.m_name.c_str(), entry.m_service.c_str());
        if (entry.m_instance == instance) {
            found = entry;
            return 1;
        }
    }
    return 0;
}

void CtemicbluetoothmostdeviceCtrl::sendConnections()
{
    unsigned char index = 0;
    CHBTrace trace(&bluetoothTrace);
    CBluetoothConnectionsProperty &prop = m_fblock->connections;
    trace.info(connectionCount, m_connections.count());
    for (int i = 0; i < m_connections.count(); i++) {
        CTemicBTConnectionListEntry &entry = m_connections.at(i);
        CMostPayload address = entry.m_address.payload();
        trace.info(addressSize, address.size());
        if (address.size() < 6) {
            trace.info(addressInvalid);
        } else {
            trace.info(addressSize, address.size());
            prop.setAddress(index, address);
            trace.info(connectionState, entry.m_state);
            switch (entry.m_state) {
            case 0:
                prop.setState(index, 0);
                break;
            case 1:
                prop.setState(index, 1);
                break;
            case 2:
                prop.setState(index, 2);
                break;
            case 3:
                prop.setState(index, 3);
                break;
            }
            trace.info(connectReason, entry.m_connectReason);
            prop.setConnectReason(index, entry.m_connectReason);
            trace.info(disconnectReason, entry.m_disconnectReason);
            prop.setDisconnectReason(index, entry.m_disconnectReason);
            trace.info(profileId, (unsigned char)entry.m_instance);
            prop.setProfile(index, (unsigned char)entry.m_instance);
            trace.info(instanceId, entry.m_instance >> 8);
            prop.setInstance(index, entry.m_instance >> 8);
            index++;
        }
    }
    prop.send();
}

CBluetoothPending &CBluetoothPending::operator=(const CBluetoothPending &other)
{
    m_address = other.m_address;
    m_instance = other.m_instance;
    m_receiver = other.m_receiver;
    m_service = other.m_service;
    return *this;
}

int CtemicbluetoothmostdeviceCtrl::findAddress(const CBluetoothPendingList &list, const CBluetoothAddress &address)
{
    for (int i = 0; i < list.count(); i++) {
        if (list[i].m_address == address)
            return i;
    }
    return -1;
}

int CtemicbluetoothmostdeviceCtrl::findPending(const CBluetoothPendingList &list, unsigned short instance)
{
    for (int i = 0; i < list.count(); i++) {
        if (list[i].m_instance == instance)
            return i;
    }
    return -1;
}

void CtemicbluetoothmostdeviceCtrl::findServiceInstance(const CHBString &address, CBluetoothServiceInstance &instance)
{
    for (int i = 0; i < m_serviceInstances.count(); i++) {
        if (m_serviceInstances[i].m_address == address)
            instance = m_serviceInstances[i];
    }
}
