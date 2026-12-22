/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN12CNavPositionC1Ev=0x0833c870 _ZN17CNavLocationEntryC1Ev=0x08340884 _ZN17CNavLocationEntryD1Ev=0x08340920 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationD1Ev=0x080ff20c _ZN13CNavValueListC1Ev=0x08141658 _ZN13CNavValueListD1Ev=0x08100ca8 _ZN9CNavRouteC1Ev=0x0833eed4 _ZN9CNavRouteC1ERK14CNavRoutePoint=0x0833ef78 _ZN9CNavRouteD1Ev=0x0833edd4 _ZN15CNavRouteRecordC1Ev=0x08569e24 _ZN15CNavRouteRecordD1Ev=0x08569dd8 _ZN19CNavLocationDetailsC1Ev=0x08345418 _ZN19CNavLocationDetailsC1ERKS_=0x083453cc _ZN19CNavLocationDetailsD1Ev=0x08112304 _ZN15CNavRouteOptionC1Ev=0x0833d098 _ZN15CNavRouteOptionD1Ev=0x0833d48c _ZN14CNavRoutePointC1Ev=0x0833f6c0 _ZN14CNavRoutePointD1Ev=0x0833f620 */
#include "CSPHNavTraceCtrl.h"

extern const CHBTraceInfo traceTraceAh __asm__("d_09ce1420");
extern const char sRestartRouteGuidance[] __asm__("s_09576eb4");
extern const char sStartRouteGuidance[] __asm__("s_09577128");


void TraceAh::requestRG_RestartRouteGuidanceAfterReboot()
{
    CHBTrace trace(&traceTraceAh);
    if (trace.isEnabled(64))
        trace.debug(sRestartRouteGuidance);
    m_ctrl->m_navAppProxy->requestRG_RestartRouteGuidance(m_listener, CNavRoute(), 1);
}

void TraceAh::requestRG_StartRouteGuidance(const CSegmentId &segmentId, const CHmiRouteOption &option)
{
    CHBTrace trace(&traceTraceAh);
    if (trace.isEnabled(64))
        trace.debug(sStartRouteGuidance, segmentId.toString().c_str());
    CNavLocation location;
    location.addSegment(segmentId.toString());
    CNavLocationDetails details;
    details.setLocation(location);
    CNavRouteOption routeOption;
    option.convert(routeOption);
    CNavRoutePoint point;
    point.m_details = details;
    point.m_option = routeOption;
    point.m_active = 1;
    CNavRoute route(point);
    m_ctrl->m_navAppProxy->requestRG_StartRouteGuidance(route);
}
