/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN12CNavPositionC1Ev=0x0833c870 _ZN17CNavLocationEntryC1Ev=0x08340884 _ZN17CNavLocationEntryD1Ev=0x08340920 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationD1Ev=0x080ff20c _ZN13CNavValueListC1Ev=0x08141658 _ZN13CNavValueListD1Ev=0x08100ca8 _ZN9CNavRouteC1Ev=0x0833eed4 _ZN9CNavRouteC1ERK14CNavRoutePoint=0x0833ef78 _ZN9CNavRouteD1Ev=0x0833edd4 _ZN15CNavRouteRecordC1Ev=0x08569e24 _ZN15CNavRouteRecordD1Ev=0x08569dd8 _ZN19CNavLocationDetailsC1Ev=0x08345418 _ZN19CNavLocationDetailsC1ERKS_=0x083453cc _ZN19CNavLocationDetailsD1Ev=0x08112304 _ZN15CNavRouteOptionC1Ev=0x0833d098 _ZN15CNavRouteOptionD1Ev=0x0833d48c _ZN14CNavRoutePointC1Ev=0x0833f6c0 _ZN14CNavRoutePointD1Ev=0x0833f620 */
#include "RouteMemoryAh.h"

extern const CHBTraceInfo traceRouteMemoryAh __asm__("d_09ce1408");
extern const CHBTraceInfo traceRouteMemoryAhResponse __asm__("d_09ce13fc");
extern const char sRequestRmRouteAdd[] __asm__("s_09576b68");
extern const char sResponseRmRouteGetResult[] __asm__("s_09576d70");


void RouteMemoryAh::requestRmRouteAdd(CSGNavRouteMemoryProxy *const &proxy, const CNavRoute &route, const CHBString &name)
{
    CHBTrace trace(&traceRouteMemoryAh);
    if (trace.isEnabled(64))
        trace.debug(sRequestRmRouteAdd, name.c_str(), route.toString().c_str());
    proxy->requestRmRouteAdd(m_listener, route, 0, 0, name, 0, -1);
}

void RouteMemoryAh::responseRmRouteGetResult(const int &resultCode, const CNavRoute &route)
{
    CHBTrace trace(&traceRouteMemoryAhResponse);
    if (trace.isEnabled(64))
        trace.debug(sResponseRmRouteGetResult, resultCode, route.toString().c_str());
    CNavRouteRecord record;
    record.setRoute(route);
    m_ctrl->responseRmRouteGetResult(resultCode, record);
}
