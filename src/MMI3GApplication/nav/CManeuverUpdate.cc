/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "CWayPosition.h"

class CRouteFlags {
public:
    void set(int flag) __asm__("FUN_0820236c");

private:
    int m_values[4];
};

struct CRouteName {
    int m_values[4];
};

class CRouteSegment {
public:
    int getWay() __asm__("FUN_08220800");

    int m_type;
    int m_turn[157];
    char m_position[1];
};

void copyPosition(void *to, const void *from) __asm__("FUN_08220738");

struct CScoutWayInfo {
    int m_values[10];
    unsigned int m_flags;
    int m_values2[6];
};

int readWayInfo(void *update, int way, CScoutWayInfo *info) __asm__("FUN_08220da0");

class CSpeedLimitData {
public:
    void setPosition(const void *position) __asm__("FUN_0821eb60");
    int update(CRouteSegment *segment) __asm__("FUN_0821ebe0");

    int m_values[7];
    int m_isUrban;
};

class CGuidanceData {
public:
    void updatePosition(CRouteSegment *segment, int way, int event) __asm__("FUN_08221fc0");
    int isRequested(int flag) __asm__("FUN_08202600");

private:
    int m_values[14];
    int m_turn[1035];
    CRouteName m_name;
    int m_value;
    CSpeedLimitData m_speedLimits;
    int m_values2[87];
    char m_position[1292];
    CRouteFlags m_flags;
};

void CGuidanceData::updatePosition(CRouteSegment *segment, int way, int event)
{
    if (isRequested(19)) {
        m_speedLimits.setPosition(segment->m_position);
        CScoutWayInfo info;
        if (readWayInfo(this, segment->getWay(), &info))
            m_speedLimits.m_isUrban = (info.m_flags >> 8 ^ 1) & 1;
        m_flags.set(19);
    }
    if (isRequested(34)) {
        copyPosition(segment->m_position, m_position);
        m_flags.set(34);
    }
    if (isRequested(36) && m_speedLimits.update(segment))
        m_flags.set(36);
}
