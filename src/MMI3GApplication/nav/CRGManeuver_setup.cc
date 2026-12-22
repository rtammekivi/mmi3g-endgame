/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-builtin -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: _ZN15CRGLinkPositionC1Ev=0x082866dc */
#include "CRGManeuver.h"

extern bool g_keepsPassedNames __asm__("d_098749ad");

int absValue(int value) __asm__("FUN_0804cdac");
int getTurnDistance() __asm__("FUN_082a183c");
void setGuidance(int *guidance, char kind) __asm__("FUN_0828c862");

struct CRGLinkPosition {
    int m_link;
    int m_offset;

    CRGLinkPosition();
};

void setNamePosition(CRGJunctionName *name, const CRGLinkPosition &position) __asm__("FUN_08296840");

class CRGRoundabouts {
public:
    static CRGRoundabouts *instance() __asm__("FUN_0829ab84");
    int isEnabled() __asm__("FUN_0829ad00");
};

struct CRGManeuverVector {
    char m_pad0[16];
    int m_kind;
};

class CRGManeuverCalc {
public:
    void setAction(CRGManeuver *maneuver, int action) __asm__("FUN_0828c83e");
    void setFerry(int unused, CRGManeuver *maneuver) __asm__("FUN_0828dfc8");
    void setMotorwayExit(CRGManeuver *maneuver) __asm__("FUN_0828e208");
    int getTextLength(const char *text, int size) __asm__("FUN_0828ee38");
    int setVectorKind(CRGManeuverVector *vector, int kind) __asm__("FUN_0828ee88");
    bool setTurn(CRGManeuver *maneuver, unsigned int angle) __asm__("FUN_0828eed8");
    bool setExit(int unused, CRGManeuver *maneuver, int exit) __asm__("FUN_0828ef74");
    bool isAngle(int unused, int unused2, unsigned int angle) __asm__("FUN_0828eff8");
    void clearLanes(CRGManeuver *maneuver) __asm__("FUN_0828f140");

    char m_pad0[0x54];
    int m_offset;
    char m_pad58[0x70 - 0x58];
    int m_link;
    char m_pad74[0xca - 0x74];
    bool m_isLeaving;
};

void *memset(void *s, int c, unsigned int n) __asm__("FUN_0804b7cc");

void CRGManeuverCalc::setFerry(int, CRGManeuver *maneuver)
{
    setAction(maneuver, 7);
    if (!m_isLeaving)
        maneuver->m_direction = 1;
    else
        maneuver->m_direction = 2;
    maneuver->m_nameState[1] = 0;
    if (maneuver->m_nameKind == 0) {
        maneuver->m_nameKind = 15;
        CRGLinkPosition position;
        position.m_link = m_link;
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

bool CRGManeuverCalc::setExit(int, CRGManeuver *maneuver, int exit)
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

bool CRGManeuverCalc::isAngle(int, int, unsigned int angle)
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
