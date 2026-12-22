/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CEngineeringAccess.h"

extern const long long deviceInfoEvent __asm__("d_096d1810");
extern const CHBTraceInfo tiUsbReadString __asm__("d_09d043c0");

void CEngineeringAccessUsb::requestReadString(const long long &key)
{
    CHBTrace trace(&tiUsbReadString);
    switch (key) {
    case 0x180001:
        m_token = ((long long)(int)m_deviceInfo << 32) + deviceInfoEvent;
        m_request.m_key = key;
        m_request.m_type = 4;
        m_requests.append(m_token, m_request);
        m_deviceInfo->attach(0x80000001, this);
        m_deviceInfo->request();
        break;
    default:
        m_result = 2;
        respondReadString(key);
        break;
    }
}
