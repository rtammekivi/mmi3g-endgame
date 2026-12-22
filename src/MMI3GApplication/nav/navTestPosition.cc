/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin -fno-defer-pop */
/* asmtree-syms: abs=0x0804cdac __movstrSI12_i4=0x0804d180 */
#include "navManeuvers.h"

extern "C" int abs(int value);

struct STestPosition {
    int m_x;
    int m_y;
    short m_heading;
    short m_endHeading;
    unsigned char m_tolerance;
    unsigned char m_distance;
    int m_10;
};

struct SManeuverSpan {
    SManeuverPoint m_point;
    int m_c;
    int m_10;
    int m_14;
};

extern STestPosition s_testPosition __asm__("d_09cc74cc");

int routeState() __asm__("FUN_0829ab84");
int isSimulating(int state) __asm__("FUN_0829ad00");
int distance(int value) __asm__("FUN_08049574");
void initPoint(SManeuverPoint *point, int x, int y, unsigned short heading) __asm__("FUN_082c3108");
int pointDistance(const SManeuverPoint *left, const SManeuverPoint *right) __asm__("FUN_082c31b4");

void initSpan(SManeuverSpan *const self, const SManeuverPoint *point, int length) __asm__("FUN_082c44b4");
void initTestPosition(STestPosition *const self, int x, int y, short heading, short endHeading, unsigned char tolerance, unsigned char distance) __asm__("FUN_082c4664");
int isAtTestPosition(void *const self, SManeuver *maneuver) __asm__("FUN_082c46b8");
void setTestPosition() __asm__("FUN_082c47c4");

void initSpan(SManeuverSpan *const self, const SManeuverPoint *point, int length)
{
    self->m_point = *point;
    self->m_c = length;
    self->m_10 = length;
    self->m_14 = 0;
}

void initTestPosition(STestPosition *const self, int x, int y, short heading, short endHeading, unsigned char tolerance, unsigned char distance)
{
    self->m_x = x;
    self->m_y = y;
    self->m_heading = heading;
    self->m_endHeading = endHeading;
    self->m_tolerance = tolerance;
    self->m_distance = distance;
    self->m_10 = 0;
}

int isAtTestPosition(void *const self, SManeuver *maneuver)
{
    if (isSimulating(routeState()))
        return 0;
    const unsigned char &tolerance = s_testPosition.m_tolerance;
    const STestPosition &position = s_testPosition;
    int turn = s_testPosition.m_heading - maneuver->m_heading;
    if (s_testPosition.m_heading >= 0 && abs(turn) >= tolerance)
        return 0;
    turn = s_testPosition.m_endHeading - maneuver->m_endHeading;
    if (s_testPosition.m_endHeading >= 0 && abs(turn) >= tolerance)
        return 0;
    int x = position.m_x - maneuver->m_point.m_x;
    int y = position.m_y - maneuver->m_point.m_y;
    if (distance(x) > s_testPosition.m_distance * 4)
        return 0;
    if (distance(y) <= s_testPosition.m_distance) {
    SManeuverPoint point;
    initPoint(&point, position.m_x, position.m_y, maneuver->m_point.m_heading);
    if (pointDistance(&point, &maneuver->m_point) <= s_testPosition.m_distance)
        return 1;
    }
    return 0;
}

void setTestPosition()
{
    initTestPosition(&s_testPosition, 822466, 5440028, 132, -1, 15, 100);
}
