/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-builtin -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: _ZN16CRGManeuverTableC1Ev=0x082c469c _ZN16CRGManeuverTableD1Ev=0x082c46aa */
#include "CRGManeuverCalc.h"

void rgTrace(void *ctx, const char *format, ...) __asm__("FUN_08e832b0");
extern char g_guidanceTrace[] __asm__("d_09cb7b44");
extern const char s_blackManeuver[] __asm__("s_0945bea4");

int readNumber(const char **text, int *size) __asm__("FUN_082afff4");
int getTableAction(unsigned int action) __asm__("FUN_082afef8");
int isInTable(int *position, short heading, short nextHeading, int action) __asm__("FUN_082b005c");

class CRGManeuverTable {
public:
    CRGManeuverTable();
    ~CRGManeuverTable();
    int contains(CRGManeuver *maneuver) __asm__("FUN_082c46b8");

    int m_count;
};

bool CRGManeuverCalc::applyAction(CRGManeuver *maneuver, int action)
{
    if (!CRGRoundabouts::instance()->isEnabled())
        return false;
    switch (action) {
    case 0:
        return false;
    case 1:
        maneuver->m_actionType = 1;
        return true;
    case 2:
        maneuver->m_actionType = 2;
        return true;
    case 3:
        maneuver->m_actionType = 3;
        return true;
    case 4:
        maneuver->m_actionType = 10;
        maneuver->m_direction = 2;
        return true;
    case 5:
        maneuver->m_actionType = 14;
        return true;
    case 6:
        maneuver->m_actionType = 17;
        return true;
    case 7:
        maneuver->m_actionType = 18;
        return true;
    case 8:
        maneuver->m_actionType = 20;
        return true;
    case 9:
        maneuver->m_direction = 3;
        maneuver->m_actionType = 5;
        return true;
    case 10:
        maneuver->m_actionType = 7;
        return true;
    case 11:
        setAction(maneuver, 23);
        maneuver->getFlags()->set(64);
        return true;
    }
    return false;
}

bool CRGManeuverCalc::applyDefault(CRGManeuverVector *vector, CRGManeuver *previous, const CRGJunction *junction,
                                   CRGManeuver *maneuver, int kind)
{
    if (!CRGRoundabouts::instance()->isEnabled())
        return false;
    maneuver->m_state = 0;
    switch (kind) {
    case 0:
        return false;
    case 1:
        setRoundabout(previous, junction, maneuver);
        break;
    case 2:
        setDirectionChange(junction, maneuver);
        break;
    case 4:
        setMotorwayExit(maneuver);
        break;
    case 5:
        setAction(maneuver, 14);
        break;
    case 6:
        setExitDirection(junction, maneuver);
        break;
    case 7:
        setAction(maneuver, 18);
        break;
    case 8:
        setTurnByAngle(vector, junction, maneuver, true);
        break;
    case 9:
        setLaneChange(maneuver);
        break;
    case 10:
        setFerry(junction, maneuver);
        break;
    case 11:
        setAction(maneuver, 23);
        break;
    }
    return maneuver->m_state == 4;
}

void CRGManeuverCalc::applyDescription(CRGManeuver *previous, CRGManeuverVector *vector, const CRGJunction *junction,
                                       CRGManeuver *maneuver, const char *text, int size)
{
    if (!CRGRoundabouts::instance()->isEnabled())
        return;
    while (maneuver->m_state == 4)
        switch (readNumber(&text, &size)) {
        case 1:
            if (!applyAction(maneuver, readNumber(&text, &size)))
                return;
            break;
        case 2:
            maneuver->clear();
            if (!applyDefault(vector, previous, junction, maneuver, readNumber(&text, &size)))
                return;
            break;
        case 3:
            if (!setTurn(maneuver, readAngle(&text, &size)))
                return;
            break;
        case 4:
            if (!setVectorKind(vector, readAngle(&text, &size)))
                return;
            break;
        case 5:
            if (!setExit(junction, maneuver, readNumber(&text, &size)))
                return;
            break;
        case 6:
            if (!isAngle(junction, maneuver, readAngle(&text, &size)))
                return;
            break;
        case 7:
            clearLanes(maneuver);
            break;
        case 8:
            if (!readSign(maneuver, &text, &size))
                return;
            break;
        default:
            return;
        }
}

void CRGManeuverCalc::suppressKnown(int state, CRGManeuver *maneuver)
{
    if (maneuver && maneuver->isValid()) {
        bool isKnown = false;
        if (!CRGRoundabouts::instance()->isEnabled()) {
            CRGManeuverTable table;
            if (table.contains(maneuver))
                isKnown = true;
        } else {
            if (isInTable(&maneuver->m_x, maneuver->m_heading, maneuver->m_nextHeading,
                          getTableAction(maneuver->m_actionType)))
                isKnown = true;
        }
        if (isKnown) {
            rgTrace(g_guidanceTrace, s_blackManeuver, maneuver->m_x, maneuver->m_y, maneuver->m_heading,
                    maneuver->m_nextHeading);
            maneuver->m_state = state;
        }
    }
}
