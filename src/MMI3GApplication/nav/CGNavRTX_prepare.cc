/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/most -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CNavRoadSegmentD1Ev=0x08338b6c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN17CNavRoadSegmentIdC1Ev=0x081b030c _ZN17CNavRoadSegmentIdD1Ev=0x081b0388 _ZN16CNavIntersectionC1Ev=0x0833b408 _ZN16CNavIntersectionD1Ev=0x0833b30c _ZN15CNavSegmentCardC1Ev=0x0833891c _ZN15CNavSegmentCardD1Ev=0x08338b08 _ZN13CNavSelectionC1Ev=0x08d66e20 _ZN13CNavSelectionD1Ev=0x0815d2c8 _ZN19CNavSelectionRangesC1Ei=0x0815e4d4 _ZN19CNavSelectionRangesC1ERKS_=0x0811280c _ZN19CNavSelectionRangesD1Ev=0x08111a68 _ZN18CNavSelectionRangeD1Ev=0x08d65ef4 _ZN18CNavSelectionRangeC1ERK16SNavSegmentRangeiiiiiiiiii=0x08d65eac */
#include "CGNavRTX.h"
#include "CMostProperty.h"

enum { DIRECTION_PREVIOUS = 1, DIRECTION_NEXT, DIRECTION_INDEX };

CHBInputStream &readDirection(CHBInputStream &stream, int &direction) __asm__("FUN_0815d228");
int requestSegmentInfo(CSGNavAppProxy *proxy, CSGNavAppEventListener *listener, const CNavIntersection &segment, const int &level, int count, int isFirst, int isLast) __asm__("FUN_08106990");

extern const CHBTraceInfo s_clear __asm__("d_09a6dc5c");
extern const CHBTraceInfo s_prepare __asm__("d_09a6dc8c");
extern const char s_RTX_fRtx_PrepareSegmentCardSibling_Segment_dir_i[] __asm__("s_0940008c");
extern const char s_RTX_fRtx_PrepareSegmentCardIntersection_Segment[] __asm__("s_094000cc");
extern const char s_RTX_requestEB_BoltToIndex_Set_Position[] __asm__("s_09400474");
extern const char s_RTX_requestEB_BoltToIndex_invalid_Position_Range[] __asm__("s_094004a4");
extern const char s_RTX_prepareRouteSegmentCard_Segment_of_Level[] __asm__("s_09400104");
extern const char s_RTX_fRtx_AdjustRCIterator_found_segment_at_position[] __asm__("s_09400380");

int CGNavRTX::prepareSiblings(CHBInputStream &stream)
{
    int isRequested = 0;
    CHBTrace trace(&s_prepare);
    CNavIntersection first;
    if (m_ways.count() > 0) {
        int direction;
        readDirection(stream, direction);
        setStatus(2);
        m_1200 = 66;
        m_3340 = direction;
        if (m_road.count() > 0) {
            CNavIntersection segment;
            segment.m_nextId = m_road.segmentId();
            segment.m_type = 3;
            segment.m_isUnnamed = 1;
            if (direction == DIRECTION_PREVIOUS || direction == DIRECTION_NEXT)
                segment = m_ways.lastIntersection();
            else if (direction == DIRECTION_INDEX)
                segment = m_ways.firstIntersection();
            if (trace.isEnabled(8)) {
                CHBString text;
                segment.m_id.toString(text);
                trace.info(s_RTX_fRtx_PrepareSegmentCardSibling_Segment_dir_i, text.c_str(), direction);
            }
            requestSegmentInfo(m_proxy, this, segment, 18, 30, 0, 0);
            isRequested = 1;
        }
    }
    return isRequested;
}

int CGNavRTX::prepareIntersections(CHBInputStream &)
{
    CHBTrace trace(&s_prepare);
    int isRequested = 0;
    CNavIntersection segment;
    if (m_ways.count() > 0) {
        setStatus(2);
        m_1200 = 66;
        m_3340 = 1;
        if (m_road.count() > 0) {
            segment.m_id = m_road.segmentId();
            segment.m_type = 3;
            segment.m_isUnnamed = 1;
            if (trace.isEnabled(8)) {
                CHBString text;
                segment.m_id.toString(text);
                trace.info(s_RTX_fRtx_PrepareSegmentCardIntersection_Segment, text.c_str());
            }
            requestSegmentInfo(m_proxy, this, segment, m_1200, 30, isRequested, 1);
            isRequested = 1;
        }
    }
    return isRequested;
}

