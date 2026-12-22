/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/most -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN17CNavRoadSegmentIdC1Ev=0x081b030c _ZN17CNavRoadSegmentIdD1Ev=0x081b0388 _ZN15CNavRoadSegmentC1Ev=0x08338bac _ZN15CNavRoadSegmentD1Ev=0x08338b6c _ZN13CNavRoadRangeC1ERK15CNavRoadSegmentiiiii=0x08d65d14 _ZN13CNavRoadRangeD1Ev=0x08d65d54 _ZN15CNavSegmentCardC1Ev=0x0833891c _ZN15CNavSegmentCardD1Ev=0x08338b08 _ZN16CNavSegmentCardsC1Ev=0x0815d990 _ZN16CNavSegmentCardsD1Ev=0x0815d798 _ZN13CNavSelectionC1Ev=0x08d66e20 _ZN13CNavSelectionD1Ev=0x0815d2c8 _ZN19CNavSelectionRangesC1ERKS_=0x0811280c _ZN19CNavSelectionRangesD1Ev=0x08111a68 _ZN14CNavRoadRangesC1ERKS_=0x08112630 _ZN14CNavRoadRangesD1Ev=0x08111ac0 _ZN11CNavRequestC1Eiij18SNavRequestHandlerRK12CMostPayload=0x0815d384 _ZN11CNavRequestD1Ev=0x0815d3ac _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN12CMostPayloadD1Ev=0x0807d524 */
#include "CNavRequest.h"

enum { DIRECTION_INDEX = 1, DIRECTION_NEXT, DIRECTION_PREVIOUS };

void clearPayload(CMostPayload &payload) __asm__("FUN_0807a1cc");
CMostStream &writeType(CMostStream &stream, const int &type) __asm__("FUN_0815d20a");
CMostStream &writeLevel(CMostStream &stream, const int &level) __asm__("FUN_0815d1ce");
CMostStream &writeInt(CMostStream &stream, const int &value) __asm__("FUN_0806232e");
CMostStream &writeFlag(CMostStream &stream, const int &flag) __asm__("FUN_0805edb2");
int isSameRange(const SNavSegmentRange &a, const SNavSegmentRange &b) __asm__("FUN_08111dac");

extern const CHBTraceInfo s_events __asm__("d_09a6dc44");
extern const CHBTraceInfo s_segments __asm__("d_09a6dc50");
extern const CHBTraceInfo s_browse __asm__("d_09a6dc68");
extern const SNavRequestHandler s_prepareRoads __asm__("d_094003f8");
extern const SNavRequestHandler s_prepareIntersections __asm__("d_09400400");
extern const SNavRequestHandler s_buildManeuvres __asm__("d_09400408");
extern const SNavRequestHandler s_onSegmentation __asm__("d_09400410");
extern const SNavRequestHandler s_prepareSiblings __asm__("d_09400418");
extern const SNavRequestHandler s_sendSegmentCards __asm__("d_09400420");
extern const SNavRequestHandler s_onSelectSegment __asm__("d_09400530");
extern const SNavRequestHandler s_setLevel __asm__("d_094006ac");
extern const SNavRequestHandler s_adjustPosition __asm__("d_094006b4");
extern const SNavRequestHandler s_applySegmentation __asm__("d_094006bc");
extern const SNavRequestHandler s_startSelection __asm__("d_094005cc");
extern const SNavRequestHandler s_selectNext __asm__("d_09400428");
extern const SNavRequestHandler s_setStartPosition __asm__("d_09400430");
extern const SNavRequestHandler s_sendSelection __asm__("d_09400438");
extern const char s_RTX_rbModifySelection_Dir_Index_Flags_S_U_Z[] __asm__("s_094004e8");
extern const char s_RTX_requestRB_SelectPreview[] __asm__("s_09400538");
extern const char s_RTX_requestRB_SelectNext[] __asm__("s_09400558");
extern const char s_rbHandleDistanceToDestination_change_StartPos_to[] __asm__("s_09400594");
extern const char s_RTX_requestRB_SetSegmentationLevel_set_Level_of[] __asm__("s_09400664");
extern const char s_RTX_requestRB_SetSegmentationLevelBySegID_invali[] __asm__("s_094006c4");

