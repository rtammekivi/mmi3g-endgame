/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN17CNavRoadSegmentIdC1Ev=0x081b030c _ZN17CNavRoadSegmentIdC1ERKS_=0x081b034c _ZN17CNavRoadSegmentIdD1Ev=0x081b0388 _ZN16CNavSegmentCardsC1Ev=0x0815d990 _ZN16CNavSegmentCardsD1Ev=0x0815d798 _ZN14CNavWayDetailsC1Ev=0x0815d93c _ZN14CNavWayDetailsD1Ev=0x08052b1c _ZN16CNavIntersectionC1Ev=0x0833b408 _ZN16CNavIntersectionD1Ev=0x0833b30c _ZN17CNavRoadPositionsC1Ev=0x08164f0c _ZN17CNavRoadPositionsD1Ev=0x08111cdc _ZN15CNavRoadSegmentC1Ev=0x08338bac _ZN15CNavRoadSegmentC1ERK17CNavRoadPositions=0x08338c2c _ZN15CNavRoadSegmentD1Ev=0x08338b6c _ZN16CNavRoadPositionC1Ev=0x0810f460 _ZN16CNavRoadPositionC1E17CNavRoadSegmentIdbiii=0x08164e74 _ZN16CNavRoadPositionD1Ev=0x0804d44c */
#include "CGNavRTX.h"

extern const CHBTraceInfo s_trace __asm__("d_09a6dcbc");
extern const char s_RTX_buildWayList_size[] __asm__("s_09400e48");
extern const char s_add_Type[] __asm__("s_09400e64");
extern const char s_Route[] __asm__("s_09400e80");

CNavRoadPosition::CNavRoadPosition(CNavRoadSegmentId id, bool isDrivenLeft, int time, int direction, int type)
    : m_type(type), m_time(time), m_direction(direction)
{
    int tile;
    int segment;
    int level;
    int offset;
    do {
        id.get(tile, segment, level, offset);
    } while (0);
    m_side = isDrivenLeft;
    m_tile = tile;
    m_segment = segment;
    m_level = level;
    m_offset = offset;
}

CNavRoadSegment CNavRoadPositions::segmentAt(int index) const
{
    CHBTrace trace(&s_trace);
    CNavRoadSegment segment;
    if (m_count > index) {
        if (index >= 0) {
            CNavRoadPositions positions;
            positions.append(at(index));
            segment = CNavRoadSegment(positions);
        }
    }
    return segment;
}

SNavSegmentPosition CNavRoadSegments::positionAt(int index) const
{
    CNavRoadSegmentId id;
    if (m_positions.count() == 0)
        return SNavSegmentPosition();
    if (index < 0)
        index = 0;
    if (index >= m_positions.count())
        index = m_positions.count() - 1;
    return m_positions.at(index).position();
}

void CNavRoadSegments::build(const CNavRoadSegmentInfos &segments)
{
    CHBTrace trace(&s_trace);
    CNavIntersection info;
    CNavRoadPosition position;
    CHBString text;
    m_positions.clear();
    m_positions.resize(segments.count());
    TRACE_DEBUG((s_RTX_buildWayList_size, segments.count()));
    for (int i = 0; i < segments.count(); i++) {
        info = segments.at(i);
        position = CNavRoadPosition(info.m_id, m_isDrivenLeft, info.m_time, info.m_direction, info.m_isUnnamed);
        m_positions.append(position);
        if (trace.isEnabled(8)) {
            info.m_id.toString(text);
            trace.info(s_add_Type, text.c_str(), info.m_isUnnamed);
        }
    }
}

CNavSegmentCards CNavRoadSegments::toCards() const
{
    CNavSegmentCards cards;
    CNavWayDetails details;
    cards.resize(m_positions.count());
    details.m_type = 1;
    for (int i = 0; i < m_positions.count(); i++) {
        details.m_name.format(s_Route, i);
        details.m_direction = m_positions.at(i).m_direction;
        cards.append(details);
    }
    return cards;
}
