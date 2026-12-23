/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN18CGNavAppAttributeKC1Ev=0x080fe408 _ZN18CGNavAppAttributeKD1Ev=0x080fe54c _ZN11CGSegmentIdC1Ev=0x081b030c _ZN11CGSegmentIdC1ERKS_=0x081b034c _ZN11CGSegmentIdD1Ev=0x081b0388 _ZN14CGRouteSegmentC1Ev=0x0833b408 _ZN14CGRouteSegmentD1Ev=0x0833b30c _ZN15CGRouteTreeNodeC1ERK14CGRouteSegmenti=0x08d87884 _ZN21CGRouteTrailCollectorC1Ev=0x08d86b6c _ZN21CGRouteTrailCollectorD1Ev=0x08d6946c _ZN27CGRouteDestinationCollectorC1Ev=0x08d86bc8 _ZN27CGRouteDestinationCollectorD1Ev=0x08d6c838 _ZN23CGRouteUnexpandedFinderC1Ei=0x08d86234 _ZN23CGRouteUnexpandedFinderD1Ev=0x08d6b7e4 _ZN17CGRouteNodeFinderC1ERK11CGSegmentId=0x08d86188 _ZN17CGRouteNodeFinderD1Ev=0x08d68b90 _ZN21CGRouteDistanceFinderC1Ei=0x08d863e4 _ZN21CGRouteDistanceFinderD1Ev=0x08d6b804 _ZN30CGRouteActualDestinationFinderC1Ei=0x08d86274 _ZN30CGRouteActualDestinationFinderD1Ev=0x08d6b9d0 _ZN7CHBListIP15CGRouteTreeNodeEixEi=0x0805f3e4 _ZN7CHBListI11CGSegmentIdEixEi=0x08d36dc0 _ZN7CHBListI11CGSegmentIdE6removeEii=0x08d38cd0 _ZN13CGCoordinatesC1ERKiS1_=0x080c0750 _ZN13CGCoordinatesD1Ev=0x0834043a _ZN17CGRouteLevel3ListC1Ev=0x08d85154 _ZN16CGRouteLevelListC1Ei=0x08d85424 _ZN19CGRouteLevel3FinderC1Ev=0x08d86294 _ZN19CGRouteLevel3FinderD1Ev=0x08d6b6cc _ZN18CGRouteLevelFinderC1Ei=0x08d8632c _ZN18CGRouteLevelFinderD1Ev=0x08d6b6ac _ZN15CGRouteTreeNodeD1Ev=0x08d878cc */
#include "CGNavDevRTSM_lists.h"
#include "CHBTrace.h"

enum { TRACE_DEBUG = 64 };

extern const CHBTraceInfo traceInfo __asm__("d_09d0f4ec");
extern const char s_level1[] __asm__("s_0983e370");
extern const char s_trail[] __asm__("s_0983e38c");

enum { FLAG_MORE_SECTIONS = 32 };
enum { POSITION_START = 20, POSITION_END = 21 };
enum {
    VALUE_TIME_ZONE = 32,
    VALUE_NODE_TYPE = 33,
    VALUE_ROUTE_HANDLE = 128,
    VALUE_LANGUAGE = 130,
    VALUE_ROAD_CLASS = 131,
    VALUE_COUNTRY = 132,
    VALUE_STATE = 133,
    VALUE_RESTRICTIONS = 140
};

int CGNavDevRTSM::receiveLevel1()
{
    CHBTrace trace(&traceInfo);
    int total = 0;
    int time = 0;
    int flags = 0;
    application()->most().m_routeSections.receive(m_session, total, flags, &m_sections, 1);
    CGRouteSegment segment;
    CGRouteTreeNode *node = findNode(m_trailId);
    int first = 0;
    if (node && node->m_children.count() > 0)
        first = 1;
    for (int i = first; i < m_sections.count(); i++) {
        segment.setExpandable(m_sections[i].m_section.isExpandable());
        segment.setId(m_sections[i].m_id);
        int level;
        m_sections[i].m_section.level(level);
        segment.setRouteType(level);
        m_sections[i].m_section.value(VALUE_ROUTE_HANDLE, segment.m_routeHandle);
        m_sections[i].eta(segment.m_eta, time);
        m_sections[i].status(segment.m_street, segment.m_distance, segment.m_remainingDistance, segment.m_status, segment.m_isExpandable);
        m_sections[i].m_section.value(VALUE_NODE_TYPE, segment.m_nodeType);
        m_sections[i].m_section.value(VALUE_TIME_ZONE, segment.m_timeZone);
        m_sections[i].m_section.value(VALUE_RESTRICTIONS, segment.m_restrictions);
        int longitude = 0;
        int latitude = 0;
        m_sections[i].position(POSITION_START, longitude, latitude);
        segment.m_start = CGCoordinates(longitude, latitude);
        m_sections[i].position(POSITION_END, longitude, latitude);
        segment.m_end = CGCoordinates(longitude, latitude);
        if (node)
            node->addChild(new CGRouteTreeNode(segment, 1));
        CHBString text;
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_level1, i, segment.toString().c_str());
    }
    return (flags & FLAG_MORE_SECTIONS) > 0;
}

int CGNavDevRTSM::receiveTrails()
{
    CHBTrace trace(&traceInfo);
    int total = 0;
    int time = 0;
    int flags = 0;
    application()->most().m_routeSections.receive(m_session, total, flags, &m_sections, 1);
    CGRouteSegment segment;
    CGRouteTreeNode *node = findNode(m_trailsId);
    int first = 0;
    if (node && node->m_children.count() > 0)
        first = 1;
    for (int i = first; i < m_sections.count(); i++) {
        segment.setExpandable(m_sections[i].m_section.isExpandable());
        segment.setId(m_sections[i].m_id);
        int level;
        m_sections[i].m_section.level(level);
        segment.setRouteType(level);
        m_sections[i].m_section.value(VALUE_ROUTE_HANDLE, segment.m_routeHandle);
        m_sections[i].eta(segment.m_eta, time);
        m_sections[i].status(segment.m_street, segment.m_distance, segment.m_remainingDistance, segment.m_status, segment.m_isExpandable);
        m_sections[i].m_section.value(VALUE_NODE_TYPE, segment.m_nodeType);
        m_sections[i].m_section.value(VALUE_TIME_ZONE, segment.m_timeZone);
        m_sections[i].m_section.value(VALUE_RESTRICTIONS, segment.m_restrictions);
        int longitude = 0;
        int latitude = 0;
        m_sections[i].position(POSITION_START, longitude, latitude);
        segment.m_start = CGCoordinates(longitude, latitude);
        m_sections[i].position(POSITION_END, longitude, latitude);
        segment.m_end = CGCoordinates(longitude, latitude);
        m_sections[i].m_section.icon(segment.m_icon);
        if (node)
            node->addChild(new CGRouteTreeNode(segment, 1));
        CHBString text;
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_trail, i, segment.toString().c_str());
    }
    return (flags & FLAG_MORE_SECTIONS) > 0;
}
