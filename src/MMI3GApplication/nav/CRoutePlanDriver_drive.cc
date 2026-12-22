/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#include "CRoutePlanDriver.h"

int CRoutePlanDriver::drive(CRoutePlan &plan, int event, int &distance)
{
    int step = plan.nextStep(event);
    switch (step) {
    case 0:
    case 1:
        return step;
    case 2:
        if (plan.m_step.m_options.isUnplanned())
            plan.m_corridor.start();
        plan.m_corridor.reset();
        break;
    }
    do {
        plan.m_matcher.match(plan.m_corridor);
        plan.m_progress.m_options = plan.m_step.m_options;
        if (!load(plan, event, distance))
            return 0;
        plan.advance();
        if (plan.isInterrupted())
            return 0;
        int result = evaluate(plan);
        if (result != 2)
            return result;
        plan.m_progress.m_distance = distance;
    } while (!isRepeated(plan, event, distance));
    if (!plan.m_corridor.isComplete())
        return 1;
    return 2;
}
