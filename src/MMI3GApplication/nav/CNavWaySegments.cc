/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN15CNavWaySegmentsC1Ev=0x081631f0 _ZN19CNavWaySegmentItemsC1Ev=0x081631dc _ZN19CNavWaySegmentItemsC2Ev=0x081631dc _ZN17CNavIntersectionsC1Ev=0x080fe408 _ZN14CNavWaySegmentC1Ev=0x08162f10 _ZN17CNavRoadSegmentIdC1Ev=0x081b030c _ZN16CNavSegmentCardsC1Ev=0x0815d990 _ZN16CNavSegmentCardsD1Ev=0x0815d798 _ZTV14CNavWaySegment=0x093cb040 _ZTV14CNavWayDetails=0x093cb020 _ZN17CNavRoadSegmentIdC1ERKS_=0x081b034c _ZN14CNavWayDetailsC1Ev=0x0815d93c _ZN14CNavWayDetailsC1ERKS_=0x08163a50 _ZN14CNavWaySegmentC1ERKS_=0x08163ac0 _ZN14CNavWaySegmentD1Ev=0x08052bb4 _ZN15CNavWayPositionC1ERKS_=0x08340424 _ZN12CNavWaySignsC1ERKS_=0x08163a24 _ZN12CNavWayIconsC1ERKS_=0x0833ff3c _ZN16CNavIntersectionC1Ev=0x0833b408 _ZN16CNavIntersectionD1Ev=0x0833b30c _ZN15CNavSegmentCardC1Ev=0x0833891c _ZN15CNavSegmentCardC1ERK17CNavRoadSegmentIdbiiii=0x083389d8 _ZN15CNavSegmentCardD1Ev=0x08338b08 */
#include "CGNavRTX.h"

#define TRACE_INFO(args) \
    do { \
        trace.info args; \
    } while (0)

extern const CHBTraceInfo s_trace __asm__("d_09a6dcb0");
extern const CHBTraceInfo s_traceList __asm__("d_09a6dc98");
extern const char s_needToLoadIntersections_last_segment_reached_no[] __asm__("s_09400978");
extern const char s_needToLoadIntersections_check_Position_state_is[] __asm__("s_094009c4");
extern const char s_getFirstIntersectionSeg_no_segments_in_List[] __asm__("s_09400a08");
extern const char s_getLastIntersectionSeg_no_segments_in_List[] __asm__("s_09400a3c");
extern const char s_format[] __asm__("s_09400a6c");
extern const char s_NavRSCAccessor_SegmentList_size_Position_is[] __asm__("s_09400ab0");
extern const char s_N_ID_L_Range_Start[] __asm__("s_09400ae8");
extern const char s_CGNavRouteSegmentCardAccessor_buildSegmentCard_W[] __asm__("s_09400b4c");

class CSPNavFeatures {
public:
    static CSPNavFeatures *instance() __asm__("FUN_0818228c");
    virtual void unused0();
    virtual void unused1();
    virtual bool isDrivenLeft();
};

CNavWayDetails::CNavWayDetails(const CNavWayDetails &other)
    : m_type(other.m_type), m_name(other.m_name), m_position(other.m_position), m_length(other.m_length), m_time(other.m_time), m_signs(other.m_signs), m_direction(other.m_direction), m_icons(other.m_icons)
{
}

bool CNavWayDetails::operator==(const CNavWayDetails &other) const
{
    return m_type == other.m_type && m_name == other.m_name && m_length == other.m_length && m_time == other.m_time && m_signs == other.m_signs && m_direction == other.m_direction && m_icons == other.m_icons;
}

CNavWaySegment::CNavWaySegment()
    : m_index(-1), m_type(0), m_isToll(-1), m_firstIndex(-1), m_lastIndex(-1), m_distance(0), m_remaining(0)
{
}

CNavWaySegment::CNavWaySegment(const CNavWaySegment &other)
    : m_id(other.m_id), m_index(other.m_index), m_firstId(other.m_firstId), m_lastId(other.m_lastId), m_type(other.m_type), m_isToll(other.m_isToll), m_firstIndex(other.m_firstIndex), m_lastIndex(other.m_lastIndex), m_distance(other.m_distance), m_remaining(other.m_remaining), m_details(other.m_details)
{
}

bool CNavWaySegment::operator==(const CNavWaySegment &other) const
{
    return isToll() == other.isToll() && m_id == other.m_id && m_firstId == other.m_firstId && m_lastId == other.m_lastId && m_type == other.m_type && m_index == other.m_index && m_firstIndex == other.m_firstIndex && m_lastIndex == other.m_lastIndex && m_distance == other.m_distance && m_remaining == other.m_remaining && m_details == other.m_details;
}

int CNavWaySegments::find(int distance) const
{
    int index = m_segments.count();
    while (index > 0) {
        index--;
        if (distance <= m_segments.at(index).m_remaining)
            break;
    }
    return index;
}

int CNavWaySegments::lengthAt(int index) const
{
    int length = 0;
    if (index < 0)
        index = 0;
    if (index >= m_segments.count())
        index = m_segments.count() - 1;
    if (m_segments.count())
        length = m_segments.at(index).m_details.m_length;
    return length;
}

CNavIntersection CNavWaySegments::firstIntersection() const
{
    CHBTrace trace(&s_trace);
    CNavIntersection intersection;
    if (m_departures.count() > 2)
        intersection = m_departures[m_departures.count() - 3];
    else if (trace.isEnabled(32))
        trace.notice(s_getFirstIntersectionSeg_no_segments_in_List);
    return intersection;
}

