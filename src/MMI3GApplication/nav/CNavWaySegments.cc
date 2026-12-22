/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN15CNavWaySegmentsC1Ev=0x081631f0 _ZN19CNavWaySegmentItemsC1Ev=0x081631dc _ZN19CNavWaySegmentItemsC2Ev=0x081631dc _ZN19CNavWaySegmentItemsC1ERKS_=0x08163d8c _ZN19CNavWaySegmentItemsD1Ev=0x08162eb0 _ZN17CNavIntersectionsC1ERKS_=0x08100a54 _ZN17CNavIntersectionsD1Ev=0x080fe54c _ZN17CNavIntersectionsC1Ev=0x080fe408 _ZN14CNavWaySegmentC1Ev=0x08162f10 _ZN17CNavRoadSegmentIdC1Ev=0x081b030c _ZN16CNavSegmentCardsC1Ev=0x0815d990 _ZN16CNavSegmentCardsD1Ev=0x0815d798 _ZTV14CNavWaySegment=0x093cb040 _ZTV14CNavWayDetails=0x093cb020 _ZN17CNavRoadSegmentIdC1ERKS_=0x081b034c _ZN14CNavWayDetailsC1Ev=0x0815d93c _ZN14CNavWayDetailsC1ERKS_=0x08163a50 _ZN14CNavWaySegmentC1ERKS_=0x08163ac0 _ZN14CNavWaySegmentD1Ev=0x08052bb4 _ZN15CNavWayPositionC1ERKS_=0x08340424 _ZN12CNavWaySignsC1ERKS_=0x08163a24 _ZN12CNavWayIconsC1ERKS_=0x0833ff3c _ZN16CNavIntersectionC1Ev=0x0833b408 _ZN16CNavIntersectionD1Ev=0x0833b30c _ZN15CNavSegmentCardC1Ev=0x0833891c _ZN15CNavSegmentCardC1ERK17CNavRoadSegmentIdbiiii=0x083389d8 _ZN15CNavSegmentCardD1Ev=0x08338b08 */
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

extern const char s_buildSegmentList_receive_update_in_Dir[] __asm__("s_09400c00");
extern const char s_buildSegmentList_add_segment_pre[] __asm__("s_09400c50");
extern const char s_buildSegmentList_keep_first_and_last_segment[] __asm__("s_09400c80");
extern const char s_buildSegmentList_erase_p_pos[] __asm__("s_09400cc8");
extern const char s_buildSegmentList_erase_n_pos[] __asm__("s_09400cec");
extern const char s_buildSegmentList_First_ISS_at[] __asm__("s_09400d10");
extern const char s_buildPseudoManeuvreSegments_size[] __asm__("s_09400ba8");

enum { NAV_LEVEL_SEGMENTS = 66, NAV_LEVEL_MANEUVERS = 67, NAV_LEVEL_PSEUDO_MANEUVERS = 68 };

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

int CNavWaySegments::buildPseudoManeuvers()
{
    CHBTrace trace(&s_trace);
    if (m_level == NAV_LEVEL_MANEUVERS) {
        CNavWaySegmentItems segments(m_segments.items());
        CNavWaySegment segment;
        m_segments.clear();
        trace.info(s_buildPseudoManeuvreSegments_size, segments.count());
        m_level = NAV_LEVEL_PSEUDO_MANEUVERS;
        for (int i = 0; i < segments.count();) {
            segment = segments.at(i);
            if (segment.m_type <= NAV_LEVEL_SEGMENTS) {
                m_segments.append(segment);
                i++;
                continue;
            }
            segment.m_type = NAV_LEVEL_PSEUDO_MANEUVERS;
            segment.m_details.m_type = NAV_LEVEL_PSEUDO_MANEUVERS;
            segment.m_firstIndex = (segment.m_firstIndex + segment.m_lastIndex) / 2;
            if (i == segments.count() - 1) {
                i = segments.count();
                segment.m_details.m_length = segment.m_remaining;
            } else {
                int position = m_segments.count();
                do {
                    i++;
                    if (i == segments.count())
                        break;
                    if (segments.at(i).m_type <= NAV_LEVEL_SEGMENTS)
                        m_segments.append(segments.at(i));
                } while (segments.at(i).m_type != NAV_LEVEL_MANEUVERS);
                if (i < segments.count()) {
                    segment.m_details.m_length = segment.m_remaining - segments.at(i).m_remaining;
                    segment.m_lastId = segments.at(i).m_firstId;
                    segment.m_lastIndex = (segments.at(i).m_firstIndex + segments.at(i).m_lastIndex) / 2;
                    add(segment, position);
                }
            }
        }
        this->trace(0);
    }
    return 0;
}

