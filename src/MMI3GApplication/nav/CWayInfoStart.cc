/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CWayPositionC1ERK9CWayPoint=0x08208230 __movstrSI12_i4=0x0804d180 */
#include "CNavTrace.h"
#include "CWayPosition.h"

extern const CNavTraceChannel wayInfoTrace __asm__("d_09b0dac8");
extern const CNavTraceChannel wayInfoErrorTrace __asm__("d_09b0dad8");
extern const char s_noStart[] __asm__("s_09423bb8");
extern const char s_noEntry[] __asm__("s_09423bf0");
extern const char s_firstSegment[] __asm__("s_09423c54");
extern const char s_noWay[] __asm__("s_09423cc0");
extern const CWayPoint noWayPoint __asm__("d_0943586c");

struct CWayPart {
    CWayPoint m_start;
    int m_value;
    CWayPoint m_point;
    int m_values2[10];
};

class CWayReader {
public:
    int getCurrentPosition() __asm__("FUN_08eccd98");
    int getNextWay() __asm__("FUN_08ecd0d4");
    int getCurrentWay() __asm__("FUN_08ecd214");
    int getFirstWay() __asm__("FUN_08ecd0b8");
};

class CWay {
public:
    int isForward() __asm__("FUN_08228d38");
    int getType() __asm__("FUN_08212c1c");
    int getRoute() __asm__("FUN_081fd07a");
};

int readWayPart(int way, int isReverse, CWayPart *part) __asm__("FUN_082731d4");
int hasStartPosition() __asm__("FUN_082019c8");
int getEntryPoint(const CWayPart *part, const CWayPoint *points, const CWayPoint *start, CWayPoint *entry)
    __asm__("FUN_0827ca2c");

class CWayInfoStart {
public:
    void update(CWay *way, CWayReader *reader) __asm__("FUN_0822af50");

private:
    int m_isValid;
    int m_position;
    int m_way;
    CWayPosition m_start;
    CWayPosition m_trip;
    int m_distance;
};

void CWayInfoStart::update(CWay *way, CWayReader *reader)
{
    if (!m_isValid) {
        m_position = 0;
        int position = 0;
        if (way->isForward()) {
            position = reader->getCurrentPosition();
            if (position)
                m_way = reader->getNextWay();
            else
                m_way = reader->getCurrentWay();
        } else {
            m_way = reader->getFirstWay();
        }
        CWayPart part;
        if (!readWayPart(m_way & 0xffff7ffe, m_way & 1, &part)) {
            m_start = CWayPosition(part.m_start);
            m_trip = CWayPosition(part.m_start);
            m_distance = 0;
            m_isValid = 1;
            int ratio = 0;
            if (way->isForward() || way->getType() == 4) {
                if (position <= 0) {
                    CWayPoint start = noWayPoint;
                    if (!hasStartPosition() || (!start.m_wayId && !start.m_segment)) {
                        navTrace(wayInfoErrorTrace, s_noStart);
                    } else {
                        CWayPoint entry = noWayPoint;
                        ratio = getEntryPoint(&part, &part.m_point, &start, &entry);
                        if (!entry.m_wayId && !entry.m_segment) {
                            const CWayPosition *first = &m_start;
                            navTrace(wayInfoErrorTrace, s_noEntry, m_way & 0xffff7ffe, m_way & 1, first->m_wayId, first->m_segment, ratio);
                        } else if (ratio <= 4) {
                            m_start = CWayPosition(entry);
                            m_trip = CWayPosition(entry);
                            ratio = 0;
                        } else {
                            m_start = CWayPosition(start);
                            m_trip = CWayPosition(entry);
                            m_distance = 1;
                        }
                    }
                } else {
                    m_start = CWayPosition(part.m_point);
                    m_trip = CWayPosition(part.m_point);
                }
            }
            navTrace(wayInfoTrace, s_firstSegment, way->getType(), way->getRoute(), m_way & 0xffff7ffe, m_way & 1,
                     m_start.m_wayId, m_start.m_segment, m_trip.m_wayId, m_trip.m_segment, ratio, position);
        }
    }
    if (m_isValid && !m_way)
        navTrace(wayInfoErrorTrace, s_noWay);
}

