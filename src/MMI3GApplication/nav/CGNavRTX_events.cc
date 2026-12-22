/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN17CNavRoadSegmentIdC1Ev=0x081b030c _ZN17CNavRoadSegmentIdD1Ev=0x081b0388 _ZN17CNavIntersectionsC1ERKS_=0x08100a54 _ZN17CNavIntersectionsD1Ev=0x080fe54c */
#include "CGNavRTX.h"

enum {
    EVENT_CALCULATED_SEGMENTS = 0x80000019,
    EVENT_ROUTE_STATE = 0xc0000000,
    EVENT_DISTANCE_TO_DESTINATION = 0xc0000005,
    EVENT_NAV_STATE = 0xc0000006,
    EVENT_SEGMENTS_COUNTRY = 0xc0000034,
    EVENT_SEGMENTS_ROAD = 0xc0000035,
    EVENT_SEGMENTS_JUNCTION = 0xc0000036,
    NO_REPLY = 0xffff
};

extern const CHBTraceInfo s_events __asm__("d_09a6dc44");
extern const char s_processEvent_got_segments_moreAvail[] __asm__("s_094005d4");
extern const char s_RTX_processEvent_car_pos_update_inserted_segment[] __asm__("s_09400604");
extern const char s_RTX_processEvent_iterator_shifted[] __asm__("s_0940063c");

void CGNavRTX::onEvent(const CSGNavAppNotificationEvent &event)
{
    CHBTrace trace(&s_events);
    int reply = NO_REPLY;
    switch (event.m_id) {
    case EVENT_NAV_STATE:
        if (m_proxy->getETC_NavState() == 2)
            setStatus(1);
        break;
    case EVENT_DISTANCE_TO_DESTINATION:
        requestSegments();
        break;
    case EVENT_ROUTE_STATE:
        onRouteState(m_proxy->getRG_RouteState());
        break;
    case EVENT_SEGMENTS_COUNTRY:
        if (getStatus() == 1) {
            m_roads.build(m_proxy->getRRD_CountrySegments());
            if (findCurrentSegment(m_proxy->getRRD_CountrySegments()) == 1)
                sendSegmentation();
            if (CNavRoadSegmentId() == m_currentId)
                reply = 0;
            else
                reply = 3;
        } else {
            m_isUpdatePending = 1;
        }
        break;
    case EVENT_SEGMENTS_ROAD:
        reply = 1;
        m_roads.build(m_proxy->getRRD_RoadSegments());
        m_roadRanges.clear();
        sendRoadSegments();
        break;
    case EVENT_SEGMENTS_JUNCTION:
        reply = 2;
        m_roads.build(m_proxy->getRRD_JunctionSegments());
        m_roadRanges.clear();
        sendRoadSegments();
        break;
    case EVENT_CALCULATED_SEGMENTS: {
        CNavIntersections intersections(m_proxy->getRRD_Intersections());
        m_isMoreAvailable = m_proxy->getRRD_IsMoreAvailable();
        int count = intersections.count();
        if (trace.isEnabled(32))
            trace.notice(s_processEvent_got_segments_moreAvail, count, m_isMoreAvailable);
        if (count) {
            int index = m_3372 == -1 ? m_way.index() : m_3372;
            int position = m_ways.update(intersections, index, m_road.segmentId(), m_3340, m_1200, m_ranges.count());
            m_1200 = 0;
            if (m_3372 == -1) {
                m_way.setIndex(position);
            } else {
                TRACE_DEBUG((s_RTX_processEvent_car_pos_update_inserted_segment, count));
                if (m_ranges.count() + m_roadRanges.count() > 0) {
                    TRACE_DEBUG((s_RTX_processEvent_iterator_shifted));
                    m_way.setIndex(m_way.index() + count);
                }
                m_3372 = -1;
            }
        }
        reply = EVENT_CALCULATED_SEGMENTS;
        break;
    }
    }
    if (reply != NO_REPLY)
        m_queue.onReply(2, -8, reply);
}