int CGNavRTX::selectRoadSegment(int direction, int index, int isSelected, int isExcluded)
{
    if (index < m_road.count() || direction != DIRECTION_INDEX) {
        CNavRoadSegment segment;
        switch (direction) {
        case DIRECTION_INDEX:
            if (index >= 0)
                segment = m_road.seek(index);
            break;
        case DIRECTION_NEXT:
            segment = m_road.next();
            break;
        case DIRECTION_PREVIOUS:
            segment = m_road.previous();
            break;
        }
        index = m_roadRanges.count();
        if (index >= 0) {
            while (index) {
                index--;
                if (isSameRange(segment.m_range, m_roadRanges[index].m_segment.m_range)) {
                    m_roadRanges.remove(index, index);
                    break;
                }
            }
            int isMarked = isSelected == 1 || isExcluded == 1;
            if (isMarked)
                m_roadRanges.append(CNavRoadRange(segment, m_level, isSelected, isExcluded, -2, -2));
        }
    }
    return m_roadRanges.count();
}

void CGNavRTX::modifySelection(int direction, int index, int isSelected, int isUnique, int isExcluded)
{
    int count = 0;
    int position = -1;
    CHBTrace trace(&s_segments);
    TRACE_DEBUG((s_RTX_rbModifySelection_Dir_Index_Flags_S_U_Z, direction, index, isSelected, isUnique, isExcluded));
    if (getStatus() != 1) {
        setCurrentIndex(0);
        setSelection(CNavSelection());
        onSegmentSelected(-1, 1, 0);
        return;
    }
    if (isUnique == 1)
        deselectAll();
    if (m_type == 1) {
        position = index;
        selectRoadSegment(direction, index, isSelected, isExcluded);
        position = m_road.index();
        count = m_road.count();
    } else {
        if (direction == DIRECTION_INDEX)
            m_way.setIndex(index);
        int state = m_ways.checkIntersections(direction, m_way.index(), m_isMoreAvailable);
        if (state == 2) {
            position = m_way.index();
            count = selectSegment(direction, position, isSelected, isExcluded);
        } else if (state == 1) {
            CMostPayload payload;
            m_queue.lock();
            writeStatus(payload, direction);
            m_queue.append(CNavRequest(2, -8, 0x80000019, s_prepareSiblings, CMostPayload(payload)));
            writeInt(payload, index);
            writeFlag(payload, isSelected);
            writeFlag(payload, isExcluded);
            m_queue.append(CNavRequest(3, 7, 0xffff, s_onSelectSegment, CMostPayload(payload)));
            m_queue.process();
        }
    }
    if (position != -1) {
        if (m_type == 1) {
            setCurrentIndex(m_road.index());
            m_nextRoads.setRanges(CNavRoadRanges(m_roadRanges));
        } else {
            setCurrentIndex(m_way.index());
            m_selectionCursor.setRanges(CNavSelectionRanges(m_ranges));
        }
        setSelection(m_selection);
        onSegmentSelected(position, 0, count);
    }
}

void CGNavRTX::requestPreview(const int &isSelected, const int &isUnique, const int &isExcluded)
{
    CHBTrace trace(&s_browse);
    TRACE_DEBUG((s_RTX_requestRB_SelectPreview));
    if ((m_type == 1 && !m_road.isAtBegin()) || (m_type > 1 && !m_way.isAtBegin()))
        modifySelection(DIRECTION_PREVIOUS, -1, isSelected, isUnique, isExcluded);
    else
        onSegmentSelected(-1, 0, 0);
}

void CGNavRTX::requestNext(const int &isSelected, const int &isUnique, const int &isExcluded)
{
    CHBTrace trace(&s_browse);
    TRACE_DEBUG((s_RTX_requestRB_SelectNext));
    if ((m_type == 1 && !m_road.isAtEnd()) || (m_type > 1 && !m_way.isAtEnd()))
        modifySelection(DIRECTION_NEXT, -1, isSelected, isUnique, isExcluded);
    else
        onSegmentSelected(-1, 0, 0);
}

void CGNavRTX::requestSegmentationLevelById(const CNavRoadSegmentId &id, const int &type)
{
    CHBTrace trace(&s_browse);
    if (getStatus() == 1) {
        m_currentId = id;
        setSegmentationLevel(3, type);
    } else {
        trace.warning(s_RTX_requestRB_SetSegmentationLevelBySegID_invali);
        onSegmentationLevel(0, 3, type, 0);
    }
}

