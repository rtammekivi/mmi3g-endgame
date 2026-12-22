/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-gcse -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CMOSTInfoPresCtrl.h"

extern const CHBTraceInfo traceNetBlockEvent __asm__("d_09d01a78");
extern const char textUnexpectedEvent[] __asm__("s_096a6304");

void CMOSTInfoPresCtrl::processNetBlockEvent(const CEventMessage *msg)
{
    CHBTrace trace(&traceNetBlockEvent);
    switch (msg->m_id) {
    case 0xc0000000:
        processNodeCount();
        break;
    case 0xc0000001:
        processCommunicationState();
        break;
    case 0xc0000002:
        processDeviceInfoGeneral();
        break;
    case 0x80000000:
        processDeviceInfo();
        break;
    default:
        trace.warning(textUnexpectedEvent, msg->m_id);
        break;
    }
}
