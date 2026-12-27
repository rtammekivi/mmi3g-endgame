/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-builtin -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: _ZN11CRGPositionC1Ev=0x082866dc */
#include "CRGManeuver.h"

void rgTrace(void *ctx, const char *format, ...) __asm__("FUN_08e832b0");
extern const char s_distanceOnCross[] __asm__("s_0945bb60");
extern const char s_distanceToNext[] __asm__("s_0945bb84");
extern char g_maneuverTrace[] __asm__("d_09cb7b34");
extern char g_distanceTrace[] __asm__("d_09cb7b84");
extern char g_isSimulated __asm__("d_09cafe38");
extern int g_routePosition __asm__("d_09cafe54");
extern int g_nextPosition __asm__("d_09cafe50");
extern bool g_isPreviewed __asm__("d_098749a1");
extern int g_guidanceMode[] __asm__("d_09cb8888");

void *memset(void *s, int c, unsigned int n) __asm__("FUN_0804b7cc");
int absValue(int value) __asm__("FUN_0804cdac");

extern bool g_isLeftHandTraffic __asm__("d_098749af");
int hasGuidance(void *guidance, int kind) __asm__("FUN_0828b3e2");

struct CRGAngle {
    int m_value;
};

void getAngle(CRGAngle *angle, const void *way) __asm__("FUN_082c2ecc");
int getAngleTo(CRGAngle *angle, const void *way) __asm__("FUN_082c2edc");
void *getName(void *name) __asm__("FUN_0828b2d8");
void *getStreetName(void *name) __asm__("FUN_0821e91c");
void clearPoint(void *point) __asm__("FUN_082c44d4");
void clearJunction(void *junction) __asm__("FUN_08286868");
void clearWayPoint(void *way) __asm__("FUN_0828b198");

bool CRGManeuver::isPlainTurn()
{
    switch (m_actionType) {
    case 2:
    case 5:
    case 10:
    case 17:
    case 18:
        if (isMotorwayExit() || hasLanes() || hasSignPost() || hasJunctionView())
            return false;
        return true;
    }
    return false;
}

bool CRGManeuver::isWaypoint()
{
    return isValid() && m_actionType == 23;
}

bool CRGManeuver::isStraightOn()
{
    return isValid() && m_actionType == 5 && m_direction == 3 && m_sharpness == 0;
}

int CRGManeuver::getPriority()
{
    int priority = 0;
    if (isValid() && m_nextWay.m_index - m_way.m_offset > 1)
        switch (m_actionType) {
        case 2:
        case 5:
        case 7:
        case 9:
        case 10:
        case 17:
            priority = 2;
            break;
        case 6: {
            CRGAngle angle;
            getAngle(&angle, &m_wayFlags);
            if (absValue(getAngleTo(&angle, &m_nextWay.m_flags)) > 44)
                priority = 2;
            break;
        }
        case 8:
        case 14:
        case 15:
        case 20:
        case 21:
            priority = 1;
            break;
        case 23:
            if (g_guidanceMode[1] == 6)
                priority = 3;
            break;
        }
    return priority;
}

bool CRGManeuver::isWithoutTurn()
{
    if (!isValid() || isLast())
        return false;
    bool result = false;
    switch (m_actionType) {
    case 9:
    case 10:
    case 12:
    case 13:
    case 16:
    case 19:
    case 28:
    case 29:
    case 30:
        result = true;
    }
    return result;
}

bool CRGManeuver::isFarFromLast()
{
    return !isLast() && m_distance > 5;
}

void CRGManeuver::setPreview(const int &distance)
{
    if (m_actionType != 23)
        return;
    switch (distance) {
    case -3 ... 1:
        m_flags.set(2);
        m_flags.clear(4);
        m_flags.clear(8);
        break;
    case 2 ... 16:
        m_flags.clear(2);
        m_flags.clear(4);
        m_flags.clear(8);
        break;
    }
}

void CRGManeuver::clear()
{
    initBase();
    clearPoint(m_point);
    clearJunction(m_junction);
    clearWayPoint(&m_pos.m_pair);
    memset(&m_actionType, 0, 28);
    memset(&m_nameKind, 0, 276);
    memset(&m_otherName, 0, 264);
    memset(m_nameState, 0, sizeof(m_nameState));
    memset(m_lanes, 0, sizeof(m_lanes));
    m_state = 0;
    m_exits = -1;
    m_flags.clear(64);
    if (g_isPreviewed)
        m_flags.set(2);
}

void *CRGManeuver::getShownName()
{
    if (isOtherName())
        return getName(m_shownName);
    return getStreetName(&m_name);
}

int CRGManeuver::distanceTo(CRGManeuver *const next)
{
    if (g_isSimulated)
        return -1;
    if (!isValid() || !next->isValid())
        return -1;
    return next->m_position - m_position;
}

int CRGManeuver::remainingDistance(int toNext)
{
    int distance;
    if (g_isSimulated)
        return -1;
    if (toNext)
        distance = g_nextPosition - m_position;
    else
        distance = g_routePosition - m_position;
    if (g_routePosition < m_position)
        rgTrace(g_maneuverTrace, s_distanceOnCross, g_routePosition - m_position);
    if (distance < -500)
        rgTrace(g_distanceTrace, s_distanceToNext, distance);
    if (distance <= 0)
        distance = 1;
    return distance;
}

CRGPosition CRGManeuver::getVector()
{
    if (hasGuidance(&m_guidance, 16) && m_vector.m_a)
        return *(CRGPosition *)&m_vector;
    CRGPosition position;
    position.m_offset = m_nextWay.m_index;
    position.m_link = m_nextWay.m_flags;
    return position;
}

int CRGManeuver::getArrow(int isSimple, int isSpecial)
{
    short angle = absValue(m_pos.m_heading);
    if (g_isLeftHandTraffic)
        isSimple = 0;
    if (isSpecial)
        switch (m_actionType) {
        case 3:
            return 41;
        case 9:
        case 10:
            return 2;
        case 8:
        case 14:
        case 15:
        case 21:
            return 3;
        case 20:
            return 45;
        case 23:
            return 31;
        }
    if (m_direction == 1) {
        if (isSimple)
            return 21;
        if (m_sharpness == 1)
            return 11;
        if (m_sharpness == 2)
            return 12;
        if ((m_actionType == 17 || m_actionType == 11) != 0)
            return 5;
        if (m_actionType == 18)
            return 7;
        if (m_actionType == 5 || m_actionType == 6) {
            if (angle > 69 && m_sharpness != 1)
                return 10;
            return 11;
        }
        if (g_isLeftHandTraffic && m_actionType == 7)
            return 13;
        return 10;
    } else if (m_direction == 2) {
        if (isSimple)
            return 22;
        if (m_sharpness == 1)
            return 16;
        if (m_sharpness == 2)
            return 17;
        if ((m_actionType == 17 || m_actionType == 11) != 0)
            return 6;
        if (m_actionType == 18)
            return 9;
        if (m_actionType == 5 || m_actionType == 6) {
            if (angle > 69 && m_sharpness != 1)
                return 15;
            return 16;
        }
        if (g_isLeftHandTraffic && m_actionType == 7)
            return 18;
        return 15;
    }
    if (isSimple)
        return 26;
    if (m_actionType == 18)
        return 8;
    return 20;
}

int CRGManeuver::isOtherName()
{
    if (*static_cast<int *>(getName(m_shownName))) {
        CRGJunctionName *name = &m_name;
        CRGJunctionName *other = &m_otherName;
        if (name->isEqual(other))
            return 1;
        if (name->isValid() || other->isValid())
            return 1;
    }
    return 0;
}
