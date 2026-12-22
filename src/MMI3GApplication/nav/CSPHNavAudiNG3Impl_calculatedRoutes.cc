/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN20CCalculatedCostsListC1Ev=0x0856a2c4 _ZN20CCalculatedCostsListD1Ev=0x08563d10 _ZN21CCalculatedRouteCostsC1Ev=0x0856a2ac _ZN18CNavSegmentKeyListD1Ev=0x08563ce8 */
#include "CSPHNavAudiNG3Impl.h"

extern const CHBTraceInfo traceCalculatedRoutes __asm__("d_09ce0930");
extern const char s_routeState[] __asm__("s_0956754c");
extern const char s_calculationFailed[] __asm__("s_09567598");
extern const char s_triggerRouteNotPossible[] __asm__("s_095675f4");
extern const char s_routeNotPossible[] __asm__("s_09566e24");
extern const char s_sentRoute[] __asm__("s_09567648");

void CSPHNavAudiNG3Impl::sendRouteListToHmi(CCalculatedRouteEntries &routes)
{
    CHBTrace trace(&traceCalculatedRoutes);
    CCalculatedCostsList list;
    CCalculatedRouteCosts costs;
    for (int i = 0; i < routes.count(); i++) {
        resetCosts(costs);
        costs.m_calculationState = 4;
        for (int j = 0; j < routes[i].m_sections.count(); j++) {
            const CRouteCostEntry &section = static_cast<CRouteCostEntry &>(routes[i].m_sections.at(j));
            costs.m_distance += section.m_distance;
            costs.m_time += section.m_time;
            costs.m_motorway += section.m_motorway;
            costs.m_toll += section.m_toll;
            costs.m_hasFerry = (costs.m_hasFerry | section.m_isFerry) != 0;
            costs.m_isTimeDependent = (costs.m_isTimeDependent | section.m_isCarTrain) != 0;
            costs.m_hasTunnel = (costs.m_hasTunnel | section.m_isTunnel) != 0;
            costs.m_isTimeRestricted = (costs.m_isTimeRestricted | section.m_isTimeDependent) != 0;
            costs.m_hasTimeRestriction = (costs.m_hasTimeRestriction | section.m_hasTimeRestriction) != 0;
            costs.m_hasRestriction = (costs.m_hasRestriction | section.m_hasRestriction) != 0;
            CNavSegmentKey key;
            section.m_key.read(key);
            costs.m_segments.append(key);
            if (trace.isEnabled(64))
                trace.debug(s_routeState, i, j, routes[i].state(j));
            unsigned int state;
            switch (routes[i].state(j)) {
            case 0:
                state = 0;
                break;
            case 1:
                state = 1;
                break;
            case 2:
                state = 2;
                break;
            case 3:
                state = 3;
                break;
            case 4:
                if (m_isRouteRequested) {
                    m_isRouteRequested = 0;
                    if (trace.isEnabled(64))
                        trace.debug(s_calculationFailed, i, j);
                    if (trace.isEnabled(64))
                        trace.debug(s_triggerRouteNotPossible);
                    m_voice->trigger(CHBString(s_routeNotPossible), 5);
                    cancelRouteCalculation();
                }
                return;
            default:
                state = 0;
                break;
            }
            if (state < costs.m_calculationState)
                costs.m_calculationState = state;
        }
        if (trace.isEnabled(64))
            trace.debug(s_sentRoute, i, costs.m_distance, costs.m_time, costs.m_motorway, costs.m_toll, costs.m_hasFerry,
                        costs.m_hasTunnel, costs.m_isTimeRestricted, costs.m_hasTimeRestriction, costs.m_hasRestriction);
        list.append(costs);
    }
    sendCalculatedCosts(list);
}
