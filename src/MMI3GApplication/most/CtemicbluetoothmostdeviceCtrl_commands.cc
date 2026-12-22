/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN16CtemicMostHandleC1ERK12CMostMessage=0x089ed5cc _ZN16CtemicMostHandleD1Ev=0x089ed728 _ZN11CHBByteListC2Ev=0x08085636 _ZN17CBluetoothAddressC1Ev=0x089d605c _ZN17CBluetoothAddressC1ERKS_=0x089d6094 _ZN17CBluetoothAddressC1ERK12CMostPayload=0x089d6348 _ZN17CBluetoothAddressD1Ev=0x089d6044 _ZN21CBluetoothDeviceClassC1Ev=0x089d5f1c _ZN20CtemicMostDeviceInfoC2Ev=0x089ed5b0 _ZN20CtemicMostDeviceInfoC2EPK12CMostMessage=0x089ed68c _ZTV25CtemicbluetoothDeviceInfo=0x09722e64 _ZN25CtemicbluetoothDeviceInfoC1Ev=0x089d5c40 _ZN25CtemicbluetoothDeviceInfoC1EPK12CMostMessage=0x089d5bdc _Znwj=0x0807e738 _ZN12CMostPayloadC1Ei=0x0807dc60 _ZN27CTemicBTConnectionListEntryC1Ev=0x089d639c _ZN27CTemicBTConnectionListEntryC1ERK17CBluetoothAddressth=0x089d63e0 _ZN27CTemicBTConnectionListEntryD1Ev=0x089d6430 _ZN22CTemicBTConnectionListD1Ev=0x089d664c _ZN13CHBStringListC1Ei=0x0806c468 _ZN13CHBStringListD1Ev=0x0804d4b0 _ZN25CBluetoothServiceInstanceC1Ev=0x089cd4a0 _ZN25CBluetoothServiceInstanceD1Ev=0x089cd4b8 _ZN26CBluetoothServiceInstancesD1Ev=0x089d1e9c _ZN21CBluetoothPendingListD1Ev=0x089d1e44 _ZN12CHBMutexPairD1Ev=0x080847ec _ZN21CBluetoothDeviceClassD1Ev=0x089d5f2e _ZN11CSyncClientD2Ev=0x09031c80 _ZN28CtemicbluetoothserviceClientD2Ev=0x0922de90 _ZN14CMostSubSystemD2Ev=0x089ed970 _ZTV29CtemicbluetoothmostdeviceCtrl=0x0971e140 _ZN29CtemicbluetoothmostdeviceCtrlD1Ev=0x089d21fc _ZN29CtemicbluetoothmostdeviceCtrlD0Ev=0x089d1f0c _ZdlPv=0x0807e414 _ZN17CBluetoothPendingC1Ev=0x089cd4e0 _ZN17CBluetoothPendingD1Ev=0x089cd504 _ZN25CtemicbluetoothDeviceInfoD1Ev=0x089d5ca4 _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN14CMostSubSystemC2EPKc=0x089ed9b4 _ZN23CtemicbluetoothListenerC2Ev=0x089d0848 _ZN28CtemicbluetoothserviceClientC2Ev=0x0922de6c _ZN11CSyncClientC2Ev=0x09031c5c _ZN29CtemicbluetoothmostdeviceCtrlC1EPKc=0x089d2864 _ZN22CTemicBTConnectionListC1Ev=0x089d66a0 _ZN21CBluetoothPendingListC1Ei=0x089d25e4 _ZN26CBluetoothServiceInstancesC1Ev=0x089d0860 _ZN21CBluetoothDeviceClassC1Ei=0x089d5f80 _ZN12CHBMutexPairC1Eii=0x080847d8 _ZN13CHBStringListC1Ev=0x080642b0 _ZN9CHBStringC1ERKS_=0x08078b38 */
#include "CtemicbluetoothmostdeviceCtrl.h"

