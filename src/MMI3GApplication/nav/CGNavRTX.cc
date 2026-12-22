/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN17CNavRoadSegmentIdC1Ev=0x081b030c _ZN17CNavRoadSegmentIdD1Ev=0x081b0388 _ZN15CNavSegmentCardC1Ev=0x0833891c _ZN15CNavSegmentCardD1Ev=0x08338b08 _ZN15CNavRoadSegmentD1Ev=0x08338b6c _ZN16CNavSegmentCardsD1Ev=0x0815d798 _ZN13CNavSelectionC1Ev=0x08d66e20 _ZN13CNavSelectionD1Ev=0x0815d2c8 _ZN19CNavSelectionRangesC1ERKS_=0x0811280c _ZN19CNavSelectionRangesD1Ev=0x08111a68 */
#include "CGNavRTX.h"

enum {
    EVENT_SEGMENTS_COUNTRY = 0xc0000034,
    EVENT_SEGMENTS_ROAD = 0xc0000035,
    EVENT_SEGMENTS_JUNCTION = 0xc0000036
};

enum { RTX_COUNTRIES, RTX_ROADS, RTX_JUNCTIONS };

extern const CHBTraceInfo s_events __asm__("d_09a6dc44");
extern const CHBTraceInfo s_clear __asm__("d_09a6dc5c");
extern const CHBTraceInfo s_browse __asm__("d_09a6dc68");
extern const char s_fRtx_ERSetStartPosition_mEBRawRouteStartPosition[] __asm__("s_09400140");
extern const char s_RTX_requestEB_Clear[] __asm__("s_094003c0");
extern const char s_RTX_requestRB_DeselectAll[] __asm__("s_094003d8");
extern const char s_RTX_requestRB_SetSegmentationLevel_invalid_reque[] __asm__("s_09400718");

int CGNavRTX::setLevel(CHBInputStream &stream)
{
    int level;
    readLevel(stream, level);
    if (m_level != level) {
        switch (level) {
        case 0:
        case 3:
            m_proxy->cancelNotification(EVENT_SEGMENTS_ROAD, this);
            m_proxy->cancelNotification(EVENT_SEGMENTS_JUNCTION, this);
            m_proxy->requestNotification(EVENT_SEGMENTS_COUNTRY, this);
            break;
        case 1:
            m_proxy->cancelNotification(EVENT_SEGMENTS_COUNTRY, this);
            m_proxy->cancelNotification(EVENT_SEGMENTS_JUNCTION, this);
            m_proxy->requestNotification(EVENT_SEGMENTS_ROAD, this);
            break;
        case 2:
            m_proxy->cancelNotification(EVENT_SEGMENTS_ROAD, this);
            m_proxy->cancelNotification(EVENT_SEGMENTS_COUNTRY, this);
            m_proxy->requestNotification(EVENT_SEGMENTS_JUNCTION, this);
            break;
        default:
            m_proxy->cancelNotification(EVENT_SEGMENTS_COUNTRY, this);
            m_proxy->cancelNotification(EVENT_SEGMENTS_JUNCTION, this);
            m_proxy->cancelNotification(EVENT_SEGMENTS_ROAD, this);
        }
        m_level = level;
        return 1;
    }
    return 0;
}

int CGNavRTX::countSelected()
{
    int count = 0;
    for (int i = 0; i < m_ranges.count(); i++)
        count += m_ranges[i].isSelected() == 1;
    return count;
}

void CGNavRTX::onRouteState(const int &state)
{
    int isFinished = state == 3 || state == 0;
    if (isFinished || state == 4) {
        reset();
        setStartIndex(-1);
        m_ways.clear();
        setSegmentCards(m_ways.toCards());
    }
}

void CGNavRTX::sendRoadSegments()
{
    setCurrentIndex(m_road.index());
    setSelection(CNavSelection());
    setSegmentCards(m_roads.toCards());
}

int CGNavRTX::sendSelection(CMostPayload &)
{
    m_selectionCursor.setRanges(CNavSelectionRanges(m_ranges));
    setStatus(1);
    setCurrentIndex(m_way.index());
    setSelection(m_selection);
    onPosition(m_way.index());
    return 1;
}

int CGNavRTX::findCurrentSegment(const CNavRoadSegmentInfos &segments)
{
    int isFound = 0;
    if (segments.count() > 0) {
        m_road.setIndex(0);
        for (int i = 0; i < segments.count(); i++) {
            if (CNavRoadSegmentId() == m_currentId) {
                if (segments.at(i).m_isUnnamed == 1) {
                    isFound = 1;
                    break;
                }
            } else if (segments.at(i).m_id == m_currentId) {
                isFound = 1;
                break;
            }
            m_road.next();
        }
        isFound = 1;
    }
    return isFound;
}

int CGNavRTX::setStartPosition()
{
    CHBTrace trace(&s_events);
    TRACE_DEBUG((s_fRtx_ERSetStartPosition_mEBRawRouteStartPosition, m_startPosition));
    m_startPosition = m_way.seek(m_way.index()).m_lastIndex;
    return 1;
}

int CGNavRTX::removeSelectionFrom(const int &index)
{
    int isRemoved = 0;
    CNavSegmentCard card = m_way.at(index);
    for (int i = m_ranges.count() - 1; i >= 0; i--) {
        if (card.getLastIndex() >= m_ranges[i].m_first) {
            isRemoved = 1;
            m_selectedLength -= m_ranges[i].length();
            m_ranges.remove(i, i);
        }
    }
    return isRemoved;
}

void CGNavRTX::requestClear()
{
    CHBTrace trace(&s_clear);
    TRACE_DEBUG((s_RTX_requestEB_Clear));
    m_isBandFixed = 0;
    if (m_type == 1)
        m_road.setIndex(0);
    else
        m_way.setIndex(0);
    deselectAll();
    setSelection(CNavSelection());
    setSelectedLength(m_selectedLength);
    setCurrentIndex(-1);
    setSelectedCount(0);
}

void CGNavRTX::requestDeselectAll()
{
    CHBTrace trace(&s_browse);
    TRACE_DEBUG((s_RTX_requestRB_DeselectAll));
    deselectAll();
    if (m_type == 1)
        m_road.setIndex(0);
    else
        m_way.setIndex(0);
    m_selectionCursor.setRanges(CNavSelectionRanges(m_ranges));
    setSelection(CNavSelection());
    setSelectedLength(m_selectedLength);
    setCurrentIndex(-1);
}

int CGNavRTX::onSegmentation(CHBInputStream &stream)
{
    readType(stream, m_type);
    readLevel(stream, m_level);
    if (m_isUpdatePending == 1) {
        sendSegmentation();
        m_isUpdatePending = 0;
    } else {
        setCurrentIndex(m_way.index());
        setSelection(m_selection);
        setSegmentCards(m_ways.toCards());
        setStatus(1);
    }
    return 1;
}

void CGNavRTX::selectRouteMode(const int &mode, const int &isActive)
{
    if ((m_mode = mode) == 1) {
        m_isSelecting = isActive;
        m_3364 = -1;
        requestSegments();
    } else {
        m_isSelecting = 0;
        setStartIndex(-1);
    }
    setRouteMode(m_mode);
}

void CGNavRTX::requestSegmentationLevel(const int &level, const int &type)
{
    CHBTrace trace(&s_browse);
    if (getStatus() == 1) {
        m_3364 = -1;
        m_currentId = CNavRoadSegmentId();
        setSegmentationLevel(level, type);
    } else {
        trace.warning(s_RTX_requestRB_SetSegmentationLevel_invalid_reque);
        onSegmentationLevel(0, level, type, 0);
    }
}
