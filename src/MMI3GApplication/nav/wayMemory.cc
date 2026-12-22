/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#include "rgTrace.h"

struct SRoutePart {
    int m_part;
    int m_partCount;
    int m_wayDistance;
    int m_targetDistance;
    int m_pointIndex;
    int m_lastIndex;
    int m_length;
    int m_28;
    int m_position;
    int m_startDirection;
    int m_40;
    int m_base;
    int m_offset;
    int m_52;
    int m_direction;
    int m_twid;
    int m_64;
    int m_68;
};

struct SWayRecord {
    int m_points[4];
    int m_length;
    int m_20;
    int m_position;
    int m_startDirection;
    int m_32;
    int m_base;
    int m_40;
    int m_direction;
    int m_twid;
    int m_52;
    int m_56;
    int m_60;
    char m_isValid;
    char m_way[891];
};

extern SRoutePart routePart __asm__("d_09cb7c9c");
extern const char s_wayPoint[] __asm__("s_09462c1c");

int nextJobTime(int time) __asm__("FUN_082b0990");
void openWay(void *way, int kind, int length) __asm__("FUN_08eccf10");
void resetWay(void *way) __asm__("FUN_082b0624");
int storeWay(const SWayRecord *record) __asm__("FUN_08ed0820");
void printError(const char *format, ...) __asm__("FUN_08e830f0");
void rememberWay() __asm__("FUN_082b0d88");

void rememberWay()
{
    SWayRecord record;
    record.m_isValid = 1;
    record.m_points[0] = nextJobTime(routePart.m_wayDistance);
    record.m_points[1] = nextJobTime(routePart.m_targetDistance);
    record.m_points[2] = nextJobTime(routePart.m_pointIndex);
    record.m_points[3] = nextJobTime(routePart.m_lastIndex);
    record.m_length = routePart.m_length;
    record.m_20 = routePart.m_28;
    record.m_position = routePart.m_position;
    int base = routePart.m_base;
    record.m_startDirection = routePart.m_startDirection;
    record.m_32 = routePart.m_40;
    record.m_base = base;
    record.m_40 = routePart.m_52;
    record.m_direction = routePart.m_direction;
    record.m_twid = routePart.m_twid;
    record.m_52 = routePart.m_64;
    record.m_56 = routePart.m_68;
    if (routePart.m_offset >= 0)
        record.m_base = routePart.m_offset + routePart.m_position;
    record.m_60 = 0;
    openWay(record.m_way + 3, 0, record.m_base);
    resetWay(record.m_way + 3);
    printError(s_wayPoint, routePart.m_pointIndex, routePart.m_targetDistance, routePart.m_position, routePart.m_length,
               routePart.m_direction, routePart.m_base, routePart.m_startDirection, routePart.m_offset, routePart.m_position);
    if (routePart.m_twid) {
        routePart.m_64 = routePart.m_twid;
        routePart.m_68 = routePart.m_twid;
    }
    storeWay(&record);
}