void CGNavRTX::requestSegments()
{
    CHBTrace trace(&s_events);
    CMostPayload payload;
    int index = m_ways.find(m_proxy->getRG_DistanceToDestination());
    if (m_3356 == 1) {
        if (countSelected() > 0) {
            if (removeSelectionFrom(index) == 1) {
                updateSelection();
                setSelection(m_selection);
                setSelectedLength(m_selectedLength);
                m_selectionCursor.setRanges(CNavSelectionRanges(m_ranges));
                m_startPosition = m_way.at(index).m_lastIndex;
                TRACE_DEBUG((s_rbHandleDistanceToDestination_change_StartPos_to, m_startPosition));
            }
        } else {
            CNavSegmentCard card;
            m_way.setIndex(index);
            while (!m_way.isAtEnd()) {
                card = m_way.next();
                if (card.m_type == m_type)
                    break;
            }
        }
    }
    if (m_mode == 1 && getStatus() == 1) {
        int state = m_ways.checkIntersections(1, index, m_isMoreAvailable);
        if (state == 2) {
            startSelection(payload);
        } else if (state == 1) {
            setStatus(2);
            m_queue.lock();
            writeStatus(payload, 2);
            m_queue.append(CNavRequest(2, -8, 0x80000019, s_prepareSiblings, CMostPayload(payload)));
            m_queue.append(CNavRequest(3, 7, 0xffff, s_sendSegmentCards, CMostPayload(payload)));
            m_queue.append(CNavRequest(3, 7, 0xffff, s_startSelection, CMostPayload(payload)));
            m_3372 = index;
            m_queue.process();
        }
    }
}

void CGNavRTX::sendSegmentation()
{
    CHBTrace trace(&s_segments);
    int isListed = m_level == 0 || m_level == 3;
    if (isListed && m_type > 1) {
        CMostPayload payload;
        deselectAll();
        m_ways.clear();
        m_way.setIndex(0);
        setCurrentIndex(m_way.index());
        setSelectedLength(m_selectedLength);
        setSelection(CNavSelection());
        setSelectedCount(0);
        m_isBandFixed = 0;
        m_startPosition = 0;
        m_3364 = -1;
        m_3368 = -1;
        m_queue.lock();
        if (m_type > 63) {
            writeType(payload, 64);
            m_queue.append(CNavRequest(2, -8, 0x80000019, s_prepareRoads, CMostPayload(payload)));
            clearPayload(payload);
        }
        if (m_type > 64) {
            writeType(payload, 65);
            m_queue.append(CNavRequest(2, -8, 0x80000019, s_prepareRoads, CMostPayload(payload)));
            clearPayload(payload);
        }
        if (m_type == 66) {
            writeType(payload, 66);
            m_queue.append(CNavRequest(2, -8, 0x80000019, s_prepareIntersections, CMostPayload(payload)));
            clearPayload(payload);
        }
        if (m_type == 67 || m_type == 68) {
            writeType(payload, 67);
            m_queue.append(CNavRequest(2, -8, 0x80000019, s_prepareRoads, CMostPayload(payload)));
            clearPayload(payload);
        }
        if (m_type == 68) {
            writeType(payload, 68);
            m_queue.append(CNavRequest(3, 7, 0xffff, s_buildManeuvres, CMostPayload(payload)));
            clearPayload(payload);
        }
        if (m_type == 70) {
            writeType(payload, 70);
            m_queue.append(CNavRequest(2, -8, 0x80000019, s_prepareRoads, CMostPayload(payload)));
            clearPayload(payload);
        }
        CMostStream &stream = payload;
        writeType(stream, m_type);
        writeLevel(stream, m_level);
        m_queue.append(CNavRequest(3, 7, 0xffff, s_onSegmentation, CMostPayload(payload)));
        m_type = 0;
        m_queue.process();
    }
}