CNavIntersection CNavWaySegments::lastIntersection() const
{
    CHBTrace trace(&s_trace);
    CNavIntersection intersection;
    if (m_arrivals.count() > 0)
        intersection = m_arrivals.last();
    else if (trace.isEnabled(32))
        trace.notice(s_getLastIntersectionSeg_no_segments_in_List);
    return intersection;
}

CNavSegmentCard CNavWaySegments::card(int index) const
{
    CHBTrace trace(&s_trace);
    CNavSegmentCard card;
    if (index < m_segments.count() && index >= 0) {
        CNavWaySegment segment(m_segments.at(index));
        if (trace.isEnabled(8)) {
            CHBString text;
            segment.m_id.toString(text);
            trace.info(s_CGNavRouteSegmentCardAccessor_buildSegmentCard_W, text.c_str(), segment.m_index, segment.m_firstIndex, segment.m_lastIndex);
        }
        card = CNavSegmentCard(segment.m_id, m_isDrivenLeft, segment.m_index, segment.m_firstIndex, segment.m_lastIndex, segment.m_type);
    }
    return card;
}

CNavSegmentCard CNavWaySegments::at(int index) const
{
    CNavSegmentCard result;
    if (index < 0)
        index = 0;
    if (index >= m_segments.count())
        index = m_segments.count() - 1;
    if (m_segments.count())
        result = card(index);
    else
        result = CNavSegmentCard();
    return result;
}

int CNavWaySegments::checkIntersections(int direction, int index, int isForward) const
{
    int state = 2;
    CHBTrace trace(&s_trace);
    if (m_level != 66 || !m_segments.count())
        return 2;
    if (index < 0)
        index = 0;
    if (index >= m_segments.count())
        index = m_segments.count() - 1;
    switch (direction) {
    case 2:
        index++;
        break;
    case 3:
        index--;
        break;
    }
    if (index < 0)
        index = 0;
    if (index >= m_segments.count())
        index = m_segments.count() - 1;
    int isLoadable = (direction == 1 || direction == 2) && isForward == 1;
    if (isLoadable) {
        if (index > m_segments.m_lastLoaded)
            state = 1;
    }
    int isComplete = (direction == 1 || direction == 2) && !isForward;
    if (isComplete && index > m_segments.m_lastLoaded) {
        if (trace.isEnabled(2))
            trace.critical(s_needToLoadIntersections_last_segment_reached_no);
        state = 0;
    }
    if (direction == 3 && index < m_segments.m_firstLoaded)
        state = 1;
    TRACE_INFO((s_needToLoadIntersections_check_Position_state_is, index, direction, state));
    return state;
}

CNavRoadSegmentId CNavWaySegments::segmentId(const int &index, const int &isFirst) const
{
    int found = -1;
    CNavWaySegment segment;
    for (int i = 0; i < m_segments.count(); i++) {
        segment = m_segments.at(i);
        if (segment.m_type == m_level) {
            if ((isFirst == 1 && segment.m_firstIndex == index) || (isFirst == 0 && segment.m_lastIndex == index)) {
                found = i;
                break;
            }
        }
    }
    if (found == -1)
        return CNavRoadSegmentId();
    if (!isFirst && m_segments.at(found).m_type == 68)
        return m_segments.at(found).m_lastId;
    return m_segments.at(found).m_firstId;
}

CNavSegmentCards CNavWaySegments::toCards() const
{
    CNavSegmentCards cards;
    if (m_segments.count() > 0) {
        cards.resize(m_segments.count());
        for (int i = 0; i < m_segments.count(); i++)
            cards.append(m_segments.at(i).m_details);
    } else {
        cards = CNavSegmentCards();
    }
    return cards;
}

int CNavWaySegments::add(const CNavWaySegment &segment, int index)
{
    int count = m_segments.count();
    int isKnown = 0;
    CNavWaySegment current;
    while (index < count) {
        current = m_segments.at(index);
        if (current == segment) {
            isKnown = 1;
            break;
        }
        if (current.m_remaining < segment.m_remaining)
            break;
        index++;
    }
    if (!isKnown) {
        if (count <= index) {
            m_segments.append(segment);
            index = 0;
        } else {
            m_segments.insert(index, 1, segment);
        }
    }
    return index;
}

CNavWaySegments::CNavWaySegments()
{
    m_1144[1] = 0;
    m_level = 0;
    m_1144[0] = 0;
    m_isDrivenLeft = CSPNavFeatures::instance()->isDrivenLeft();
}

void CNavWaySegments::trace(int position) const
{
    CHBTrace trace(&s_traceList);
    if (trace.isEnabled(8)) {
        int i = 0;
        CNavWaySegment segment;
        CHBString first;
        CHBString last;
        trace.info(s_format);
        trace.info(s_NavRSCAccessor_SegmentList_size_Position_is, m_segments.count(), position);
        for (; i < m_segments.count(); i++) {
            segment = m_segments.at(i);
            segment.m_firstId.toString(first);
            segment.m_lastId.toString(last);
            trace.info(s_N_ID_L_Range_Start, i, first.c_str(), last.c_str(), segment.m_type, segment.m_firstIndex, segment.m_lastIndex, segment.m_remaining, segment.m_details.m_name.c_str());
        }
        trace.info(s_format);
    }
}
