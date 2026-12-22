/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc */
#include "CNavTrace.h"
#include "CWay.h"

extern "C" void *memset(void *data, int value, unsigned int size);

extern const char s_clearWayId[] __asm__("s_09423540");

int getTripState(int trip) __asm__("FUN_08ed1120");

void CWay::clearWayId()
{
    m_flags = 0;
    m_length = 0;
    m_direction = 0;
    memset(m_name, 0, sizeof(m_name));
    clearLength();
    m_info.clear();
    navTrace(wayTrace, s_clearWayId);
}

void CWay::setWayId(int wayId, int type)
{
    m_trip = -1;
    m_segment = -1;
    setId(wayId);
    m_length = 0;
    m_direction = 0;
    m_tripState = 0;
    m_state = 0;
    m_kind = 0;
    if (isAreaWay())
        m_kind = 2;
    if (m_wayId >= 20 && m_wayId <= 39)
        m_kind = 4;
    m_type = type;
    m_flags = 0;
    m_start.clear();
    m_end.clear();
    memset(m_name, 0, sizeof(m_name));
    m_info.clear();
}

void CWay::setSegment(int trip, int segment, int type)
{
    m_trip = trip;
    m_segment = segment;
    setId(-1);
    m_length = 0;
    m_direction = 0;
    m_tripState = getTripState(trip);
    m_state = 0;
    m_kind = 3;
    m_type = type;
    m_flags = 0;
    m_start.clear();
    m_end.clear();
    memset(m_name, 0, sizeof(m_name));
    m_info.clear();
}