int CGNavRTX::startSelection(CMostPayload &)
{
    int index = m_ways.find(m_proxy->getRG_DistanceToDestination());
    if (m_isSelecting == 1 && !countSelected()) {
        CNavSelectionRanges ranges(2);
        CNavSegmentCard card;
        if (m_3368 != index) {
            if (m_3368 != -1) {
                card = m_way.at(m_3368);
                CNavSelectionRange range(card.getRange(), card.getFirstIndex(), card.getLastIndex(), card.getLength(), m_level, card.getType(), 0, 0, -2, -2, 0);
                ranges.append(range);
            }
            card = m_way.at(index);
            CNavSelectionRange range(card.getRange(), card.getFirstIndex(), card.getLastIndex(), card.getLength(), m_level, card.getType(), 0, 1, -2, -2, 0);
            m_3368 = index;
            ranges.append(range);
            m_selectionCursor.setRanges(CNavSelectionRanges(ranges));
        }
    }
    setStartIndex(index);
    setStatus(1);
    return 1;
}

void CGNavRTX::requestBoltToIndex(const int &index, const int &isSkipping)
{
    CHBTrace trace(&s_clear);
    if (m_type > 1) {
        if (index >= 0 && index < m_way.count()) {
            TRACE_DEBUG((s_RTX_requestEB_BoltToIndex_Set_Position, index));
            m_isBandFixed = 1;
            m_3356 = isSkipping;
            int position = index;
            skipToSegment(position);
            int state = m_ways.checkIntersections(1, position, m_isMoreAvailable);
            if (state == 2) {
                setCurrentIndex(position);
                setSelection(CNavSelection());
                onPosition(position);
            } else if (state == 1) {
                loadIntersections(1, 0, position, state);
            } else {
                onPosition(-1);
            }
            setSelectedCount(1);
        } else {
            if (trace.isEnabled(32))
                trace.notice(s_RTX_requestEB_BoltToIndex_invalid_Position_Range, index, m_way.count() - 1);
            onPosition(-1);
        }
    } else {
        onPosition(-1);
    }
}

int CGNavRTX::prepareRoads(CHBInputStream &stream)
{
    int isRequested = 0;
    CHBTrace trace(&s_prepare);
    int level;
    readType(stream, level);
    CNavIntersection segment;
    if (level == 64 || (level > 64 && m_ways.count() > 0)) {
        setStatus(2);
        m_1200 = level;
        m_3340 = 0;
        if (m_road.count() > 0) {
            segment.m_id = m_road.segmentId();
            segment.m_type = 3;
            segment.m_isUnnamed = 1;
            if (trace.isEnabled(8)) {
                CHBString text;
                segment.m_id.toString(text);
                trace.info(s_RTX_prepareRouteSegmentCard_Segment_of_Level, text.c_str(), level);
            }
            requestSegmentInfo(m_proxy, this, segment, m_1200, 0, 0, 0);
            isRequested = 1;
        }
    }
    return isRequested;
}

int CGNavRTX::adjustPosition(CHBInputStream &)
{
    CHBTrace trace(&s_prepare);
    CNavRoadSegmentId id;
    int i = 0;
    m_road.setIndex(0);
    while (i < m_road.count()) {
        SNavSegmentPosition position = m_road.position();
        id.set(position.m_tile, position.m_segment, position.m_level, position.m_offset);
        if (id == m_currentId)
            break;
        i++;
        m_road.next();
    }
    m_way.setIndex(0);
    m_ways.clear();
    m_roadRanges.clear();
    m_ranges.clear();
    if (trace.isEnabled(8)) {
        CHBString text;
        m_currentId.toString(text);
        trace.info(s_RTX_fRtx_AdjustRCIterator_found_segment_at_position, text.c_str(), m_road.index());
    }
    return 1;
}
