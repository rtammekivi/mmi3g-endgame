/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN18CGNavAppAttributeKC1Ev=0x080fe408 _ZN18CGNavAppAttributeKD1Ev=0x080fe54c _ZN11CGSegmentIdC1Ev=0x081b030c _ZN11CGSegmentIdC1ERKS_=0x081b034c _ZN11CGSegmentIdD1Ev=0x081b0388 _ZN14CGRouteSegmentC1Ev=0x0833b408 _ZN14CGRouteSegmentD1Ev=0x0833b30c _ZN15CGRouteTreeNodeC1ERK14CGRouteSegmenti=0x08d87884 _ZN21CGRouteTrailCollectorC1Ev=0x08d86b6c _ZN21CGRouteTrailCollectorD1Ev=0x08d6946c _ZN27CGRouteDestinationCollectorC1Ev=0x08d86bc8 _ZN27CGRouteDestinationCollectorD1Ev=0x08d6c838 _ZN23CGRouteUnexpandedFinderC1Ei=0x08d86234 _ZN23CGRouteUnexpandedFinderD1Ev=0x08d6b7e4 _ZN17CGRouteNodeFinderC1ERK11CGSegmentId=0x08d86188 _ZN17CGRouteNodeFinderD1Ev=0x08d68b90 _ZN21CGRouteDistanceFinderC1Ei=0x08d863e4 _ZN21CGRouteDistanceFinderD1Ev=0x08d6b804 _ZN30CGRouteActualDestinationFinderC1Ei=0x08d86274 _ZN30CGRouteActualDestinationFinderD1Ev=0x08d6b9d0 _ZN7CHBListIP15CGRouteTreeNodeEixEi=0x0805f3e4 _ZN7CHBListI11CGSegmentIdEixEi=0x08d36dc0 _ZN7CHBListI11CGSegmentIdE6removeEii=0x08d38cd0 */
#include "CGNavDevRTSM_lists.h"
#include "CHBTrace.h"

enum { TRACE_DEBUG = 64 };

extern const CHBTraceInfo traceStatus __asm__("d_09d0f4e0");
extern const CHBTraceInfo traceInfo __asm__("d_09d0f4ec");
extern const char s_distanceToDestination[] __asm__("s_0983dea0");
extern const char s_sectionDistance[] __asm__("s_0983ded8");
extern const char s_setSectionDistance[] __asm__("s_0983defc");
extern const char s_setStreetDistance[] __asm__("s_0983df20");
extern const char s_newRouteSection[] __asm__("s_0983df44");
extern const char s_missingRoot[] __asm__("s_0983df68");
extern const char s_rootNode[] __asm__("s_0983df90");
extern const char s_level0[] __asm__("s_0983dfa8");
extern const char s_trailSections[] __asm__("s_0983e3a4");
extern const char s_foundTrails[] __asm__("s_0983e3cc");

enum { FUNCTION_ROUTE_SECTIONS = 3952 };
enum { VALUE_NODE_TYPE = 33, VALUE_ROUTE_HANDLE = 128 };

void CGNavDevRTSM::onDistanceToDestination()
{
    CHBTrace trace(&traceStatus);
    m_distanceToDestination = application()->m_most.m_navigation->distanceToDestination()->distance().value();
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_distanceToDestination, m_distanceToDestination);
    application()->onDistanceToDestination(m_distanceToDestination);
    CGRouteDistanceFinder finder(m_distanceToDestination);
    m_root.accept(finder);
    if (finder.m_isFinished == 1) {
        if (finder.m_section) {
            int distance = 0;
            if (m_distanceToDestination > 0)
                distance = m_distanceToDestination - finder.m_section->remainingDistance();
            else if (m_distanceToDestination)
                distance = finder.m_section->distance() - finder.m_section->remainingDistance();
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(s_sectionDistance, m_distanceToDestination, finder.m_section->distance(),
                            finder.m_section->remainingDistance());
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(s_setSectionDistance, distance);
            application()->onDistanceToSection(distance);
        }
        if (finder.m_street) {
            int distance;
            if (m_distanceToDestination >= 0)
                distance = m_distanceToDestination - finder.m_street->remainingDistance();
            else
                distance = finder.m_street->distance() - finder.m_street->remainingDistance();
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(s_setStreetDistance, distance);
            application()->onDistanceToStreet(distance);
        }
    }
}

