/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-builtin -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#include "CRGManeuverCalc.h"

struct CRGRoundaboutShape {
    signed char m_curvature;
    int m_leftDirection;
    int m_rightDirection;
    int m_sharpness;
};

void rgTrace(void *ctx, const char *format, ...) __asm__("FUN_08e832b0");
int hasCrossingAhead(void *vector) __asm__("FUN_0829b3d8");
extern char g_maneuverTrace[] __asm__("d_09cb7b34");
extern char g_guidanceTrace[] __asm__("d_09cb7b44");
extern const char s_destinationInRoundabout[] __asm__("s_0945beec");
extern const char s_smallRoundabout[] __asm__("s_0945bf18");
extern bool g_isRoundaboutMarked __asm__("d_09a5b27b");
extern bool g_hasRoundaboutShapes __asm__("d_098749b6");
extern const CRGRoundaboutShape g_roundaboutShapes[] __asm__("s_0945c1a8");

int CRGManeuverCalc::calculateRoundabout(CRGManeuver *previous, void *vector, const CRGJunction *junction,
                                         CRGManeuver *maneuver)
{
    int isSmall = isSmallRoundabout(maneuver);

    if (g_isRoundaboutMarked || isSmall)
        maneuver->getFlags()->set(8);
    if (m_link.isDestination()) {
        maneuver->m_direction = junction->m_isRight ? 2 : 1;
        maneuver->m_actionType = 2;
        maneuver->m_state = 4;
        maneuver->m_sharpness = 0;
        maneuver->m_turns.clear();
        rgTrace(g_maneuverTrace, s_destinationInRoundabout);
        return 1;
    }
    int isCrossing = 0;
    if (junction->m_isRoundabout && !junction->m_isKnown)
        isCrossing = 1;
    else if (junction->m_isRoundabout && !junction->m_isSquare && junction->m_hasEntry && junction->m_hasExit &&
             junction->m_entries > 0) {
        if (!junction->m_isCrossed)
            isCrossing = 1;
        else if (junction->m_leaving > 1)
            isCrossing = 1;
        else if (junction->m_isSmall && junction->m_isSharp && junction->m_isForced)
            isCrossing = 1;
    }
    setEntryLanes(junction, maneuver);
    if (g_hasRoundaboutShapes && !isDestination() && junction->m_isWide && !junction->m_isDivided) {
        int curvature = maneuver->m_pos.m_shape.m_curvature;
        if (junction->m_isTight)
            curvature = 100;
        unsigned int i = 0;
        while (i <= 6 && curvature < g_roundaboutShapes[i].m_curvature)
            i++;
        maneuver->m_state = 4;
        maneuver->m_actionType = 21;
        maneuver->m_direction =
            junction->m_isRight ? g_roundaboutShapes[i].m_rightDirection : g_roundaboutShapes[i].m_leftDirection;
        maneuver->m_sharpness = g_roundaboutShapes[i].m_sharpness;
    } else {
        if (isSmall) {
            maneuver->m_actionType = 8;
            rgTrace(g_guidanceTrace, s_smallRoundabout);
        } else
            maneuver->m_actionType = isDestination() ? 15 : 14;
        countExits(junction, maneuver);
    }
    if (isCrossing && !hasCrossingAhead(vector))
        maneuver->m_isCrossing = 2;
    checkFollowingBend(junction, maneuver);
    return 1;
}
