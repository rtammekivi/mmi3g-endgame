/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CEngineeringAccess.h"

extern const CHBTraceInfo tiUsbWriteInt __asm__("d_09d043e4");
extern const char sInvalidKey[] __asm__("s_096d17d4");

void CEngineeringAccessUsb::requestWriteInt(const long long &key, const int &value)
{
    CHBTrace trace(&tiUsbWriteInt);
    switch (key) {
    case 0x180002:
        m_device.m_port = value;
        m_result = 0;
        break;
    case 0x180007:
        m_device.m_number = value;
        m_result = 0;
        break;
    default:
        trace.info(sInvalidKey);
        m_result = 2;
        break;
    }
    m_stub->responseWriteInt(1, key, m_result);
}
