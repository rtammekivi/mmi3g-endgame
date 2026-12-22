/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
#include "CRoutePlanDriver.h"

extern const char laneInfoSet[] __asm__("s_0947bee4");
extern const char noRecommendation[] __asm__("s_0947bf2c");
extern const char laneCounts[] __asm__("s_0947bf80");
extern const char noConnections[] __asm__("s_0947bfac");
extern const char noLanes[] __asm__("s_0947bfe4");

struct SRouteSettings {
    int m_0[8];
    int m_mode;
};

struct SRouteManeuver;

extern SRouteSettings routeSettings __asm__("d_09a5b274");
extern bool isLaneInfoEnabled __asm__("d_09a5b27e");
extern int turnCount __asm__("d_09a32f84");
extern int straightCount __asm__("d_09a32f88");

SRouteManeuver *crossManeuver(SRouteCross *cross) __asm__("FUN_082a41f8");
int maneuverDistance(SRouteManeuver *maneuver) __asm__("FUN_0829438c");

int CRouteCrossDriver::isRepeated(CRoutePlan &plan, int event, int &distance)
{
    if (!plan.m_position.m_cross)
        return 1;
    if (distance > plan.m_position.m_cross->m_span.m_end && !isRouteEnd(event, distance) && !isRouteBranch(event, distance))
        return 0;
    return 1;
}

bool CRouteCrossDriver::isLoaded(CRoutePlan &plan, int event, int &distance)
{
    if (!plan.m_corridor.isActive())
        return true;
    if (!plan.m_position.m_cross)
        return true;
    if (distance <= plan.m_position.m_cross->m_span.m_start)
        return true;
    if (isRouteEnd(event, distance) || isRouteBranch(event, distance))
        return true;
    return false;
}

int CRoutePlanDriver::load(CRoutePlan &plan, int event, int &distance)
{
    do {
        distance--;
        plan.m_step.m_options.m_value = routeVector(event, distance);
        if (!plan.nextStep(event))
            return 0;
        plan.link(plan.m_corridor, plan.m_step.m_options.m_value, plan.m_matcher);
    } while (!isLoaded(plan, event, distance));
    return 1;
}

int CRouteLaneDriver::isRepeated(CRoutePlan &plan, int event, int &distance)
{
    SRoutePosition &position = plan.m_position;
    if (!position.m_cross)
        return 1;
    if (distance <= position.m_cross->m_span.m_end)
        return 1;
    if (routeSettings.m_mode == 1 || !isLaneInfoEnabled || plan.m_corridor.isActive())
        return 0;
    if (distance == maneuverDistance(crossManeuver(position.m_cross)) && distance != position.m_cross->m_span.m_end) {
        routeTrace.print(laneInfoSet, distance, maneuverDistance(crossManeuver(position.m_cross)));
        return 1;
    }
    return 0;
}

bool CRouteLaneDriver::isLoaded(CRoutePlan &plan, int event, int &distance)
{
    if (plan.m_corridor.isActive()) {
        if (isRouteTurn(event, distance))
            turnCount++;
        else
            straightCount++;
        if (distance >= 0 && turnCount <= 9 && straightCount <= 2)
            return 0;
    }
    straightCount = 0;
    turnCount = 0;
    return 1;
}

int CRoutePlanDriver::classify(CRoutePlan &plan)
{
    int recommended = plan.m_corridor.count(isRecommendedLane);
    int alternatives = plan.m_corridor.count(isAlternativeLane);
    if ((recommended == 0) & (alternatives != 0)) {
        routeTrace.print(noRecommendation, alternatives);
        for (unsigned i = 0; i < plan.m_corridor.laneCount(); i++) {
            if (plan.m_corridor.lane(i).m_state == SRouteLane::ALTERNATIVE)
                plan.m_corridor.lane(i).m_state = SRouteLane::RECOMMENDED;
        }
        recommended = alternatives;
        alternatives = 0;
    }
    routeTrace.print(laneCounts, recommended, alternatives);
    if (!plan.m_corridor.count(isConnectedLane)) {
        routeTrace.print(noConnections, plan.m_step.m_options.m_value, plan.m_progress.m_options.m_value);
        return 1;
    }
    if (!(recommended | alternatives)) {
        routeTrace.print(noLanes, plan.m_step.m_options.m_value, plan.m_progress.m_options.m_value);
        return 1;
    }
    return 2;
}