int CNavWaySegments::update(const CNavIntersections &intersections, int index, const CNavRoadSegmentId &id, int direction, const unsigned &level, int rangeCount)
{
    CHBTrace trace(&s_trace);
    int position = 0;
    CNavIntersections list(intersections);
    CNavWaySegment segment;
    CNavIntersection intersection;
    TRACE_DEBUG((s_buildSegmentList_receive_update_in_Dir, direction, list.count(), level));
    m_level = level;
    m_segments.reserve(m_segments.count() + list.count());
    if (direction == 3 && m_departures.count() > 2) {
        TRACE_DEBUG((s_buildSegmentList_add_segment_pre));
        segment = intersection = m_departures[m_departures.count() - 3];
        segment.m_lastId = segment.m_firstId;
        segment.m_id = id;
        segment.m_type = m_level;
        segment.m_details.m_type = m_level;
        segment.m_details.m_name = formatSigns(intersection.m_roadName, intersection.m_signs, 1);
        add(segment, 0);
        m_arrivals.removeLast();
        m_departures.removeLast();
    }
    int i;
    for (i = 0; i < list.count(); i++) {
        segment = intersection = list[i];
        segment.m_lastId = segment.m_firstId;
        segment.m_id = id;
        segment.m_type = m_level;
        segment.m_details.m_type = m_level;
        switch (m_level) {
        case 64:
        case 65:
        case 70:
            segment.m_details.m_name = formatSigns(intersection.m_areaName, intersection.m_signs, 1);
            break;
        case NAV_LEVEL_SEGMENTS:
            segment.m_details.m_name = formatSigns(intersection.m_roadName, intersection.m_signs, 1);
            break;
        case NAV_LEVEL_MANEUVERS:
            segment.m_details.m_name = formatSigns(intersection.m_maneuverName, intersection.m_signs, 0x3000);
            break;
        }
        position = add(segment, position);
    }
    if (direction == 3)
        index += list.count();
    if (m_level == NAV_LEVEL_SEGMENTS) {
        m_segments.m_blockCount++;
        if (direction == 1 || direction == 2) {
            TRACE_DEBUG((s_buildSegmentList_keep_first_and_last_segment));
            m_arrivals.append(list[list.count() - 1]);
            m_departures.append(list[0]);
        }
        m_segments.m_firstLoaded = m_segments.m_lastLoaded = -1;
        for (i = 0; i < m_segments.count(); i++) {
            if (m_segments.at(i).m_type == NAV_LEVEL_SEGMENTS) {
                m_segments.m_firstLoaded = m_segments.m_lastLoaded = i;
                break;
            }
        }
        for (; i < m_segments.count(); i++) {
            if (m_segments.at(i).m_type == NAV_LEVEL_SEGMENTS)
                m_segments.m_lastLoaded = i;
        }
        int isFull = m_segments.m_blockCount > 2 && !rangeCount;
        if (isFull) {
            if (direction == 3) {
                i = 0;
                while (m_segments.m_lastLoaded >= 0) {
                    if (m_segments.at(m_segments.m_lastLoaded).m_type == NAV_LEVEL_SEGMENTS) {
                        TRACE_DEBUG((s_buildSegmentList_erase_p_pos, m_segments.m_lastLoaded));
                        m_segments.remove(m_segments.m_lastLoaded);
                        i++;
                        if (i == 30)
                            break;
                    }
                    m_segments.m_lastLoaded--;
                }
            } else if (direction == 2) {
                i = 0;
                while (m_segments.m_firstLoaded < m_segments.count()) {
                    if (m_segments.at(m_segments.m_firstLoaded).m_type == NAV_LEVEL_SEGMENTS) {
                        TRACE_DEBUG((s_buildSegmentList_erase_n_pos, m_segments.m_firstLoaded));
                        m_segments.remove(m_segments.m_firstLoaded);
                        i++;
                        index--;
                        if (i == 30)
                            break;
                    } else {
                        m_segments.m_firstLoaded++;
                    }
                }
            }
            m_segments.m_blockCount--;
        }
    }
    TRACE_DEBUG((s_buildSegmentList_First_ISS_at, m_segments.m_firstLoaded, m_segments.m_lastLoaded, m_segments.m_blockCount));
    this->trace(index);
    return index;
}
