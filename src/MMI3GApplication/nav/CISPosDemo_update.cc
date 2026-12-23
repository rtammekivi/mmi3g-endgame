/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN17CISPosPathPointerC1Eii=0x08ee254c _ZN17CISPosPathPointerD1Ev=0x08ee2590 _ZN8CISPosXYC1Ev=0x08ee22bc __movstrSI12_i4=0x0804d180 __fpscr_values=0x09a61230 */
#include "CISPos.h"

int navTime() __asm__("FUN_08e882c4");
void clearPosition(CISPosGeo *position) __asm__("FUN_0827c2cc");
int getDistance(const CISPosGeo &first, const CISPosGeo &second) __asm__("FUN_0827c6ac");
void getWay(const CISPosGeo &from, const CISPosGeo &to, int *distance, short *angle) __asm__("FUN_0827c708");
void movePoint(CISPosGeo *position, int distance, short heading) __asm__("FUN_0827c5d4");

const float WayPerTick = 0.002778f;

inline int isLeaving(const CISPosDemoRoute &route)
{
    return route.m_isLeaving;
}

inline int isFar(float gap)
{
    if (gap > 10.0f)
        return 1;
    return 0;
}

inline int isAbove(int first, int second)
{
    return first > second;
}

inline int both(int first, int second)
{
    return first & second;
}

