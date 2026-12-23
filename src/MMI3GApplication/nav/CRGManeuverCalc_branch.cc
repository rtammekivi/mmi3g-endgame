/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-builtin -fno-rtti -fno-strict-aliasing */
#include "CRGManeuverCalc.h"
#include "navTrace.h"

extern char guidanceTrace[] __asm__("d_09cb7b44");
extern char guidanceError[] __asm__("d_09cb7b74");
extern const char s_tooManyBranches[] __asm__("s_0945bcd8");
extern const char s_onlyMainRoad[] __asm__("s_0945bd08");
extern const char s_threeWayFork[] __asm__("s_0945bd38");
extern const char s_unknownBranch[] __asm__("s_0945bd70");
extern const char s_falseThreeWayFork[] __asm__("s_0945bda4");
extern const char s_falseFork[] __asm__("s_0945bdd4");
extern const char s_straightOn[] __asm__("s_0945be00");

void CRGManeuverCalc::setBranch(CRGJunction *junction, CRGManeuver *maneuver, bool isForced, short exits)
{
    if (junction->m_branches > 2) {
        navTrace(guidanceError, s_tooManyBranches, junction->m_branches);
        if (junction->m_branchLinks && junction->m_branchKind == 2) {
            navTrace(guidanceTrace, s_onlyMainRoad);
            junction->m_branches = 2;
            junction->m_branchIndex = junction->m_otherBranchIndex;
        }
    }
    if (junction->m_branches == 2) {
        navTrace(guidanceTrace, s_threeWayFork);
        setAction(maneuver, 18);
        switch (junction->m_branchIndex) {
        case 0:
            maneuver->m_direction = 1;
            break;
        case 1:
            maneuver->m_direction = 3;
            break;
        case 2:
            maneuver->m_direction = 2;
            break;
        default:
            navTrace(guidanceError, s_unknownBranch, junction->m_branchIndex);
            maneuver->m_direction = 2;
            break;
        }
    } else {
        if (junction->m_isSmall && junction->m_nextAngle > 55) {
            if (junction->m_exits == 2 && junction->m_exitIndex == 1) {
                navTrace(guidanceTrace, s_falseThreeWayFork);
                setAction(maneuver, 18);
                maneuver->m_direction = 3;
            } else if (junction->m_exits == 1 && junction->m_turnKind == 2) {
                navTrace(guidanceTrace, s_falseFork);
                setAction(maneuver, 5);
                maneuver->m_direction = 3;
            }
        }
        if (maneuver->m_state != 4) {
            if (m_turnDirection && junction->m_isMotorway) {
                maneuver->m_direction = m_turnDirection;
            } else if (junction->m_exits == 1) {
                if (junction->m_exitIndex)
                    junction->m_direction = 2;
                else
                    junction->m_direction = 1;
                if (!exits && !junction->m_branches) {
                    if (junction->m_angle < 10 && junction->m_nextAngle > 70) {
                        setAction(maneuver, 5);
                        junction->m_direction = 3;
                    } else if (junction->m_direction == 2 && junction->m_signedAngle < -15) {
                        setAction(maneuver, 2);
                        junction->m_direction = 1;
                        maneuver->m_sharpness = 1;
                    } else if (junction->m_direction == 1 && junction->m_signedAngle > 15) {
                        setAction(maneuver, 2);
                        junction->m_direction = 2;
                        maneuver->m_sharpness = 1;
                    }
                }
                maneuver->m_direction = junction->m_direction;
            } else if (junction->m_roads == 1) {
                if (m_isTurningRight)
                    junction->m_direction = 2;
                else
                    junction->m_direction = 1;
                maneuver->m_direction = junction->m_direction;
            } else if (junction->m_branches == 1) {
                if (junction->m_branchIndex)
                    junction->m_direction = 2;
                else
                    junction->m_direction = 1;
                maneuver->m_direction = junction->m_direction;
            } else if (junction->m_roads == 2 && !junction->m_straightRoads && junction->m_isRoundabout) {
                navTrace(guidanceTrace, s_straightOn);
                junction->m_direction = 3;
                maneuver->m_direction = 3;
                maneuver->m_state = 4;
                maneuver->m_sharpness = 0;
                maneuver->m_actionType = 18;
            } else {
                maneuver->m_direction = junction->m_direction;
            }
        }
        if (!isForced && !junction->m_isLeftOut && junction->m_isKeepingSide) {
            if ((!junction->m_isRight && maneuver->m_direction == 2) || (junction->m_isRight && maneuver->m_direction == 1)) {
                maneuver->m_direction = 0;
                return;
            }
        }
        if (exits) {
            setTurnOff(junction, maneuver, isForced);
            return;
        }
        if (!maneuver->m_state) {
            maneuver->m_actionType = 17;
            maneuver->m_state = 4;
        }
    }
    if (!junction->m_isPlain && (m_link.crossing() != 0) & (isForced == 0))
        maneuver->m_isCrossing = 1;
}
