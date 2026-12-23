/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN16CtemicMostHandleC1ERK12CMostMessage=0x089ed5cc _ZN16CtemicMostHandleD1Ev=0x089ed728 _ZN11CHBByteListC2Ev=0x08085636 _ZN17CBluetoothAddressC1Ev=0x089d605c _ZN17CBluetoothAddressC1ERKS_=0x089d6094 _ZN17CBluetoothAddressC1ERK12CMostPayload=0x089d6348 _ZN17CBluetoothAddressD1Ev=0x089d6044 _ZN21CBluetoothDeviceClassC1Ev=0x089d5f1c _ZN20CtemicMostDeviceInfoC2Ev=0x089ed5b0 _ZN20CtemicMostDeviceInfoC2EPK12CMostMessage=0x089ed68c _ZTV25CtemicbluetoothDeviceInfo=0x09722e64 _ZN25CtemicbluetoothDeviceInfoC1Ev=0x089d5c40 _ZN25CtemicbluetoothDeviceInfoC1EPK12CMostMessage=0x089d5bdc _Znwj=0x0807e738 _ZN12CMostPayloadC1Ei=0x0807dc60 _ZN27CTemicBTConnectionListEntryC1Ev=0x089d639c _ZN27CTemicBTConnectionListEntryC1ERK17CBluetoothAddressth=0x089d63e0 _ZN27CTemicBTConnectionListEntryD1Ev=0x089d6430 _ZN22CTemicBTConnectionListD1Ev=0x089d664c _ZN13CHBStringListC1Ei=0x0806c468 _ZN13CHBStringListD1Ev=0x0804d4b0 _ZN25CBluetoothServiceInstanceC1Ev=0x089cd4a0 _ZN25CBluetoothServiceInstanceD1Ev=0x089cd4b8 _ZN26CBluetoothServiceInstancesD1Ev=0x089d1e9c _ZN21CBluetoothPendingListD1Ev=0x089d1e44 _ZN12CHBMutexPairD1Ev=0x080847ec _ZN21CBluetoothDeviceClassD1Ev=0x089d5f2e _ZN11CSyncClientD2Ev=0x09031c80 _ZN28CtemicbluetoothserviceClientD2Ev=0x0922de90 _ZN14CMostSubSystemD2Ev=0x089ed970 _ZTV29CtemicbluetoothmostdeviceCtrl=0x0971e140 _ZN29CtemicbluetoothmostdeviceCtrlD1Ev=0x089d21fc _ZN29CtemicbluetoothmostdeviceCtrlD0Ev=0x089d1f0c _ZdlPv=0x0807e414 _ZN17CBluetoothPendingC1Ev=0x089cd4e0 _ZN17CBluetoothPendingD1Ev=0x089cd504 _ZN25CtemicbluetoothDeviceInfoD1Ev=0x089d5ca4 _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN14CMostSubSystemC2EPKc=0x089ed9b4 _ZN23CtemicbluetoothListenerC2Ev=0x089d0848 _ZN28CtemicbluetoothserviceClientC2Ev=0x0922de6c _ZN11CSyncClientC2Ev=0x09031c5c _ZN29CtemicbluetoothmostdeviceCtrlC1EPKc=0x089d2864 _ZN22CTemicBTConnectionListC1Ev=0x089d66a0 _ZN21CBluetoothPendingListC1Ei=0x089d25e4 _ZN26CBluetoothServiceInstancesC1Ev=0x089d0860 _ZN21CBluetoothDeviceClassC1Ei=0x089d5f80 _ZN12CHBMutexPairC1Eii=0x080847d8 _ZN13CHBStringListC1Ev=0x080642b0 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN21CBluetoothDeviceClassC1ERK12CMostPayload=0x089d5f3c */
#include "CtemicbluetoothmostdeviceCtrl.h"

extern const char profileNotFound[] __asm__("s_0971f94c");
extern const char serviceMapped[] __asm__("s_0971f9bc");
extern const char serviceNotFound[] __asm__("s_0971fa34");
extern const char uuidFormat[] __asm__("s_0971fa88");
extern const char serviceConverted[] __asm__("s_0971fa90");
extern const char convertedFound[] __asm__("s_0971fb64");
extern const char convertedNotFound[] __asm__("s_0971faf4");
extern const char notConverted[] __asm__("s_0971fbe4");
void *hbMemset(void *p, int value, unsigned size) __asm__("FUN_0804b7cc");
int hbStrcmp(const char *a, const char *b) __asm__("FUN_0804bcd4");
int hbStrlen(const char *s) __asm__("FUN_0804cc08");
int hbSscanf(const char *s, const char *fmt, ...) __asm__("FUN_0804b4d8");

struct CBluetoothServiceName {
    const char *m_name;
    const char *m_service;
    const char *m_profile;
    const char *m_group;
    unsigned char m_uuid[4];
};

extern const CBluetoothServiceName serviceNames[] __asm__("d_09722cac");

void CtemicbluetoothmostdeviceCtrl::createServiceListStream(CMostPayload &payload, const CBluetoothProfileEntry *profiles, unsigned profileCount, const char *const *services, unsigned serviceCount)
{
    CHBTrace trace(&bluetoothTrace);
    payload.clear();
    if (!services)
        return;
    unsigned char version[2] = { 0, 0 };
    unsigned written = 0;
    unsigned j;
    for (unsigned i = 0; i < serviceCount && written < payload.capacity() / 4; i++) {
        for (j = 0; j < 22; j++) {
            if (serviceNames[j].m_profile && hbStrcmp(services[i], serviceNames[j].m_profile) == 0) {
                payload.append(serviceNames[j].m_uuid, 2);
                unsigned k;
                for (k = 0; k < profileCount; k++) {
                    if (profiles && hbStrcmp(serviceNames[j].m_group, profiles[k].m_name) == 0) {
                        version[0] = profiles[k].m_version >> 8;
                        version[1] = profiles[k].m_version;
                        break;
                    }
                }
                if (k == profileCount) {
                    trace.warning(profileNotFound, serviceNames[j].m_group, services[i]);
                    hbMemset(version, 0, sizeof(version));
                }
                payload.append(version, sizeof(version));
                written++;
                trace.info(serviceMapped, services[i], serviceNames[j].m_uuid[0], serviceNames[j].m_uuid[1], version[0], version[1]);
                break;
            }
        }
        if (j == 22) {
            trace.warning(serviceNotFound, services[i]);
            unsigned char uuid[16];
            int value;
            int length = hbStrlen(services[i]);
            hbMemset(uuid, 0, sizeof(uuid));
            bool converted = false;
            if (length == 6 && hbSscanf(services[i], uuidFormat, &value) == 1) {
                uuid[0] = (unsigned short)value >> 8;
                uuid[1] = value;
                trace.info(serviceConverted, services[i], uuid[0], uuid[1]);
                converted = true;
            }
            if (converted) {
                payload.append(uuid, 2);
                unsigned k;
                for (k = 0; k < profileCount; k++) {
                    if (profiles && hbStrcmp(services[i], profiles[k].m_name) == 0) {
                        version[0] = profiles[k].m_version >> 8;
                        version[1] = profiles[k].m_version;
                        trace.info(convertedFound, services[i], version[0], version[1]);
                        break;
                    }
                }
                if (k == profileCount) {
                    trace.warning(convertedNotFound, services[i]);
                    hbMemset(version, 0, sizeof(version));
                }
                payload.append(version, sizeof(version));
                written++;
            } else {
                trace.warning(notConverted, services[i]);
            }
        }
    }
}
