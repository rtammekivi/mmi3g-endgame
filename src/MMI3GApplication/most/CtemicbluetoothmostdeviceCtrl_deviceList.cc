/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN16CtemicMostHandleC1ERK12CMostMessage=0x089ed5cc _ZN16CtemicMostHandleD1Ev=0x089ed728 _ZN11CHBByteListC2Ev=0x08085636 _ZN17CBluetoothAddressC1Ev=0x089d605c _ZN17CBluetoothAddressC1ERKS_=0x089d6094 _ZN17CBluetoothAddressC1ERK12CMostPayload=0x089d6348 _ZN17CBluetoothAddressD1Ev=0x089d6044 _ZN21CBluetoothDeviceClassC1Ev=0x089d5f1c _ZN20CtemicMostDeviceInfoC2Ev=0x089ed5b0 _ZN20CtemicMostDeviceInfoC2EPK12CMostMessage=0x089ed68c _ZTV25CtemicbluetoothDeviceInfo=0x09722e64 _ZN25CtemicbluetoothDeviceInfoC1Ev=0x089d5c40 _ZN25CtemicbluetoothDeviceInfoC1EPK12CMostMessage=0x089d5bdc _Znwj=0x0807e738 _ZN12CMostPayloadC1Ei=0x0807dc60 _ZN27CTemicBTConnectionListEntryC1Ev=0x089d639c _ZN27CTemicBTConnectionListEntryC1ERK17CBluetoothAddressth=0x089d63e0 _ZN27CTemicBTConnectionListEntryD1Ev=0x089d6430 _ZN22CTemicBTConnectionListD1Ev=0x089d664c _ZN13CHBStringListC1Ei=0x0806c468 _ZN13CHBStringListD1Ev=0x0804d4b0 _ZN25CBluetoothServiceInstanceC1Ev=0x089cd4a0 _ZN25CBluetoothServiceInstanceD1Ev=0x089cd4b8 _ZN26CBluetoothServiceInstancesD1Ev=0x089d1e9c _ZN21CBluetoothPendingListD1Ev=0x089d1e44 _ZN12CHBMutexPairD1Ev=0x080847ec _ZN21CBluetoothDeviceClassD1Ev=0x089d5f2e _ZN11CSyncClientD2Ev=0x09031c80 _ZN28CtemicbluetoothserviceClientD2Ev=0x0922de90 _ZN14CMostSubSystemD2Ev=0x089ed970 _ZTV29CtemicbluetoothmostdeviceCtrl=0x0971e140 _ZN29CtemicbluetoothmostdeviceCtrlD1Ev=0x089d21fc _ZN29CtemicbluetoothmostdeviceCtrlD0Ev=0x089d1f0c _ZdlPv=0x0807e414 _ZN17CBluetoothPendingC1Ev=0x089cd4e0 _ZN17CBluetoothPendingD1Ev=0x089cd504 _ZN25CtemicbluetoothDeviceInfoD1Ev=0x089d5ca4 _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN14CMostSubSystemC2EPKc=0x089ed9b4 _ZN23CtemicbluetoothListenerC2Ev=0x089d0848 _ZN28CtemicbluetoothserviceClientC2Ev=0x0922de6c _ZN11CSyncClientC2Ev=0x09031c5c _ZN29CtemicbluetoothmostdeviceCtrlC1EPKc=0x089d2864 _ZN22CTemicBTConnectionListC1Ev=0x089d66a0 _ZN21CBluetoothPendingListC1Ei=0x089d25e4 _ZN26CBluetoothServiceInstancesC1Ev=0x089d0860 _ZN21CBluetoothDeviceClassC1Ei=0x089d5f80 _ZN12CHBMutexPairC1Eii=0x080847d8 _ZN13CHBStringListC1Ev=0x080642b0 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN21CBluetoothDeviceClassC1ERK12CMostPayload=0x089d5f3c */
#include "CtemicbluetoothmostdeviceCtrl.h"

extern const char updateDeviceList[] __asm__("s_0971f328");
extern const char invalidDeviceState[] __asm__("s_0971f3c0");
extern const char invalidDeviceTrust[] __asm__("s_0971f408");
extern const char invalidField[] __asm__("s_0971f454");

