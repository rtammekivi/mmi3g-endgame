/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CWayPositionC1ERK9CWayPoint=0x08208230 __movstrSI12_i4=0x0804d180 */
#include "CNavTrace.h"
#include "CWay.h"

extern const char s_noTrip[] __asm__("s_094235b4");
extern const char s_undefinedSegment[] __asm__("s_094235d4");

struct CTripSegmentInfo {
    int m_id;
    int m_values[6];
    CWayPoint m_start;
    int m_reserved[10];
};

int getTripDefinition(int trip, CTripDefinition *definition) __asm__("FUN_08ed0c8c");
int getCurrentTrip() __asm__("FUN_08ed0fb8");
void clearTripDefinition(CTripDefinition *definition) __asm__("FUN_08ed1a48");
int getTripSegmentInfo(int country, CTripSegmentInfo *info) __asm__("FUN_08ecb728");

bool CWay::getTripDefinition(CTripDefinition *trip)
{
    if (m_trip != -1) {
        if (::getTripDefinition(m_trip, trip) < 0) {
            navTrace(wayErrorTrace, s_noTrip);
            return false;
        }
        if (m_segment >= trip->m_segmentCount) {
            navTrace(wayWarningTrace, s_undefinedSegment);
            return false;
        }
        return true;
    }
    clearTripDefinition(trip);
    return false;
}

bool CWay::isCurrentSegment()
{
    CTripDefinition trip;
    int current = getCurrentTrip();
    if (current != m_trip)
        return false;
    if (::getTripDefinition(current, &trip) < 0)
        return false;
    if (m_segment == trip.m_currentSegment && m_segment != trip.m_nextSegment)
        return true;
    return false;
}

int CWay::getCountry()
{
    CTripDefinition trip;
    if (m_trip != -1 && m_segment != -1 && ::getTripDefinition(m_trip, &trip) >= 0 && m_segment >= 0 &&
        trip.m_segmentCount > m_segment)
        return trip.m_segments[m_segment].m_country;
    return -1;
}

bool CWay::getSegmentStart(const CTripDefinition &trip, CWayPosition *start, int *id)
{
    bool found = false;
    CTripSegmentInfo info;
    if (m_segment >= 0 && trip.m_segmentCount > m_segment) {
        if (getTripSegmentInfo(trip.m_segments[m_segment].m_country, &info) == 0) {
            *start = CWayPosition(info.m_start);
            *id = info.m_id;
            found = true;
        }
    }
    return found;
}

bool CWay::getTripStart(CWayPosition *start, int *id)
{
    bool found = false;
    CTripDefinition trip;
    if (getTripDefinition(&trip))
        found = getSegmentStart(trip, start, id);
    return found;
}
