/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN18CNavSegmentKeyListC1Ev=0x0856a288 _ZN18CNavSegmentKeyListD1Ev=0x08563ce8 _ZN18CRouteListElementsC1Ev=0x08570018 _ZN18CRouteListElementsD1Ev=0x08574044 _ZN17CRouteListElementC1Ev=0x08570000 _ZN15CRouteCostEntryC1Ev=0x0833b408 _ZN15CRouteCostEntryD1Ev=0x0833b30c */
#include "CSPHNavAudiNG3Impl.h"

extern const CHBTraceInfo traceRouteUpdate __asm__("d_09ce093c");
extern const char s_routeUpdate[] __asm__("s_09566720");
extern const char s_routeSection[] __asm__("s_09565fac");
extern const char s_routeInvalid[] __asm__("s_0956674c");
extern const char s_addSegmentId[] __asm__("s_09566788");
extern const char s_currentSegmentFound[] __asm__("s_095667cc");
extern const char s_currentSegment[] __asm__("s_09566814");
extern const char s_segmentationStatus[] __asm__("s_0956685c");
extern const char s_routeEmpty[] __asm__("s_095668b0");

void CSPHNavAudiNG3Impl::onRouteUpdate(const CRouteCostList &route)
{
    CHBTrace trace(&traceRouteUpdate);
    if (trace.isEnabled(8)) {
        if (trace.isEnabled(64))
            trace.debug(s_routeUpdate);
        for (unsigned short i = 0; i < route.count(); i++) {
            if (trace.isEnabled(64))
                trace.debug(s_routeSection, i + 1, route.size(), route.at(i).toString().c_str());
        }
    }
    if (m_voice->routeStatus() != 2) {
        if (trace.isEnabled(64))
            trace.debug(s_routeInvalid);
    }
    int i;
    m_reachedDestination = route.count();
    CNavSegmentKeyList segments;
    for (i = 0; i < route.count(); i++) {
        CNavSegmentKey key;
        route.at(i).m_key.read(key);
        segments.append(key);
        if (trace.isEnabled(64))
            trace.debug(s_addSegmentId, key.m_0, key.m_4, key.m_8, key.m_12);
    }
    updateRouteSegments(segments);
    for (i = 0; i < route.count(); i++) {
        if (route.at(i).m_state != 5) {
            m_reachedDestination = i;
            if (trace.isEnabled(64))
                trace.debug(s_currentSegmentFound, m_reachedDestination);
            break;
        }
    }
    if (trace.isEnabled(64))
        trace.debug(s_currentSegment, m_reachedDestination);
    int status = 0;
    if (m_reachedDestination >= 0 && m_reachedDestination < route.count()) {
        status = route.at(m_reachedDestination).segmentationStatus();
        if (trace.isEnabled(64))
            trace.debug(s_segmentationStatus, m_reachedDestination, status);
    }
    if (m_originalCosts.count() == 0 && route.count() == 0) {
        if (trace.isEnabled(64))
            trace.debug(s_routeEmpty);
        return;
    }
    m_originalCosts = route;
    m_isCostPositionChanged = 1;
    checkRCCI();
    m_4488 = status;
    CRouteListElements elements;
    CRouteListElement element;
    CRouteCostEntry emptySection;
    buildRouteListElement(element, emptySection, 0);
    for (i = 0; i < (int)m_indexOfStartedDestination; i++)
        elements.append(element);
    for (i = 0; i < m_originalCosts.count(); i++) {
        buildRouteListElement(element, m_originalCosts.at(i), 0);
        elements.append(element);
    }
    updateRouteList(elements);
}
