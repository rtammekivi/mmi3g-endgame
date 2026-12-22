/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN12CNavLocationC1EPK13SNavLDElement=0x0834433c _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN15CNavRouteOptionC1Ev=0x0833d098 _ZN15CNavRouteOptionC1Ei=0x0833d210 _ZN15CNavRouteOptionD1Ev=0x0833d48c _ZN17CNavLocationEntryC1Ev=0x08340884 _ZN17CNavLocationEntryD1Ev=0x08340920 _ZN19CNavLocationDetailsC1ERK12CNavLocationRK9CHBString=0x08345384 _ZN19CNavLocationDetailsC1ERKS_=0x083453cc _ZN19CNavLocationDetailsC1Ev=0x08345418 _ZN19CNavLocationDetailsD1Ev=0x08112304 _ZN9CNavRouteC1ERKS_=0x0833ee94 _ZN9CNavRouteC1Ev=0x0833eed4 _ZN9CNavRouteD1Ev=0x0833edd4 _ZN9CNavRouteC1ERK19CNavLocationDetailsRK15CNavRouteOption=0x0833ef10 _ZN17CGNavAppPoiReaderC1ERK22CGNavAppPoiSegmentList=0x083354e4 _ZN19CGNavAppPoiPositionC1Ev=0x083354a0 */
#include "CGNavAppCtrl.h"

extern const char s_setRGPOIOnRouteListNumberOfSegments[] __asm__("s_093f07b0");
extern const char s_adRDETALocation[] __asm__("s_093f07e4");
extern const char s_empty[] __asm__("s_093ec9d0");
extern const char s_format[] __asm__("s_093f07e0");
extern const CHBTraceInfo traceInterfaceSGNavAppRGOUT __asm__("d_09a6ce38");

void CGNavAppCtrl::setRG_POIOnRouteList(const CGNavAppPoiSegmentList &segments)
{
    CHBTrace trace(&traceInterfaceSGNavAppRGOUT);
    if (trace.isEnabled(8)) {
        if (trace.isEnabled(64))
            trace.debug(s_setRGPOIOnRouteListNumberOfSegments, segments.count());
        CGNavAppPoiReader reader(segments);
        int i = 0;
        CGNavAppPoiPosition position;
        int lastSegment = -1;
        for (; reader.next(position); i++) {
            CNavLocationDetails poi;
            position.getPoi(poi);
            trace.info(s_adRDETALocation, position.m_segment != lastSegment ? s_empty : s_format, i, poi.getName().c_str(), position.m_airDistance, position.m_data->m_roadDistance, position.m_data->m_arrivalTime, poi.toString().c_str());
            lastSegment = position.m_segment;
        }
    }
    m_stub.setRG_POIOnRouteList(segments);
}
