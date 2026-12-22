/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataD1Ev=0x0835cd58 _ZN13CMlDeviceListC1ERKS_=0x085f8598 _ZN13CMlDeviceListD1Ev=0x085f7dc8 */
#include "CEngineeringAccess.h"

extern const CHBTraceInfo tiSdReadBuffer __asm__("d_09d04378");
extern const char sReadBuffer[] __asm__("s_096d1158");
extern const char sNoDevice[] __asm__("s_096d0f6c");
extern const char sNotAvailable[] __asm__("s_096d1194");
extern const char sAvailable[] __asm__("s_096d11fc");
extern const char sCurrentlyNotAvailable[] __asm__("s_096d1250");
extern const char sPending[] __asm__("s_096d10b4");
extern const char sInvalidKey[] __asm__("s_096d12b0");

void CEngineeringAccessSd::requestReadBuffer(const long long &key)
{
    CHBTrace trace(&tiSdReadBuffer);
    trace.info(sReadBuffer, key);
    CPersistenceData data;
    m_result = 4;
    const long long id = key;
    switch (id) {
    case 0x190004: {
        CMlDeviceInfo *deviceInfo = m_deviceInfo;
        m_value = deviceInfo->m_devicesStatus;
        CMlDeviceList devices(deviceInfo->devices());
        if (m_value == 0) {
            m_result = 6;
            trace.info(sNoDevice);
        } else if (m_value == 2) {
            convertDevices(devices, data);
            m_result = 0;
        }
        break;
    }
    case 0x190002:
        if (m_deviceId == 0) {
            CMlDeviceInfo *deviceInfo = m_deviceInfo;
            m_value = deviceInfo->m_devicesStatus;
            CMlDeviceList devices(deviceInfo->devices());
            if (m_value == 0) {
                m_result = 6;
                trace.info(sNoDevice);
            } else if (m_value == 2) {
                m_deviceId = id;
                searchDeviceInfo(devices);
                return;
            }
        } else {
            m_result = 9;
        }
        break;
    case 0x190003:
        if (m_deviceId == 0) {
            CMlDeviceInfo *deviceInfo = m_deviceInfo;
            m_value = deviceInfo->m_devicesStatus;
            CMlDeviceList devices(deviceInfo->devices());
            if (m_value == 0) {
                m_result = 6;
                trace.info(sNoDevice);
            } else if (m_value == 2) {
                m_deviceId = id;
                searchDeviceInfo(devices);
                return;
            }
        } else {
            m_result = 9;
        }
        break;
    default:
        m_result = 2;
        break;
    }
    switch (m_result) {
    case 4:
        trace.info(sNotAvailable, key);
        break;
    case 0:
        trace.info(sAvailable, key);
        break;
    case 6:
        trace.info(sCurrentlyNotAvailable, key);
        break;
    case 9:
        trace.info(sPending);
        break;
    default:
        trace.info(sInvalidKey, key);
        break;
    }
    m_stub->responseReadBuffer(1, key, data, m_result);
}
