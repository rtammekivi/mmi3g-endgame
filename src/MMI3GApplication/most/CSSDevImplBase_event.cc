/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CSSDevImpl.h"

extern const CHBTraceInfo syncSourceBaseTrace __asm__("d_09a760a4");
extern const char processEventText[] __asm__("s_0940e628");

void CSSDevImplBase::processEvent(const CSyncSourceEvent &event)
{
    CHBTrace trace(&syncSourceBaseTrace);
    trace.info(processEventText, event.m_message.m_functionId, event.m_message.m_opType);
    switch (event.m_message.m_functionId) {
    case 0x100:
        processSourceInfo(event);
        break;
    case 0x101:
        processAllocate(event);
        break;
    case 0x102:
        processDeAllocate(event);
        break;
    case 0x104:
        processSourceName(event);
        break;
    case 0x105:
        processSourceConnect(event);
        break;
    case 0x106:
        processSourceDisConnect(event);
        break;
    case 0xfe1:
        processExtAllocate(event);
        break;
    case 0xfe2:
        processExtDeAllocate(event);
        break;
    case 0xfe3:
        processExtSourceConnect(event);
        break;
    case 0xfe4:
        processExtSourceDisConnect(event);
        break;
    }
}
