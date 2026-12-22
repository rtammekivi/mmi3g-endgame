/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-builtin -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: _ZN11CRGPositionC1Ev=0x082866dc */
#include "CRGManeuverCalc.h"

extern bool g_keepsPassedNames __asm__("d_098749ad");

int absValue(int value) __asm__("FUN_0804cdac");
int getTurnDistance() __asm__("FUN_082a183c");
void setGuidance(int *guidance, char kind) __asm__("FUN_0828c862");

void setNamePosition(CRGJunctionName *name, const CRGPosition &position) __asm__("FUN_08296840");

void *memset(void *s, int c, unsigned int n) __asm__("FUN_0804b7cc");

void CRGManeuverCalc::setFerry(const CRGJunction *, CRGManeuver *maneuver)
{
    setAction(maneuver, 7);
    if (!m_leftLinks)
        maneuver->m_direction = 1;
    else
        maneuver->m_direction = 2;
    maneuver->m_nameState[1] = 0;
    if (maneuver->m_nameKind == 0) {
        maneuver->m_nameKind = 15;
        CRGPosition position;
        position.m_link = m_link.m_link;
        position.m_offset = m_offset;
        setNamePosition(&maneuver->m_name, position);
    }
}

void CRGManeuverCalc::setMotorwayExit(CRGManeuver *maneuver)
{
    maneuver->m_direction = 2;
    maneuver->m_state = 4;
    maneuver->m_sharpness = 0;
    if (maneuver->m_way.m_offset == 0 || maneuver->m_way.m_offset <= getTurnDistance()) {
        maneuver->m_actionType = 9;
        maneuver->getFlags()->set(16);
        if (!g_keepsPassedNames && maneuver->m_isNamedWay)
            maneuver->m_name.markAsPassed();
    } else {
        maneuver->m_actionType = 10;
    }
}

int CRGManeuverCalc::getTextLength(const char *text, int size)
{
    if (!CRGRoundabouts::instance()->isEnabled())
        return 0;
    int length = -1;
    while (size-- > 0) {
        length++;
        if (*text == 0)
            break;
        text++;
    }
    return length;
}

int CRGManeuverCalc::setVectorKind(CRGManeuverVector *vector, int kind)
{
    if (!CRGRoundabouts::instance()->isEnabled())
        return 0;
    switch (kind) {
    case 0:
        vector->m_kind = 0;
        return 1;
    case 1:
        vector->m_kind = 2;
        return 1;
    }
    return 0;
}

bool CRGManeuverCalc::setTurn(CRGManeuver *maneuver, unsigned int value)
{
    if (!CRGRoundabouts::instance()->isEnabled())
        return false;
    if (value > 255)
        return false;
    maneuver->m_direction = 0;
    maneuver->m_sharpness = 0;
    if (value == 255)
        return true;
    int angle = (signed char)value;
    if (absValue(angle) <= 16) {
        maneuver->m_direction = 3;
        return true;
    }
    if (angle > 0) {
        maneuver->m_direction = 2;
    } else {
        maneuver->m_direction = 1;
        angle = -angle;
    }
    if (angle <= 39)
        maneuver->m_sharpness = 1;
    else if (angle > 88)
        maneuver->m_sharpness = 2;
    return true;
}

bool CRGManeuverCalc::setExit(const CRGJunction *, CRGManeuver *maneuver, int exit)
{
    if (!CRGRoundabouts::instance()->isEnabled())
        return false;
    if (exit < 0)
        return false;
    if (exit > 256) {
        setGuidance(&maneuver->m_guidance, 4);
        maneuver->m_exit = exit - 257;
    } else {
        maneuver->m_actionType = 21;
        if (!setTurn(maneuver, exit))
            return false;
    }
    return true;
}

bool CRGManeuverCalc::isAngle(const CRGJunction *, CRGManeuver *, unsigned int angle)
{
    if (!CRGRoundabouts::instance()->isEnabled())
        return false;
    if (angle > 255)
        return false;
    return true;
}

void CRGManeuverCalc::clearLanes(CRGManeuver *maneuver)
{
    if (CRGRoundabouts::instance()->isEnabled())
        memset(maneuver->m_lanes, 0, sizeof(maneuver->m_lanes));
}
