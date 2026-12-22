/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/most -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN17CNavRoadSegmentIdC1Ev=0x081b030c _ZN17CNavRoadSegmentIdD1Ev=0x081b0388 _ZN15CNavSegmentCardC1Ev=0x0833891c _ZN15CNavSegmentCardD1Ev=0x08338b08 _ZN16CNavSegmentCardsD1Ev=0x0815d798 _ZN13CNavSelectionC1ERK17CNavRoadSegmentIdS2_=0x08d66e4c _ZN13CNavSelectionD1Ev=0x0815d2c8 _ZN19CNavSelectionRangesC1ERKS_=0x0811280c _ZN19CNavSelectionRangesD1Ev=0x08111a68 _ZN14CNavRoadRangesC1ERKS_=0x08112630 _ZN14CNavRoadRangesD1Ev=0x08111ac0 _ZN18CNavSelectionRangeC1Ev=0x08d65de4 _ZN18CNavSelectionRangeD1Ev=0x08d65ef4 _ZN18CNavSelectionRangeC1ERK16SNavSegmentRangeiiiiiiiiii=0x08d65eac _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 */
#include "CGNavRTX.h"
#include "CMostProperty.h"

enum { DIRECTION_PREVIOUS = 1, DIRECTION_NEXT, DIRECTION_INDEX };

CHBInputStream &readDirection(CHBInputStream &stream, int &direction) __asm__("FUN_0815d228");
CHBInputStream &readFlag(CHBInputStream &stream, int &flag) __asm__("FUN_0805ed94");
CHBInputStream &readInt(CHBInputStream &stream, int &value) __asm__("FUN_08062310");

extern const CHBTraceInfo s_clear __asm__("d_09a6dc5c");
extern const CHBTraceInfo s_select __asm__("d_09a6dc74");
extern const CHBTraceInfo s_ranges __asm__("d_09a6dc80");
extern const char s_RTX_updateSegmentSelectionList_Range_S_Z[] __asm__("s_094001b8");
extern const char s_RTX_responseRB_SelectSegmentResponse_Select_of[] __asm__("s_094002fc");
extern const char s_RTX_requestEB_Forward_BandFix_Position[] __asm__("s_09400440");

void CGNavRTX::updateSelection()
{
    int i = 0;
    int last = i;
    int first = i;
    CNavSelectionRange range;
    if (countSelected() > 0) {
        for (i = m_ranges.count() - 1; i >= 0; i--) {
            range = m_ranges[i];
            if (range.isSelected() == 1) {
                last = range.getLast();
                first = range.getFirst();
                break;
            }
        }
        while (i > 0) {
            i--;
            range = m_ranges[i];
            if (range.isSelected() == 1) {
                int rangeFirst = range.getFirst();
                int rangeLast = range.getLast();
                if (rangeLast > last)
                    last = rangeLast;
                if (rangeFirst < first)
                    first = rangeFirst;
            }
        }
        m_selection = CNavSelection(m_ways.segmentId(first, 1), m_ways.segmentId(last, 0));
    } else {
        m_selection = CNavSelection(CNavRoadSegmentId(), CNavRoadSegmentId());
    }
}

int CGNavRTX::sendSegmentCards()
{
    setSegmentCards(m_ways.toCards());
    return 1;
}

void CGNavRTX::skipToSegment(int &index)
{
    if (m_3356 == 1 && index <= getCurrentIndex()) {
        CNavSegmentCard card;
        index = getCurrentIndex() + 1;
        card = m_way.next();
        while (card.m_type != m_type && !m_way.isAtEnd())
            card = m_way.next();
        index = m_way.index();
    }
    m_way.setIndex(index);
    m_startPosition = m_way.seek(index).m_lastIndex;
}

