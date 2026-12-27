/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-builtin -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#include "CRGManeuverCalc.h"

extern const signed char g_isRightHandTraffic[4][2] __asm__("d_094329f8");

void turnOff(CRGManeuverCalc *calc, const CRGJunction *junction, CRGManeuver *maneuver,
             char isForced) __asm__("FUN_0828d004");

struct CRGNextWay {
    int isFerry() const { return m_attributes & 0x2000; }

    int m_0[7];
    int m_attributes;
};

static inline int isRightHand(const CRGManeuverCalc *calc)
{
    return g_isRightHandTraffic[calc->m_linkDirection][calc->m_country];
}

int CRGManeuverCalc::setNarrowTurn(const CRGJunction *junction, CRGManeuver *maneuver)
{
    if (junction->m_mainRoads >= junction->m_exits && !junction->m_isInterchange && !junction->m_isMotorway)
        return 1;
    if (junction->m_throughRoads >= junction->m_exits && !junction->m_isMotorway)
        return 1;
    if (junction->m_isInterchange && junction->m_isFerry && !junction->m_isMotorway && !junction->m_isTunnel) {
        setFerry(junction, maneuver);
        return 1;
    }
    if (junction->m_isInterchange && junction->m_isFerry && !junction->m_isMotorway) {
        setFerry(junction, maneuver);
        return 1;
    }
    if (junction->m_isTollRoad && ((const CRGNextWay *)&maneuver->m_nextWay)->isFerry()) {
        setFerry(junction, maneuver);
        return 1;
    }
    if (junction->m_entryLinks == 1 && junction->m_exitLinks == 1 && junction->m_mainRoads == 1
        && junction->m_exits == 1
        && ((junction->m_isRight && m_leftLinks == 1) || (!junction->m_isRight && !m_leftLinks))) {
        if (junction->m_isSharp)
            return 1;
        if (junction->m_sideRoads == 1)
            return 1;
        if (junction->m_isRamp && isRightHand(this)) {
            setFerry(junction, maneuver);
            return 1;
        }
        if (junction->m_isParallel && !junction->m_isMerged && junction->m_isSlipExit && !isRightHand(this)) {
            setFerry(junction, maneuver);
            return 1;
        }
    }
    if (!junction->m_isMotorway && junction->m_exits > 1)
        return 0;
    turnOff(this, junction, maneuver, *(const char *)&junction->m_isMotorway);
    return 1;
}