void CISPosDemo::update()
{
    UInt16 time = navTime();
    if (m_isActive && !m_isStarted) {
        int distance = 0;
        UInt32 elapsed = static_cast<UInt16>(time - m_result.m_time);
        if (elapsed > 100)
            elapsed = 100;
        int isGuiding;
        if (!readGuidance(&isGuiding)) {
            CISPosGeo position;
            clearPosition(&position);
            m_route.read(m_isConnected);
            if (isLeaving(m_route))
                m_isConnected = distance;
            int link = m_route.getLink();
            if (m_route.isEmpty() && isGuiding) {
                CISPosGeo target;
                CISPosPathPointer path(link & 0xffff7ffe, ~link & 1);
                if (path.isValid() && getTarget(&target)) {
                    IPath *way = path.get();
                    CISPosXY foot;
                    float gap;
                    float length = way->getLength();
                    float offset = way->getOffset(toMap(target), foot, -1.0f, gap);
                    if (isFar(gap)) {
                        float rest = length - offset;
                        if (rest < 0.0f)
                            link = 0;
                        if (rest >= m_route.m_offset)
                            link = 0;
                    }
                }
            }
            if (link) {
                int limit = 0;
                float length = 0.0f;
                if (m_speed < m_factor * 7.0f)
                    m_speed = m_factor * 7.0f;
                int step = static_cast<int>(m_speed * WayPerTick * static_cast<int>(elapsed));
                if (step < static_cast<int>(m_factor + 0.5f))
                    step = static_cast<int>(m_factor + 0.5f);
                m_wait = 300;
                while (step > 0) {
                    if (m_route.m_offset >= step) {
                        m_route.m_offset -= step;
                        m_result.m_way += step;
                        step = 0;
                    } else {
                        m_result.m_way += m_route.m_offset;
                        int next = m_route.getNextLink();
                        if (!next) {
                            step = 0;
                        } else {
                            link = next;
                            step -= m_route.m_offset;
                        }
                        m_route.m_offset = 0;
                    }
                    CISPosPathPointer path(link & 0xffff7ffe, ~link & 1);
                    if (!path.isValid())
                        break;
                    IPath *way = path.get();
                    limit = way->getAttributes()->get8();
                    length = way->getLength();
                    short heading = static_cast<short>(static_cast<int>(toHeading(way->getAngle(way->getLength() - m_route.m_offset)) + 0.5f));
                    position = fromMap(way->getPoint(way->getLength() - m_route.m_offset));
                    turn(heading);
                    if (step > 0)
                        m_route.m_offset = static_cast<int>(way->getLength() + 0.5f);
                }
                if (step <= 0 && length > 0.0f) {
                    if (m_targetSpeed > 0 && m_speed > m_targetSpeed / 2) {
                        float speed = (m_speed * 9.0f + m_targetSpeed / 2) / 10.0f;
                        float lowest = m_factor * 7.0f;
                        m_speed = speed;
                        if (speed < lowest)
                            m_speed = lowest;
                    } else {
                        m_speed = (m_speed * 9.0f + limit * m_factor) / 10.0f;
                    }
                    distance = getDistance(m_result.m_position, position);
                    if (both(m_summary.m_state == SPosSummary::State_OffRoad, distance > 20)) {
                        float speed = m_speed * 9.0f;
                        m_speed = distance <= 100 ? (static_cast<short>(distance) + speed) / 10.0f : (100.0f + speed) / 10.0f;
                        distance = static_cast<int>(m_speed * WayPerTick * static_cast<int>(elapsed));
                        if (distance <= 4)
                            distance = 5;
                        short heading;
                        getWay(position, m_result.m_position, 0, &heading);
                        movePoint(&m_result.m_position, distance, heading);
                        turn(heading);
                        m_summary.m_heading = heading;
                        m_summary.m_position = m_result.m_position;
                        m_summary.m_speed = static_cast<short>(static_cast<int>(m_speed + 0.5f));
                        m_result.m_carPosition = m_result.m_position;
                        m_result.m_direction = m_direction;
                    } else {
                        distance = 0;
                        m_summary.m_state = SPosSummary::State_OnRoad;
                        m_summary.m_link = link;
                        m_result.m_kind = 6;
                        m_result.m_amount = 1;
                        m_result.m_roadAmount = 1;
                        m_result.m_candidates[0].m_vid = link & 0xffff7ffe;
                        m_result.m_candidates[0].m_isForward = link & 1;
                        m_result.m_candidates[0].m_kind = SPosCandidate::Kind_Road;
                        m_result.m_candidates[0].m_heading = m_direction;
                        m_result.m_candidates[0].m_offset = m_route.m_offset;
                        m_summary.m_fixState = 5;
                        m_summary.m_version = 5;
                        m_summary.m_heading = m_direction;
                        m_summary.m_position = position;
                        m_summary.m_speed = static_cast<short>(static_cast<int>(m_speed + 0.5f));
                        m_result.m_state = 4;
                        m_result.m_letter = 'D';
                        m_result.m_carPosition = position;
                        m_result.m_source = 12;
                        m_result.m_isTurning = 1;
                        m_result.m_position = position;
                        m_result.m_direction = m_direction;
                    }
                }
            } else {
                if (m_wait > 0)
                    m_wait -= elapsed;
                CISPosGeo target;
                if (getTarget(&target) && m_wait <= 0) {
                    distance = getDistance(m_result.m_position, target);
                    if (distance > 20) {
                        float speed = m_speed * 9.0f;
                        m_speed = distance <= 100 ? (static_cast<short>(distance) + speed) / 10.0f : (100.0f + speed) / 10.0f;
                        distance = static_cast<int>(m_speed * WayPerTick * static_cast<int>(elapsed));
                        if (distance <= 2)
                            distance = 3;
                        m_result.m_way += distance;
                        short heading;
                        getWay(target, m_result.m_position, 0, &heading);
                        if (m_isLeavingCountry && isAbove(distance, 100)) {
                            if (m_summary.m_heading > heading)
                                heading += 9;
                            if (heading > 359)
                                heading -= 360;
                        }
                        movePoint(&m_result.m_position, distance, heading);
                        turn(heading);
                        m_summary.m_heading = m_direction;
                        m_summary.m_position = m_result.m_position;
                        m_summary.m_state = SPosSummary::State_OffRoad;
                        m_summary.m_link = 0;
                        m_summary.m_speed = static_cast<short>(static_cast<int>(m_speed + 0.5f));
                        m_result.m_carPosition = m_result.m_position;
                        m_result.m_kind = 8;
                        m_result.m_amount = 0;
                        m_result.m_roadAmount = 0;
                        m_result.m_direction = m_direction;
                    } else if (distance > 0 && m_isLeavingCountry) {
                        m_result.m_way += distance;
                        short heading;
                        getWay(target, m_result.m_position, 0, &heading);
                        turn(heading);
                        m_summary.m_heading = m_direction;
                        m_summary.m_position = target;
                        m_summary.m_state = SPosSummary::State_OffRoad;
                        m_summary.m_link = 0;
                        m_summary.m_speed = 0;
                        m_result.m_position = target;
                        m_result.m_carPosition = m_result.m_position;
                        m_result.m_kind = 8;
                        m_result.m_amount = 0;
                        m_result.m_roadAmount = 0;
                        m_result.m_direction = m_direction;
                    }
                }
            }
        }
        if (m_result.m_state != 4)
            start();
        if (both(m_summary.m_state != SPosSummary::State_OnRoad, !distance))
            match(&m_result.m_position, m_summary.m_heading);
        m_summary.m_time = time;
        m_result.m_time = time;
    }
    m_isStarted = 0;
}