extern const char translateCtrl[] __asm__("s_09720ca0");
extern const char translateRange[] __asm__("s_09720cd8");
extern const char translateUnsupported[] __asm__("s_09720d28");
extern const char translateReason[] __asm__("s_09720d90");
extern const char checkAntennaCtrl[] __asm__("s_09720eb0");
extern const char checkAntennaReason[] __asm__("s_09720ef0");
extern const char serviceHfpgw[] __asm__("s_0971e3f8");
extern const char serviceSpp[] __asm__("d_0971e350");
extern const char disconnectPhoneCtrl[] __asm__("s_0972187c");
extern const char disconnectPhoneUnknown[] __asm__("s_09721950");
extern const char disconnectPhoneBusy[] __asm__("s_097218c4");
extern const char disconnectPhoneReason[] __asm__("s_097219d8");
extern const char connectPhoneCtrl[] __asm__("s_09721a38");
extern const char connectPhoneUnknown[] __asm__("s_09721c04");
extern const char comfortphone[] __asm__("s_09721c88");
extern const char connectPhoneNoAddress[] __asm__("s_09721ba4");
extern const char connectPhoneDeviceBusy[] __asm__("s_09721b14");
extern const char connectPhoneBusy[] __asm__("s_09721a7c");
extern const char connectPhoneReason[] __asm__("s_09721c98");
extern const char disconnectServiceCtrl[] __asm__("s_09721cf4");
extern const char disconnectServiceUnknown[] __asm__("s_09721db8");
extern const char disconnectServiceBusy[] __asm__("s_09721d34");
extern const char disconnectServiceReason[] __asm__("s_09721e38");
extern const char kickDeviceCtrl[] __asm__("s_0972226c");
extern const char kickDeviceUnknown[] __asm__("s_0972232c");
extern const char kickDeviceBusy[] __asm__("s_097222ac");
extern const char kickDeviceReason[] __asm__("s_097223a8");
extern const char setDefaultCtrl[] __asm__("s_097223fc");
extern const char setDefaultUnknown[] __asm__("s_097225b0");
extern const char bluephone[] __asm__("s_0972262c");
extern const char setDefaultNoAddress[] __asm__("s_09722558");
extern const char setDefaultDeviceBusy[] __asm__("s_097224cc");
extern const char setDefaultBusy[] __asm__("s_0972243c");
extern const char setDefaultReason[] __asm__("s_09722638");
extern const char serviceResponseCtrl[] __asm__("s_0972268c");
extern const char rejectingConnection[] __asm__("s_09722838");
extern const char serviceRejectFailed[] __asm__("s_097228a4");
extern const char serviceResponseUnknown[] __asm__("s_09722900");
extern const char acceptingConnection[] __asm__("s_0972297c");
extern const char serviceResponseNoAddress[] __asm__("s_097227e0");
extern const char serviceResponseDeviceBusy[] __asm__("s_09722758");
extern const char serviceResponseBusy[] __asm__("s_097226c8");
extern const char serviceResponseReason[] __asm__("s_09722a08");
extern const char connectServiceCtrl[] __asm__("s_09721e8c");
extern const char connectServiceUuid[] __asm__("s_09721ec8");
extern const char connectServiceNoName[] __asm__("s_09721f6c");
extern const char connectServiceUnknownUuid[] __asm__("s_09721fd0");
extern const char connectServiceBusy[] __asm__("s_09722030");
extern const char connectServiceDeviceBusy[] __asm__("s_097220bc");
extern const char connectServiceNoAddress[] __asm__("s_09722144");
extern const char connectServiceUnknown[] __asm__("s_0972219c");
extern const char connectServiceReason[] __asm__("s_09722218");
int hbMemcmp(const void *a, const void *b, int n) __asm__("FUN_0804b44c");

struct CBluetoothServiceName {
    const char *m_name;
    const char *m_service;
    const char *m_profile;
    const char *m_group;
    unsigned char m_uuid[4];
};

extern const CBluetoothServiceName serviceNames[] __asm__("d_09722cac");

