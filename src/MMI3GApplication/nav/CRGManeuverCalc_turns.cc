/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-builtin -fno-rtti -fno-strict-aliasing */
#include "CRGManeuverCalc.h"

extern const signed char g_isRightHandTraffic[4][2] __asm__("d_094329f8");
int getWayType(void *route, int index) __asm__("FUN_08298714");
int isTurnOff(void *route, int index) __asm__("FUN_0829865c");
int isBranch(void *route, int index) __asm__("FUN_0829869c");
int getHeading(void *route, int index) __asm__("FUN_082989d4");
int getAngleBetween(int heading, int previous) __asm__("FUN_08e80cf8");
void setGuidance(int *guidance, char kind) __asm__("FUN_0828c862");

void CRGManeuverCalc::setExitDirection(const CRGJunction *junction, CRGManeuver *maneuver)
{
    maneuver->m_direction = junction->m_direction;
    if (junction->m_exitIndex == 0)
        maneuver->m_direction = 1;
    if (junction->m_exits == junction->m_exitIndex)
        maneuver->m_direction = 2;
    if (junction->m_exits == 1) {
        if (junction->m_angle <= 9 && junction->m_nextAngle > 70) {
            setAction(maneuver, 5);
            maneuver->m_direction = 3;
        } else if (junction->m_exitIndex && junction->m_signedAngle < -15) {
            setAction(maneuver, 2);
            maneuver->m_direction = 1;
            maneuver->m_sharpness = 1;
        } else if (junction->m_exitIndex == 0 && junction->m_signedAngle > 15) {
            setAction(maneuver, 2);
            maneuver->m_direction = 2;
            maneuver->m_sharpness = 1;
        }
    }
    if (junction->m_exits && maneuver->m_state == 0) {
        maneuver->m_sharpness = 0;
        maneuver->m_actionType = 5;
        maneuver->m_state = 4;
    }
}

void CRGManeuverCalc::checkFollowingBend(const CRGJunction *junction, CRGManeuver *maneuver)
{
    for (int i = maneuver->m_way.m_offset + 1; i < maneuver->m_nextWay.m_index; i++) {
        if (getWayType(m_route, i) == 1)
            return;
        if (isTurnOff(m_route, i) || isBranch(m_route, i)) {
            int previous = getHeading(m_route, i - 1);
            int bend = getAngleBetween(getHeading(m_route, i), previous);
            if ((junction->m_isRight && bend < -60) != 0 || (!junction->m_isRight && bend > 60) != 0)
                setGuidance(&maneuver->m_guidance, 8);
            return;
        }
    }
}

void CRGManeuverCalc::setCountedTurn(const CRGJunction *junction, CRGManeuver *maneuver, int action)
{
    maneuver->m_state = 4;
    maneuver->m_actionType = action;
    maneuver->m_direction = junction->m_direction;
    maneuver->m_sharpness = 0;
    if (junction->m_isRoundabout && junction->m_isPassed) {
        maneuver->m_direction = 3;
        return;
    }
    switch (junction->m_turnRoads) {
    case 0:
        if (junction->m_angle > 134)
            maneuver->m_sharpness = 2;
        break;
    case 1:
        if (junction->m_turnIndex) {
            if ((junction->m_isWide || junction->m_isNarrow) && junction->m_angle > 60)
                maneuver->m_sharpness = 2;
        } else if (junction->m_angle <= 119)
            maneuver->m_sharpness = 1;
        break;
    case 2:
        if (junction->m_turnIndex == 0)
            maneuver->m_sharpness = 1;
        else if (junction->m_turnIndex == 1)
            maneuver->m_sharpness = 3;
        else if (junction->m_turnIndex == 2)
            maneuver->m_sharpness = 2;
        break;
    default:
        if (junction->m_turnIndex == 0)
            maneuver->m_sharpness = 1;
        else if (junction->m_turnIndex == junction->m_turnRoads)
            maneuver->m_sharpness = 2;
        else {
            maneuver->m_sharpness = 4;
            maneuver->m_turnNumber = junction->m_turnRoads - junction->m_turnIndex + 1;
        }
    }
}

void CRGManeuverCalc::setTurnOff(const CRGJunction *junction, CRGManeuver *maneuver, bool isForced)
{
    if (!junction->m_isSlipRoad || junction->m_isMotorway || isForced || junction->m_isSlipExit) {
        maneuver->m_sharpness = 0;
        if (!m_leftLinks)
            maneuver->m_direction = 1;
        else if (!m_rightLinks)
            maneuver->m_direction = 2;
        else
            maneuver->m_direction = 3;
        if (m_leftLinks + m_rightLinks > 1)
            maneuver->m_actionType = 18;
        maneuver->m_state = 4;
        if (m_linkClass == 5 && !g_isRightHandTraffic[m_linkDirection][m_country]) {
            if (maneuver->m_actionType == 0)
                maneuver->m_actionType = 17;
        } else {
            if (maneuver->m_actionType == 0)
                maneuver->m_actionType = 11;
            maneuver->getFlags()->clear(16);
        }
        if (!junction->m_isPlain && m_link.isCrossing() && (!isForced || junction->m_isForced))
            maneuver->m_isCrossing = 1;
        maneuver->m_nameState[1] = 0;
    }
}