void CGNavDevRTSM::onNewRouteSection()
{
    CHBTrace trace(&traceStatus);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_newRouteSection);
    if (state() <= STATE_GET_ROOT_NODE) {
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_missingRoot);
        return;
    }
    CGRouteDistanceFinder finder(application()->m_most.m_navigation->newRouteSection()->distance().value());
    m_root.accept(finder);
    if (finder.m_isFinished == 1) {
        application()->onActualDestinationIndex(finder.m_destinationIndex);
        application()->onActualSectionIndex(finder.m_sectionIndex);
        if (finder.m_section) {
            int distance = 0;
            if (m_distanceToDestination > 0)
                distance = m_distanceToDestination - finder.m_section->remainingDistance();
            else if (m_distanceToDestination)
                distance = finder.m_section->distance() - finder.m_section->remainingDistance();
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(s_sectionDistance, m_distanceToDestination, finder.m_section->distance(),
                            finder.m_section->remainingDistance());
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(s_setSectionDistance, distance);
            application()->onDistanceToSection(distance);
        }
        if (finder.m_street) {
            int distance;
            if (m_distanceToDestination >= 0)
                distance = m_distanceToDestination - finder.m_street->remainingDistance();
            else
                distance = finder.m_street->distance() - finder.m_street->remainingDistance();
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(s_setStreetDistance, distance);
            application()->onDistanceToStreet(distance);
        }
    }
}

void CGNavDevRTSM::receiveRootNode()
{
    CHBTrace trace(&traceInfo);
    int total = 0;
    int index = 0;
    application()->most().m_routeSections.receive(m_session, total, index, &m_sections, 1);
    m_root.setExpandable(m_sections[0].m_section.isExpandable());
    CGMostRouteSectionEntry &section = m_sections[0];
    m_root.m_segment.m_id = section.m_id;
    CHBString text;
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_rootNode, m_root.m_segment.toString().c_str());
}

void CGNavDevRTSM::receiveLevel0()
{
    CHBTrace trace(&traceInfo);
    int total = 0;
    int index = 0;
    application()->most().m_routeSections.receive(m_session, total, index, &m_sections, 1);
    CGRouteSegment segment;
    for (int i = 0; i < m_sections.count(); i++) {
        segment.setExpandable(m_sections[i].m_section.isExpandable());
        segment.setId(m_sections[i].m_id);
        int level;
        m_sections[i].m_section.level(level);
        segment.setRouteType(level);
        m_sections[i].m_section.value(VALUE_ROUTE_HANDLE, segment.routeHandle());
        m_sections[i].m_section.value(VALUE_NODE_TYPE, segment.nodeType());
        m_root.append(new CGRouteTreeNode(segment, 0));
        CHBString text;
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_level0, i, segment.toString().c_str());
    }
}

void CGNavDevRTSM::onTrailSections()
{
    CHBTrace trace(&traceInfo);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_trailSections);
    if (receiveTrails()) {
        requestSections(1, findNode(m_trailsId), 0, 0, 0, 0, 0);
    } else {
        CGRouteTrailCollector collector;
        m_root.accept(collector);
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_foundTrails, collector.m_segments.count());
        application()->onTrails(collector.m_segments);
        CGRouteUnexpandedFinder finder(0);
        m_root.accept(finder);
        if (finder.m_isFound == 1 && !finder.m_node->m_children.count()) {
            finder.m_node->clearChildren();
            requestSections(1, finder.m_node, 1, 0, 0, 0, 0);
            m_trailId = finder.m_node->id();
            setState(STATE_GET_LEVEL1);
        } else {
            setState(STATE_LEVEL3_AVAILABLE);
            updateNextNode();
        }
    }
}