void CGNavRTX::setSegmentationLevel(const int &level, const int &type)
{
    CHBTrace trace(&s_browse);
    TRACE_DEBUG((s_RTX_requestRB_SetSegmentationLevel_set_Level_of, type, m_type, level, m_level));
    CMostPayload payload;
    if (level == 4 || type == 0) {
        m_ranges.clear();
        m_roadRanges.clear();
        m_way.setIndex(0);
        m_road.setIndex(0);
        m_ways.clear();
        m_roads.clear();
        setSegmentCards(CNavSegmentCards());
        setCurrentIndex(-1);
        setSelection(CNavSelection());
        m_selectionCursor.setRanges(CNavSelectionRanges(m_ranges));
        m_level = level;
        m_type = type;
        setCurrentLevel(m_level);
        setCurrentType(m_type);
        onSegmentationLevel(1, level, type, 0);
    } else {
        m_road.setIndex(0);
        m_way.setIndex(0);
        m_ways.clear();
        m_roadRanges.clear();
        m_ranges.clear();
        m_queue.lock();
        if (level != m_level) {
            writeLevel(payload, level);
            appendRequest(CNavRequest(2, -8, level, s_setLevel, CMostPayload(payload)));
            clearPayload(payload);
        }
        if (level == m_level && level == 3)
            appendRequest(CNavRequest(3, 7, 0xffff, s_adjustPosition, CMostPayload(payload)));
        if (type > 63) {
            writeType(payload, 64);
            appendRequest(CNavRequest(2, -8, 0x80000019, s_prepareRoads, CMostPayload(payload)));
            clearPayload(payload);
        }
        if (type > 64) {
            writeType(payload, 65);
            appendRequest(CNavRequest(2, -8, 0x80000019, s_prepareRoads, CMostPayload(payload)));
            clearPayload(payload);
        }
        if (type == 67 || type == 68) {
            writeType(payload, 67);
            appendRequest(CNavRequest(2, -8, 0x80000019, s_prepareRoads, CMostPayload(payload)));
            clearPayload(payload);
        }
        if (type == 68) {
            writeType(payload, 68);
            appendRequest(CNavRequest(3, 7, 0xffff, s_buildManeuvres, CMostPayload(payload)));
            clearPayload(payload);
        }
        if (type == 66) {
            writeType(payload, 66);
            appendRequest(CNavRequest(2, -8, 0x80000019, s_prepareIntersections, CMostPayload(payload)));
            clearPayload(payload);
        }
        if (type == 70) {
            writeType(payload, 70);
            appendRequest(CNavRequest(2, -8, 0x80000019, s_prepareRoads, CMostPayload(payload)));
            clearPayload(payload);
        }
        CMostStream &stream = payload;
        writeType(stream, type);
        writeLevel(stream, level);
        appendRequest(CNavRequest(3, 7, 0xffff, s_applySegmentation, CMostPayload(payload)));
        m_queue.process();
    }
}

int CGNavRTX::applySegmentation(CHBInputStream &stream)
{
    int type;
    int level;
    int count;
    readType(stream, type);
    readLevel(stream, level);
    if (m_isUpdatePending == 1) {
        m_type = type;
        sendSegmentation();
        m_isUpdatePending = 0;
    } else {
        if (type == 1) {
            count = m_road.count();
            setSegmentCards(m_roads.toCards());
        } else {
            count = m_way.count();
            setSegmentCards(m_ways.toCards());
        }
        m_type = type;
        setCurrentLevel(m_level);
        setCurrentType(m_type);
        setStatus(1);
        requestSegments();
    }
    onSegmentationLevel(1, level, type, count);
    return 1;
}

void CGNavRTX::loadIntersections(int direction, int isSelecting, int index, int isForced)
{
    CMostPayload payload;
    m_queue.lock();
    writeStatus(payload, direction);
    appendRequest(CNavRequest(2, -8, 0x80000019, s_prepareSiblings, CMostPayload(payload)));
    appendRequest(CNavRequest(3, 7, 0xffff, s_sendSegmentCards, CMostPayload(payload)));
    clearPayload(payload);
    if (isSelecting == 1 && direction == 2)
        appendRequest(CNavRequest(3, 7, 0xffff, s_selectNext, CMostPayload(payload)));
    if (isForced == 1)
        appendRequest(CNavRequest(3, 7, 0xffff, s_setStartPosition, CMostPayload(payload)));
    appendRequest(CNavRequest(3, 7, 0xffff, s_sendSelection, CMostPayload(payload)));
    m_queue.process();
}
