/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
#include "CRoutePlanDriver.h"

extern const char unclassifiedLane[] __asm__("s_0947c030");
extern const char laneMissing[] __asm__("s_0947c058");

int CRoutePlanDriver::evaluate(CRoutePlan &plan)
{
    plan.m_corridor.clearStates();
    for (unsigned index = 0; index < plan.m_corridor.laneCount(); index++) {
        if (index >= plan.laneCount()) {
            routeTrace.print(laneMissing);
            return 0;
        }
        SRouteLane &lane = plan.m_corridor.lane(index);
        CDatabaseLane &source = plan.lane(index);
        if (source.isBlocked()) {
            lane.m_state = SRouteLane::FORBIDDEN;
        } else {
            int isLeaving = 0;
            for (unsigned i = 0; i < source.connections().size(); i++) {
                unsigned target = source.connections().at(i).m_lane;
                if (source.connections().at(i).vector() != plan.m_progress.m_options.m_value
                    || target >= plan.m_matcher.laneCount()) {
                    isLeaving = 1;
                    switch (lane.m_state) {
                    case SRouteLane::UNKNOWN:
                        lane.m_state = isLeaving;
                        break;
                    case SRouteLane::RECOMMENDED:
                        lane.m_state = SRouteLane::ALTERNATIVE;
                        break;
                    }
                } else if (plan.m_matcher.lane(target).hasFlag(SRouteLane::CLOSED)) {
                    lane.m_state = SRouteLane::FORBIDDEN;
                } else {
                    switch (plan.m_matcher.lane(target).m_state) {
                    case SRouteLane::FORBIDDEN:
                        if (lane.m_state == SRouteLane::ALTERNATIVE || lane.m_state == SRouteLane::RECOMMENDED)
                            lane.m_state = SRouteLane::ALTERNATIVE;
                        else
                            lane.m_state = SRouteLane::FORBIDDEN;
                        break;
                    case SRouteLane::ALTERNATIVE:
                        lane.m_state = SRouteLane::ALTERNATIVE;
                        break;
                    case SRouteLane::RECOMMENDED:
                        switch (lane.m_state) {
                        case SRouteLane::UNKNOWN:
                        case SRouteLane::RECOMMENDED:
                            lane.m_state = SRouteLane::RECOMMENDED;
                            break;
                        default:
                            lane.m_state = SRouteLane::ALTERNATIVE;
                            break;
                        }
                        break;
                    default:
                        routeTrace.print(unclassifiedLane);
                        lane.m_state = SRouteLane::FORBIDDEN;
                        break;
                    }
                }
            }
            if (isLeaving && lane.m_state == SRouteLane::RECOMMENDED)
                lane.m_state = SRouteLane::ALTERNATIVE;
        }
    }
    return classify(plan);
}