int CGNavRTX::updateRanges(const CNavSelectionRange &range)
{
    CHBTrace trace(&s_ranges);
    int result = 0;
    TRACE_DEBUG((s_RTX_updateSegmentSelectionList_Range_S_Z, range.getFirst(), range.getLast(), range.isSelected(), range.isExcluded()));
    int i = m_ranges.count();
    if (i >= 0) {
        while (i) {
            i--;
            if (range.getLast() == m_ranges[i].getLast() && range.getFirst() == m_ranges[i].getFirst()) {
                if (m_ranges[i].isSelected() == 1)
                    result = 1;
                m_ranges.remove(i, i);
                break;
            }
        }
        if (range.isSelected() == 1 || range.isExcluded() == 1) {
            m_ranges.append(range);
            if (range.isSelected() == 1)
                result = result == 1 ? 2 : 3;
        }
        updateSelection();
    }
    return result;
}

int CGNavRTX::selectSegment(int direction, int &index, int isForward, int isRemoved)
{
    CNavSegmentCard card;
    switch (direction) {
    case DIRECTION_NEXT:
        if (!m_way.isAtEnd()) {
            card = m_way.next();
            while (card.m_type != m_type && !m_way.isAtEnd())
                card = m_way.next();
        }
        break;
    case DIRECTION_INDEX:
        if (!m_way.isAtBegin()) {
            card = m_way.previous();
            while (card.m_type != m_type && !m_way.isAtBegin())
                card = m_way.previous();
        }
        break;
    case DIRECTION_PREVIOUS:
        card = m_way.seek(index);
        while (card.m_type != m_type && !m_way.isAtEnd())
            card = m_way.next();
        break;
    }
    index = m_way.index();
    if (card.m_type == m_type) {
        int length = m_ways.lengthAt(index);
        CNavSelectionRange range(card.m_range, card.m_firstIndex, card.m_lastIndex, card.m_length, m_level, card.m_type, isForward, isRemoved, -2, -2, length);
        switch (updateRanges(range)) {
        case 3:
            m_selectedLength += length;
            break;
        case 1:
            m_selectedLength -= length;
            break;
        }
    }
    setSelectedLength(m_selectedLength);
    return m_way.count();
}

int CGNavRTX::onSelectSegment(CHBInputStream &stream)
{
    CHBTrace trace(&s_select);
    int direction;
    int index = 0;
    int isForward;
    int isRemoved;
    int count = 0;
    readDirection(stream, direction);
    readInt(stream, index);
    readFlag(stream, isForward);
    readFlag(stream, isRemoved);
    count = selectSegment(direction, index, isForward, isRemoved);
    if (m_type == 1) {
        index = m_road.index();
        count = m_road.count();
        m_nextRoads.setRanges(CNavRoadRanges(m_roadRanges));
        setSegmentCards(m_roads.toCards());
    } else {
        index = m_way.index();
        count = m_way.count();
        m_selectionCursor.setRanges(CNavSelectionRanges(m_ranges));
        setSegmentCards(m_ways.toCards());
    }
    TRACE_DEBUG((s_RTX_responseRB_SelectSegmentResponse_Select_of, index, count));
    setCurrentIndex(index);
    setSelection(m_selection);
    setStatus(1);
    onSegmentSelected(index, 1, count);
    return 1;
}

void CGNavRTX::requestForward()
{
    CHBTrace trace(&s_clear);
    CMostPayload stream;
    int index = m_way.index();
    if (m_type > 1) {
        writeStatus(stream, 2);
        TRACE_DEBUG((s_RTX_requestEB_Forward_BandFix_Position, m_isBandFixed, index));
        if (m_isBandFixed == 1) {
            int state;
            if (!countSelected())
                state = m_ways.checkIntersections(1, index, m_isMoreAvailable);
            else
                state = m_ways.checkIntersections(2, index, m_isMoreAvailable);
            if (state == 2) {
                {
                    CMostPayload reply;
                    selectNext(reply);
                }
                sendSelection(stream);
            } else if (state == 1) {
                loadIntersections(2, 1, 0, 0);
            } else {
                onPosition(-1);
            }
        } else {
            int state = m_ways.checkIntersections(2, index, m_isMoreAvailable);
            if (state == 2) {
                selectSegment(2, index, 0, 1);
                sendSelection(stream);
            } else if (state == 1) {
                loadIntersections(2, 0, index, state);
            } else {
                onPosition(-1);
            }
        }
    } else {
        onPosition(-1);
    }
}