int CtemicbluetoothmostdeviceCtrl::processTranslateCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg)
{
    int position = -1;
    int count = -1;
    CHBTrace trace(&bluetoothTrace);
    trace.info(translateCtrl);
    int reason = msg.m_opType;
    switch (reason) {
    case 1:
    case 16:
        position = msg.m_position;
        count = msg.m_c;
    case 17:
        trace.info(translateRange, position, count);
        if (((position == -1) & (count == -1)) != 0)
            sendConnections();
        else
            trace.warning(translateUnsupported, msg.m_position, msg.m_c);
        break;
    default:
        trace.error(translateReason, reason);
        break;
    }
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::processCheckAntennaStatusCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(checkAntennaCtrl);
    CHBStringList filter(0);
    if (msg.m_opType == 8) {
        m_fblock->checkAntennaStatus.setReceiver(msg.m_sender);
        m_fblock->checkAntennaStatus.setPending(0);
        m_service->open(static_cast<CtemicbluetoothserviceClient *>(this), 0, filter);
    } else {
        trace.error(checkAntennaReason, msg.m_opType);
    }
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::processDisconnectBTPhoneConnectorCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(disconnectPhoneCtrl);
    CtemicbluetoothDeviceInfo info(&msg);
    CBluetoothDisconnectPhoneConnectorProperty &property = m_fblock->disconnectPhoneConnector;
    CHBString name;
    if (msg.m_opType == 8) {
        unsigned short instance = property.oldInstance();
        if (findPending(m_disconnecting, instance) >= 0) {
            trace.warning(disconnectPhoneBusy, instance);
            property.setOpType(64);
            property.setData(31);
            property.setReceiver(msg.m_sender);
            property.send();
        } else {
            CBluetoothPending pending;
            CTemicBTConnectionListEntry entry;
            if (findInstance(entry, instance)) {
                pending.m_address = entry.m_address;
                name = entry.m_name;
            } else {
                trace.warning(disconnectPhoneUnknown, instance);
                pending.m_address.clear();
            }
            pending.m_instance = instance;
            pending.m_receiver = msg.m_sender;
            m_disconnecting.append(pending);
            property.setReceiver(msg.m_sender);
            CHBString address = pending.m_address.toString();
            CHBString service(serviceSpp);
            api->disconnectService(&info, address, name, service, instance);
        }
    } else {
        trace.error(disconnectPhoneReason, msg.m_opType);
    }
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::processConnectBTPhoneConnectorCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(connectPhoneCtrl);
    CtemicbluetoothDeviceInfo info(&msg);
    CBluetoothConnectPhoneConnectorProperty &property = m_fblock->connectPhoneConnector;
    CHBString name;
    if (msg.m_opType == 8) {
        CBluetoothAddress address(property.address());
        unsigned short instance = property.instance();
        if (findPending(m_connecting, instance) >= 0) {
            trace.warning(connectPhoneBusy, instance);
            property.setOpType(64);
            property.setData(31);
            property.setReceiver(msg.m_sender);
            property.send();
        } else if (findAddress(m_connecting, address) >= 0) {
            trace.warning(connectPhoneDeviceBusy, address.toString().c_str());
            property.setOpType(64);
            property.setData(31);
            property.setReceiver(msg.m_sender);
            property.send();
        } else if (address.isEmpty()) {
            trace.warning(connectPhoneNoAddress);
            property.setOpType(64);
            property.setData(31);
            property.setReceiver(msg.m_sender);
            property.send();
        } else {
            CBluetoothPending pending;
            pending.m_address = address;
            pending.m_instance = instance;
            pending.m_receiver = msg.m_sender;
            m_connecting.append(pending);
            m_fblock->setDefaultDevice.setReceiver(msg.m_sender);
            CHBString text = address.toString();
            CTemicBTConnectionListEntry entry;
            if (findInstance(entry, instance)) {
                name = entry.m_name;
            } else {
                trace.warning(connectPhoneUnknown, instance);
                name += comfortphone;
            }
            CHBString service(serviceSpp);
            connectService(&info, text, name, service, instance);
        }
    } else {
        trace.error(connectPhoneReason, msg.m_opType);
    }
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::processDisconnectServiceCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(disconnectServiceCtrl);
    CtemicbluetoothDeviceInfo info(&msg);
    CBluetoothDisconnectServiceProperty &property = m_fblock->disconnectService;
    CHBString name;
    CHBString service;
    if (msg.m_opType == 8) {
        unsigned short instance = (property.profile() << 8) + property.instance();
        if (findPending(m_disconnecting, instance) >= 0) {
            trace.warning(disconnectServiceBusy, instance);
            property.setOpType(64);
            property.setData(31);
            property.setReceiver(msg.m_sender);
            property.send();
        } else {
            CBluetoothPending pending;
            CTemicBTConnectionListEntry entry;
            if (findInstance(entry, instance)) {
                pending.m_address = entry.m_address;
                name = entry.m_name;
                service = entry.m_service;
            } else {
                trace.warning(disconnectServiceUnknown, instance);
                pending.m_address.clear();
            }
            pending.m_instance = instance;
            pending.m_receiver = msg.m_sender;
            m_disconnecting.append(pending);
            property.setReceiver(msg.m_sender);
            CHBString address = pending.m_address.toString();
            api->disconnectService(&info, address, name, service, instance);
        }
    } else {
        trace.error(disconnectServiceReason, msg.m_opType);
    }
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::processConnectServiceCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(connectServiceCtrl);
    CtemicbluetoothDeviceInfo info(&msg);
    CBluetoothConnectServiceProperty &property = m_fblock->connectService;
    CHBString name;
    if (msg.m_opType == 8) {
        CBluetoothAddress address(property.address());
        unsigned short instance = (property.profile() << 8) + property.instance();
        CMostPayload payload(property.service());
        unsigned char uuid[16];
        CHBString service;
        payload.copyTo(uuid, sizeof(uuid));
        trace.info(connectServiceUuid, address.toString().c_str(), instance, uuid[0], uuid[1], uuid[2], uuid[3], uuid[4], uuid[5], uuid[6], uuid[7], uuid[8], uuid[9], uuid[10], uuid[11], uuid[12], uuid[13], uuid[14], uuid[15]);
        int found = 0;
        for (unsigned i = 0; i < 22; i++) {
            if (hbMemcmp(uuid, serviceNames[i].m_uuid, 2) == 0) {
                if (serviceNames[i].m_name) {
                    service = CHBString(serviceNames[i].m_name);
                    found = 1;
                } else {
                    trace.warning(connectServiceNoName);
                }
                break;
            }
        }
        if (!found) {
            trace.warning(connectServiceUnknownUuid, uuid[0], uuid[1]);
            property.setOpType(32);
            property.setData(31);
            property.setReceiver(msg.m_sender);
            property.send();
        } else {
                if (findPending(m_connecting, instance) >= 0) {
                    trace.warning(connectServiceBusy, instance);
                    property.setOpType(64);
                    property.setData(31);
                    property.setReceiver(msg.m_sender);
                    property.send();
                } else if (findAddress(m_connecting, address) >= 0) {
                    trace.warning(connectServiceDeviceBusy, address.toString().c_str());
                    property.setOpType(64);
                    property.setData(31);
                    property.setReceiver(msg.m_sender);
                    property.send();
                } else if (address.isEmpty()) {
                    trace.warning(connectServiceNoAddress);
                    property.setOpType(64);
                    property.setData(31);
                    property.setReceiver(msg.m_sender);
                    property.send();
                } else {
                    CBluetoothPending pending;
                    pending.m_address = address;
                    pending.m_instance = instance;
                    pending.m_service = service;
                    pending.m_receiver = msg.m_sender;
                    m_connecting.append(pending);
                    property.setReceiver(msg.m_sender);
                    CHBString text = address.toString();
                    CTemicBTConnectionListEntry entry;
                    if (findInstance(entry, instance))
                        name = entry.m_name;
                    else
                        trace.warning(connectServiceUnknown, instance);
                    connectService(&info, text, name, service, instance);
                }
        }
    } else {
        trace.error(connectServiceReason, msg.m_opType);
    }
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::processKickDefaultDeviceCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(kickDeviceCtrl);
    CtemicbluetoothDeviceInfo info(&msg);
    CBluetoothKickDefaultDeviceProperty &property = m_fblock->kickDefaultDevice;
    CHBString name;
    CHBString service;
    if (msg.m_opType == 8) {
        unsigned short instance = property.instance();
        if (findPending(m_disconnecting, instance) >= 0) {
            trace.warning(kickDeviceBusy, instance);
            property.setOpType(64);
            property.setData(31);
            property.setReceiver(msg.m_sender);
            property.send();
        } else {
            CBluetoothPending pending;
            CTemicBTConnectionListEntry entry;
            if (findInstance(entry, instance)) {
                pending.m_address = entry.m_address;
                name = entry.m_name;
                service = entry.m_service;
            } else {
                trace.warning(kickDeviceUnknown, instance);
                pending.m_address.clear();
            }
            pending.m_instance = instance;
            pending.m_receiver = msg.m_sender;
            m_disconnecting.append(pending);
            property.setReceiver(msg.m_sender);
            CHBString address = pending.m_address.toString();
            api->disconnectService(&info, address, name, service, instance);
        }
    } else {
        trace.error(kickDeviceReason, msg.m_opType);
    }
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::processSetDefaultDeviceCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(setDefaultCtrl);
    CtemicbluetoothDeviceInfo info(&msg);
    CBluetoothSetDefaultDeviceProperty &property = m_fblock->setDefaultDevice;
    CHBString name;
    if (msg.m_opType == 8) {
        CBluetoothAddress address(property.address());
        unsigned short instance = property.instance();
        if (findPending(m_connecting, instance) >= 0) {
            trace.warning(setDefaultBusy, instance);
            property.setOpType(64);
            property.setData(31);
            property.setReceiver(msg.m_sender);
            property.send();
        } else if (findAddress(m_connecting, address) >= 0) {
            trace.warning(setDefaultDeviceBusy, address.toString().c_str());
            property.setOpType(64);
            property.setData(31);
            property.setReceiver(msg.m_sender);
            property.send();
        } else if (address.isEmpty()) {
            trace.warning(setDefaultNoAddress);
            property.setOpType(64);
            property.setData(31);
            property.setReceiver(msg.m_sender);
            property.send();
        } else {
            CBluetoothPending pending;
            pending.m_address = address;
            pending.m_instance = instance;
            pending.m_receiver = msg.m_sender;
            m_connecting.append(pending);
            m_fblock->setDefaultDevice.setReceiver(msg.m_sender);
            CHBString text = address.toString();
            CTemicBTConnectionListEntry entry;
            if (findInstance(entry, instance)) {
                name = entry.m_name;
            } else {
                trace.warning(setDefaultUnknown, instance);
                name += bluephone;
            }
            CHBString service(serviceHfpgw);
            connectService(&info, text, name, service, instance);
        }
    } else {
        trace.error(setDefaultReason, msg.m_opType);
    }
    return 0;
}

