/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN16CtemicMostHandleC1ERK12CMostMessage=0x089ed5cc _ZN16CtemicMostHandleD1Ev=0x089ed728 _ZN11CHBByteListC2Ev=0x08085636 _ZN17CBluetoothAddressC1Ev=0x089d605c _ZN17CBluetoothAddressC1ERKS_=0x089d6094 _ZN17CBluetoothAddressC1ERK12CMostPayload=0x089d6348 _ZN17CBluetoothAddressD1Ev=0x089d6044 _ZN21CBluetoothDeviceClassC1Ev=0x089d5f1c _ZN20CtemicMostDeviceInfoC2Ev=0x089ed5b0 _ZN20CtemicMostDeviceInfoC2EPK12CMostMessage=0x089ed68c _ZTV25CtemicbluetoothDeviceInfo=0x09722e64 _ZN25CtemicbluetoothDeviceInfoC1Ev=0x089d5c40 _ZN25CtemicbluetoothDeviceInfoC1EPK12CMostMessage=0x089d5bdc _Znwj=0x0807e738 _ZN12CMostPayloadC1Ei=0x0807dc60 _ZN27CTemicBTConnectionListEntryC1Ev=0x089d639c _ZN27CTemicBTConnectionListEntryC1ERK17CBluetoothAddressth=0x089d63e0 _ZN27CTemicBTConnectionListEntryD1Ev=0x089d6430 _ZN22CTemicBTConnectionListD1Ev=0x089d664c _ZN13CHBStringListC1Ei=0x0806c468 _ZN13CHBStringListD1Ev=0x0804d4b0 _ZN25CBluetoothServiceInstanceC1Ev=0x089cd4a0 _ZN25CBluetoothServiceInstanceD1Ev=0x089cd4b8 _ZN26CBluetoothServiceInstancesD1Ev=0x089d1e9c _ZN21CBluetoothPendingListD1Ev=0x089d1e44 _ZN12CHBMutexPairD1Ev=0x080847ec _ZN21CBluetoothDeviceClassD1Ev=0x089d5f2e _ZN11CSyncClientD2Ev=0x09031c80 _ZN28CtemicbluetoothserviceClientD2Ev=0x0922de90 _ZN14CMostSubSystemD2Ev=0x089ed970 _ZTV29CtemicbluetoothmostdeviceCtrl=0x0971e140 _ZN29CtemicbluetoothmostdeviceCtrlD1Ev=0x089d21fc _ZN29CtemicbluetoothmostdeviceCtrlD0Ev=0x089d1f0c _ZdlPv=0x0807e414 _ZN17CBluetoothPendingC1Ev=0x089cd4e0 _ZN17CBluetoothPendingD1Ev=0x089cd504 _ZN25CtemicbluetoothDeviceInfoD1Ev=0x089d5ca4 _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN14CMostSubSystemC2EPKc=0x089ed9b4 _ZN23CtemicbluetoothListenerC2Ev=0x089d0848 _ZN28CtemicbluetoothserviceClientC2Ev=0x0922de6c _ZN11CSyncClientC2Ev=0x09031c5c _ZN29CtemicbluetoothmostdeviceCtrlC1EPKc=0x089d2864 _ZN22CTemicBTConnectionListC1Ev=0x089d66a0 _ZN21CBluetoothPendingListC1Ei=0x089d25e4 _ZN26CBluetoothServiceInstancesC1Ev=0x089d0860 _ZN21CBluetoothDeviceClassC1Ei=0x089d5f80 _ZN12CHBMutexPairC1Eii=0x080847d8 _ZN13CHBStringListC1Ev=0x080642b0 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN21CBluetoothDeviceClassC1ERK12CMostPayload=0x089d5f3c */
#include "CtemicbluetoothmostdeviceCtrl.h"


int CtemicbluetoothmostdeviceCtrl::connectService(CtemicbluetoothDeviceInfo *info, const CHBString &address, const CHBString &name, const CHBString &service, unsigned short instance)
{
    int result = 1;
    m_mutex.lock();
    if (m_servicesState == 1) {
        m_connectState = 2;
        if (!info)
            m_connectInfo = 0;
        else
            m_connectInfo = info->clone(info);
        m_connectAddress = address;
        m_connectName = name;
        m_connectService = service;
        m_connectInstance = instance;
    } else {
        CtemicbluetoothPlatform *api = platform();
        m_connectState = 1;
        result = api->connectService(info, address, name, service, instance);
    }
    m_mutex.unlock();
    return result;
}

int CtemicbluetoothmostdeviceCtrl::setBluetoothEnabled(CtemicbluetoothDeviceInfo *info, int enabled)
{
    int result = 1;
    m_mutex.lock();
    if (enabled) {
        result = platform()->setEnabled(info, enabled);
    } else if (m_servicesState == 1 || m_connectState == 1) {
        m_enableState = 2;
        if (!info)
            m_enableInfo = 0;
        else
            m_enableInfo = info->clone(info);
    } else {
        CtemicbluetoothPlatform *api = platform();
        m_enableState = 1;
        result = api->setEnabled(info, enabled);
    }
    m_mutex.unlock();
    return result;
}

void CtemicbluetoothmostdeviceCtrl::storeAddress()
{
    if (m_128 && m_addressValid) {
        m_fblock->bluetoothStatus.setState(0);
        m_fblock->bluetoothStatus.send();
    }
}

int CtemicbluetoothmostdeviceCtrl::requestServices(CtemicbluetoothDeviceInfo *info, const CHBString &address)
{
    int result = 1;
    m_mutex.lock();
    if (m_connectState == 1) {
        m_servicesState = 2;
        if (!info)
            m_servicesInfo = 0;
        else
            m_servicesInfo = info->clone(info);
        m_servicesAddress = address;
    } else {
        CtemicbluetoothPlatform *api = platform();
        m_servicesState = 1;
        result = api->requestServices(info, address);
    }
    m_mutex.unlock();
    return result;
}

void CtemicbluetoothmostdeviceCtrl::updateState()
{
    m_mutex.lock();
    if (m_servicesState == 2) {
        CtemicbluetoothPlatform *api = platform();
        m_servicesState = 1;
        api->requestServices(m_servicesInfo, m_servicesAddress);
        delete m_servicesInfo;
    }
    m_connectState = 0;
    if (m_enableState == 2 && m_servicesState == 0) {
        CtemicbluetoothPlatform *api = platform();
        m_enableState = 1;
        api->setEnabled(m_enableInfo, 0);
        delete m_enableInfo;
    }
    m_mutex.unlock();
}

void CtemicbluetoothmostdeviceCtrl::finishServiceRequest()
{
    m_mutex.lock();
    if (m_connectState == 2) {
        CtemicbluetoothPlatform *api = platform();
        m_connectState = 1;
        api->connectService(m_connectInfo, m_connectAddress, m_connectName, m_connectService, m_connectInstance);
        delete m_connectInfo;
    }
    m_servicesState = 0;
    if (m_enableState == 2 && m_connectState == 0) {
        CtemicbluetoothPlatform *api = platform();
        m_enableState = 1;
        api->setEnabled(m_enableInfo, 0);
        delete m_enableInfo;
    }
    m_mutex.unlock();
}
