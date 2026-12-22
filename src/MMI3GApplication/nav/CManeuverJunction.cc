/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 memcpy=0x08049910 */
#include "CWayPosition.h"

class CWayPointList {
public:
    void append(const CWayPoint &point) __asm__("FUN_08209a70");

private:
    int m_values[6];
};

class CWaySigns {
public:
    void clear() __asm__("FUN_08229728");
    void set(int x, int y, int z) __asm__("FUN_0822973a");

private:
    int m_values[4];
};

struct CWayEnds {
    CWayPoint m_start;
    int m_values[14];
};

struct CWayName {
    int m_values[12];
};

int findOtherWay(int way) __asm__("FUN_08223bdc");
int readWayEnds(int way, CWayEnds *ends) __asm__("FUN_08223fb8");

class CManeuverJunction {
public:
    void init(char type, int way, int distance, int exit, int level, const CWayName *name, int lane)
        __asm__("FUN_082229dc");
    void init(char type, int distance, const CWayPosition &previous, const CWayPosition &next,
              const CWayPosition &current, int lane, int hasStarted) __asm__("FUN_08222ac0");

private:
    int m_values[3];
    int m_distance;
    int m_length;
    char m_type;
    int m_values2[2];
    int m_way;
    int m_value2;
    int m_exit;
    int m_value3;
    CWayName m_name;
    int m_values3[12];
    int m_otherWay;
    int m_value4;
    int m_level;
    int m_values4[4];
    CWayPointList m_points;
    CWaySigns m_signs;
    CWayPosition m_start;
    CWayPosition m_end;
    int m_lane;
    int m_isValid;
};

void CManeuverJunction::init(char type, int way, int distance, int exit, int level, const CWayName *name, int lane)
{
    m_way = way;
    m_distance = distance;
    m_type = type;
    if (exit < 0)
        m_exit = -1;
    else
        m_exit = exit;
    m_name = *name;
    m_level = level;
    m_otherWay = findOtherWay(way);
    CWayEnds ends;
    if (readWayEnds(way, &ends))
        m_points.append(ends.m_start);
    m_signs.clear();
    m_lane = lane;
    m_isValid = 1;
}

void CManeuverJunction::init(char type, int distance, const CWayPosition &previous, const CWayPosition &next,
                             const CWayPosition &current, int lane, int hasStarted)
{
    m_type = type;
    m_distance = distance;
    m_length = distance;
    m_start = previous;
    m_end = next;
    if (hasStarted) {
        if (next.isValid() && current.isValid())
            m_signs.set(next.m_wayId - current.m_wayId, next.m_segment - current.m_segment, 0);
        if (!current.isValid())
            m_start = m_end;
    } else if (previous.isValid() && current.isValid()) {
        m_signs.set(previous.m_wayId - current.m_wayId, previous.m_segment - current.m_segment, 0);
    }
    m_lane = lane;
    m_isValid = 1;
}