int CtemicbluetoothmostdeviceCtrl::processServiceResponseCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(serviceResponseCtrl);
    CtemicbluetoothDeviceInfo info(&msg);
    CBluetoothServiceResponseProperty &property = m_fblock->serviceResponse;
    CHBString name;
    if (msg.m_opType == 8) {
        property.setReceiver(msg.m_sender);
        property.setAddress(property.address());
        property.setAccepted(property.accepted());
        CBluetoothAddress address(property.address());
        unsigned short instance = property.instance();
        CBluetoothServiceInstance service;
        CHBString addressText = address.toString();
        findServiceInstance(addressText, service);
        if (findPending(m_connecting, instance) >= 0) {
            trace.warning(serviceResponseBusy, instance);
            m_serviceInstances.remove(service);
            property.setOpType(64);
            property.setData(31);
            property.send();
        } else if (findAddress(m_connecting, address) >= 0) {
            trace.warning(serviceResponseDeviceBusy, address.toString().c_str());
            m_serviceInstances.remove(service);
            property.setOpType(64);
            property.setData(31);
            property.send();
        } else if (address.isEmpty()) {
            trace.warning(serviceResponseNoAddress);
            m_serviceInstances.remove(service);
            property.setOpType(64);
            property.setData(31);
            property.send();
        } else if (!property.accepted()) {
            api = platform();
            trace.info(rejectingConnection, address.toString().c_str(), service.m_service.c_str());
            CHBString text = address.toString();
            if (!api->rejectService(&info, text, service.m_service)) {
                trace.warning(serviceRejectFailed);
                property.setOpType(32);
                property.setData(31);
                property.send();
            }
        } else {
            CBluetoothPending pending;
            pending.m_address = address;
            pending.m_instance = instance;
            pending.m_receiver = msg.m_sender;
            m_connecting.append(pending);
            CHBString text = address.toString();
            CTemicBTConnectionListEntry entry;
            if (findInstance(entry, instance)) {
                name = entry.m_name;
            } else {
                trace.warning(serviceResponseUnknown, instance);
                name += bluephone;
            }
            trace.info(acceptingConnection, text.c_str(), name.c_str(), service.m_service.c_str(), instance);
            connectService(&info, text, name, service.m_service, instance);
        }
    } else {
        trace.error(serviceResponseReason, msg.m_opType);
    }
    return 0;
}
