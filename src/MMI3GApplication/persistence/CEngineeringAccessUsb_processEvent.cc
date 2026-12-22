/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CEngineeringAccess.h"

extern const CHBTraceInfo tiUsbProcessEvent __asm__("d_09d043a8");

void CEngineeringAccessUsb::processEvent(const SEngineeringEvent &event)
{
    CHBTrace trace(&tiUsbProcessEvent);
    m_result = 4;
    switch (event.m_type) {
    case 0x200:
        processDeviceInfo(event);
        break;
    case 0x201:
        respondTimeout(eventToken(event.m_proxy, event.m_code));
        break;
    case 0x203:
        respondDisconnected(eventToken(event.m_proxy, event.m_code));
        break;
    case 0x202:
    case 0x205:
        break;
    default:
        respondError(eventToken(event.m_proxy, event.m_code));
        break;
    }
}