void CtemicbluetoothmostdeviceCtrl::UpdateDeviceList(int result, int field, int index, int receiver, const CBluetoothDeviceRecord *devices, unsigned count)
{
    CHBTrace trace(&bluetoothTrace);
    trace.info(updateDeviceList, result, field, index, receiver, devices, count);
    CBluetoothDeviceListProperty &property = m_fblock->deviceList;
    unsigned i = 0;
    CBluetoothDeviceClass deviceClass;
    CBluetoothAddress address;
    CMostPayload payload;
    if (result == 0) {
        bool valid = (field == -1) & (index == -1);
        if (valid) {
            property.setPending(0);
            if (devices) {
                for (; i < count; i++) {
                    property.setName(i, CHBString(devices[i].m_name));
                    address.fromString(devices[i].m_address);
                    property.setAddress(i, address.payload());
                    deviceClass = devices[i].m_deviceClass;
                    property.setDeviceClass(i, deviceClass.payload());
                    switch (devices[i].m_state) {
                    case 0:
                        property.setState(i, 0);
                        break;
                    case 1:
                        property.setState(i, 2);
                        break;
                    case 2:
                        property.setState(i, 1);
                        break;
                    default:
                        trace.warning(invalidDeviceState);
                        break;
                    }
                    switch (devices[i].m_trust) {
                    case 0:
                        property.setTrust(i, 0);
                        break;
                    case 1:
                        property.setTrust(i, 1);
                        break;
                    case 2:
                        property.setTrust(i, 2);
                        break;
                    case 3:
                        property.setTrust(i, 3);
                        break;
                    default:
                        trace.warning(invalidDeviceTrust);
                        break;
                    }
                }
            }
            if (receiver != -1)
                property.setReceiver(receiver);
            property.clear(count);
            property.notify(12, -1, -1);
        } else if (index >= 0 && index < (int)(count - 1)) {
            valid = true;
            property.setPending(0);
            if (devices) {
                switch (field) {
                case 0:
                    property.setName(index, CHBString(devices[index].m_name));
                    address.fromString(devices[index].m_address);
                    property.setAddress(index, address.payload());
                    deviceClass = devices[index].m_deviceClass;
                    property.setDeviceClass(index, deviceClass.payload());
                    switch (devices[index].m_state) {
                    case 0:
                        property.setState(index, 0);
                        break;
                    case 1:
                        property.setState(index, 2);
                        break;
                    case 2:
                        property.setState(index, 1);
                        break;
                    default:
                        trace.warning(invalidDeviceState);
                        break;
                    }
                    switch (devices[index].m_trust) {
                    case 0:
                        property.setTrust(index, 0);
                        break;
                    case 1:
                        property.setTrust(index, 1);
                        break;
                    case 2:
                        property.setTrust(index, 2);
                        break;
                    case 3:
                        property.setTrust(index, 3);
                        break;
                    default:
                        trace.warning(invalidDeviceTrust);
                        break;
                    }
                    break;
                case 1:
                    property.setName(index, CHBString(devices[index].m_name));
                    break;
                case 2:
                    address.fromString(devices[index].m_address);
                    property.setAddress(index, address.payload());
                    break;
                case 3:
                    deviceClass = devices->m_deviceClass;
                    property.setDeviceClass(index, deviceClass.payload());
                    break;
                case 4:
                    switch (devices->m_state) {
                    case 0:
                        property.setState(index, 0);
                        break;
                    case 1:
                        property.setState(index, 2);
                        break;
                    case 2:
                        property.setState(index, 1);
                        break;
                    default:
                        trace.warning(invalidDeviceState);
                        break;
                    }
                    break;
                case 5:
                    switch (devices->m_trust) {
                    case 0:
                        property.setTrust(index, 0);
                        break;
                    case 1:
                        property.setTrust(index, 1);
                        break;
                    case 2:
                        property.setTrust(index, 2);
                        break;
                    case 3:
                        property.setTrust(index, 3);
                        break;
                    default:
                        trace.warning(invalidDeviceTrust);
                        break;
                    }
                    break;
                default:
                    trace.info(invalidField);
                    break;
                }
            }
            if (receiver != -1)
                property.setReceiver(receiver);
            property.clear(count);
            property.notify(12, -1, -1);
        }
    } else {
        property.setOpType(32);
        property.setData(31);
        if (receiver != -1)
            property.setReceiver(receiver);
        property.send();
    }
}
