/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CPersistencePresCtrl.h"

extern const CHBTraceInfo traceAnyError __asm__("d_09d02f78");
extern const CHBTraceInfo traceEvent __asm__("d_09d02f84");
extern const char textAnyError[] __asm__("s_096b2d7c");
extern const char textTransaction[] __asm__("s_096b2d9c");
extern const char textTimeout[] __asm__("s_096b2dd4");
extern const char textCorrupt[] __asm__("s_096b2e0c");
extern const char textEvent[] __asm__("s_096b2e40");
extern const char textConnected[] __asm__("s_096b2e5c");
extern const char textDisconnected[] __asm__("s_096b2e70");
extern const char textStatus[] __asm__("s_096b2e88");
extern const char textUnknownReason[] __asm__("s_096b2e98");

void CRACPresCtrl::processAnyError(const CHBLogDevInfoEvent *event)
{
    CHBTrace trace(&traceAnyError);
    trace.info(textAnyError);
    switch (event->reason()) {
    case 4:
    case 14:
        trace.warning(textTransaction);
        break;
    case 8:
    case 9:
    case 10:
        trace.warning(textTimeout);
        break;
    default:
        trace.warning(textCorrupt);
        break;
    }
    processResponse(event, 5);
}

void CRACPresCtrl::processEvent(const CHBLogDevInfoEvent *event)
{
    CHBTrace trace(&traceEvent);
    trace.info(textEvent);
    switch (event->reason()) {
    case 11:
        trace.info(textConnected);
        m_device->remoteAccess()->attach(this);
        break;
    case 12:
        trace.info(textDisconnected);
        m_device->remoteAccess()->detach();
        break;
    case 1:
    case 7:
        trace.info(textStatus);
        processResponse(event, 0);
        break;
    default:
        trace.warning(textUnknownReason, event->reason());
        processAnyError(event);
        break;
    }
}
