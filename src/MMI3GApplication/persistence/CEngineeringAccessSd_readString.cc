/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN13CMlDeviceListC1ERKS_=0x085f8598 _ZN13CMlDeviceListD1Ev=0x085f7dc8 */
#include "CEngineeringAccess.h"

extern const CHBTraceInfo tiSdReadString __asm__("d_09d0436c");
extern const char sReadString[] __asm__("s_096d0f30");
extern const char sNoDevice[] __asm__("s_096d0f6c");
extern const char sNotAvailable[] __asm__("s_096d0f90");
extern const char sAvailable[] __asm__("s_096d0ffc");
extern const char sCurrentlyNotAvailable[] __asm__("s_096d1054");
extern const char sPending[] __asm__("s_096d10b4");
extern const char sInvalidKey[] __asm__("s_096d1110");

static inline void respond(CSPHPersistenceStub *stub, const long long &key, const CHBString &text, const int &result)
{
    stub->responseReadString(1, key, text, result);
}

void CEngineeringAccessSd::requestReadString(const long long &key)
{
    CHBTrace trace(&tiSdReadString);
    trace.info(sReadString, key);
    CHBString text;
    m_result = 4;
    const long long id = key;
    switch (id) {
    case 0x190000:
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
    case 0x190001:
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
        if (trace.isEnabled(64))
            trace.debug(sNotAvailable, key, text.text());
        break;
    case 0:
        if (trace.isEnabled(64))
            trace.debug(sAvailable, key, text.text());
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
    respond(m_stub, key, text, m_result);
}
