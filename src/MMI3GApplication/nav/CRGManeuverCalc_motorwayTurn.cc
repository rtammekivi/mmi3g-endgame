/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-builtin -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: abs=0x0804cdac */
#include "CRGManeuverCalc.h"

extern "C" int abs(int);
int isWayListed(void *route, int index) __asm__("FUN_082985bc");
int isWayMotorway(int *way) __asm__("FUN_0828c528");
int isEachWay(void *route, int (*check)(int *way), int last, int first) __asm__("FUN_08298da4");

int CRGManeuverCalc::setMotorwayTurn(const CRGJunction *junction, CRGManeuver *maneuver)
{
    if (junction->m_isTurnPoint && !junction->m_isKnown)
        return 1;
    if (junction->m_isBranchPoint && !junction->m_exits)
        return 1;
    if (junction->m_isTollRoad && junction->m_isInterchange && junction->m_isFerry && junction->m_roads == 1) {
        if (junction->m_isMotorway) {
            setTurnOff(junction, maneuver, true);
            return 1;
        }
        setFerry(junction, maneuver);
        return 1;
    }
    if (junction->m_isInterchange && junction->m_isSmall && junction->m_nextAngle > 135)
        return 1;
    if (junction->m_entryLinks && junction->m_isInterchange && junction->m_exits == 1 && !junction->m_mainRoads
        && ((!junction->m_isRight && !m_leftLinks) || (junction->m_isRight && !m_rightLinks))) {
        if (junction->m_isRoundabout && junction->m_branches > 0 && !junction->m_sideRoads) {
            if (junction->m_hasEntry && junction->m_leaving > 0 && m_linkKind) {
                setExitDirection(junction, maneuver);
                return 1;
            }
            if (junction->m_junctionState && junction->m_isMotorway) {
                setBranch(junction, maneuver, false, junction->m_junctionExits);
                return 1;
            }
            setFerry(junction, maneuver);
            return 1;
        }
        if (junction->m_entryLinks == 2 && junction->m_isJunctionEnd && junction->m_isSplit) {
            if (!junction->m_entries) {
                setFerry(junction, maneuver);
                return 1;
            }
            if (junction->m_exitLanes >= junction->m_entryLinks) {
                setFerry(junction, maneuver);
                return 1;
            }
        }
    }
    if (junction->m_isSlipRoad && junction->m_isSlipExit) {
        setTurnOff(junction, maneuver, true);
        return 1;
    }
    if (junction->m_isBranchPoint && junction->m_isParallel && !junction->m_isMerged && junction->m_isSlipExit
        && junction->m_exits == 1) {
        if ((!junction->m_isRight && !m_rightLinks) || (junction->m_isRight && !m_leftLinks)) {
            setBranch(junction, maneuver, true, 0);
            return 1;
        }
        setFerry(junction, maneuver);
        return 1;
    }
    if (junction->m_isBranchPoint && junction->m_exits == 1 && junction->m_mainRoads == 1 && !junction->m_isMotorway
        && junction->m_isRoundabout
        && ((!junction->m_isRight && !m_rightLinks) || (junction->m_isRight && !m_leftLinks))) {
        if (isWayListed(m_route, maneuver->m_wayEndIndex)
            && isEachWay(m_route, isWayMotorway, maneuver->m_wayEndIndex, maneuver->m_way.m_offset)) {
            setTurnOff(junction, maneuver, true);
            return 1;
        }
        if (!junction->m_ways && maneuver->m_way.m_offset > 2) {
            setTurnOff(junction, maneuver, true);
            return 1;
        }
        if (!junction->m_throughRoads && junction->m_leaving <= 1) {
            if (!junction->m_isNamed && junction->m_isRepeated && junction->m_isPassed)
                return 1;
            if (junction->m_isSlipRoad && !junction->m_isSlipExit
                && !hasJunctionAhead(maneuver->m_way.m_offset, maneuver->m_wayEndIndex - 1))
                return 1;
            setTurnOff(junction, maneuver, true);
            return 1;
        }
        if (junction->m_isLastRoad && junction->m_entries <= 0) {
            setTurnOff(junction, maneuver, false);
            return 1;
        }
        if (junction->m_isJunctionEnd && junction->m_isInterchange && junction->m_isOnMainRoad
            && junction->m_mainRoads) {
            setTurnOff(junction, maneuver, false);
            return 1;
        }
        return 1;
    }
    if (junction->m_isOnMainRoad && junction->m_isInterchange && junction->m_exits) {
        if (junction->m_isMotorway) {
            setTurnOff(junction, maneuver, false);
            return 1;
        }
        if (junction->m_exits == 1 && junction->m_mainRoads == 1 && !junction->m_isLastRoad
            && !junction->m_isExcluded) {
            if (junction->m_angle < 15 && abs(junction->m_angle - junction->m_nextAngle) < 15) {
                setTurnOff(junction, maneuver, false);
                return 1;
            }
            if (junction->m_angle > 30 && abs(junction->m_nextAngle) > 30) {
                setTurnOff(junction, maneuver, false);
                return 1;
            }
        }
    }
    if (junction->m_isTurnPoint && junction->m_exits && !junction->m_isExcluded
        && setNarrowTurn(junction, maneuver))
        return 1;
    return 0;
}
