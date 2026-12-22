/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataD1Ev=0x0835cd58 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CEngineeringAccess.h"

extern const CHBTraceInfo tiSdSearchDeviceInfo __asm__("d_09d0433c");
extern const char sFirstSlot[] __asm__("s_096d0e44");
extern const char sSecondSlot[] __asm__("s_096d0e4c");
extern const char sInvalidDevice[] __asm__("s_096d0e54");
extern const char sNoCard[] __asm__("s_096d0ec8");

void CEngineeringAccessSd::searchDeviceInfo(const CMlDeviceList &devices)
{
    CHBTrace trace(&tiSdSearchDeviceInfo);
    CHBString name;
    switch (m_deviceId) {
    case 0x190000:
    case 0x190002:
        name = sFirstSlot;
        break;
    case 0x190001:
    case 0x190003:
        name = sSecondSlot;
        break;
    default:
        trace.error(sInvalidDevice);
        m_deviceId = 0;
        return;
    }
    for (int i = 0; i < devices.size(); i++) {
        if (devices.at(i).m_name.find(name) != devices.at(i).m_name.end()) {
            m_deviceInfo->requestDevice(this, devices.at(i).m_name);
            return;
        }
    }
    switch (m_deviceId) {
    case 0x190000:
    case 0x190001:
        m_stub->responseReadString(1, m_deviceId, CHBString(sNoCard), 0);
        m_deviceId = 0;
        break;
    case 0x190002:
    case 0x190003: {
        CPersistenceData data;
        data.appendText(sNoCard);
        m_stub->responseReadBuffer(1, m_deviceId, data, 0);
        m_deviceId = 0;
        break;
    }
    default:
        trace.error(sInvalidDevice);
        m_deviceId = 0;
        return;
    }
}
