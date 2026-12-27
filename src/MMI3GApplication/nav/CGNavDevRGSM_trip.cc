/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN13CGNavDevLanesC1Ev=0x080c1658 _ZN13CGNavDevLanesD1Ev=0x080bbe80 _ZN13CNavTripStartC1Ev=0x08e3a9fc _ZN13CNavTripStartD1Ev=0x08e3aab0 _ZN14CNavTripChangeC1Ev=0x08e3ce54 _ZN14CNavTripChangeD1Ev=0x08e3cec4 _ZN15CHBMemoryStreamC1Ev=0x0807dd08 _ZN15CHBMemoryStreamD1Ev=0x0807d524 _ZN15CNavRouteOptionC1Ev=0x0833d098 _ZN15CNavRouteOptionD1Ev=0x0833d48c _ZN16CGNavDevByteListC1Ev=0x08085636 _ZN16CGNavDevByteListD1Ev=0x0808588c _ZN16CGNavDevSignpostC1Ev=0x08340e70 _ZN16CGNavDevSignpostD1Ev=0x08052a70 _ZN18CNavTripDefinitionC1Ei=0x08e31f4c _ZN18CNavTripDefinitionD1Ev=0x08e322b0 _ZN20CGManeuverDescriptorC1Ev=0x0833fb94 _ZN20CGManeuverDescriptorD1Ev=0x0833fb48 _ZN24CGNavDevManeuverDistanceC1Ev=0x08345548 _ZN24CGNavDevManeuverDistanceD1Ev=0x0834557e _ZN26CGNavDevRerouteInformationC1Ev=0x08338c74 _ZN27CGNavDevDistanceInformationC1Ev=0x08335684 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 memcpy=0x08049910 */
#include "CGNavDevCtrl.h"

extern const char s_sendingRequestRouteNewTripRoute[] __asm__("s_098407e8");
extern const char s_callingChangeRouteOptionsHandleDestOptNode[] __asm__("s_09840704");
extern const CHBTraceInfo traceNavigationTopicRG __asm__("d_09d0f510");

void CGNavDevRGSM::requestNewTrip(const CNavRoute &route)
{
    CHBTrace trace(&traceNavigationTopicRG);
    m_route = route;
    CNavTripDefinition definition(8);
    definition = navTripDefinition(definition, route);
    if (trace.isEnabled(64))
        trace.debug(s_sendingRequestRouteNewTripRoute, route.toString().c_str());
    setGuidanceState(GUIDANCE_CALCULATING);
    observe(0x260, 1);
    CNavTripStart start;
    if (m_hasStartPosition) {
        start = navTripStart(start, m_startPosition);
        m_hasStartPosition = 0;
    }
    controller()->device().requests().newTrip(definition, 0, start);
}

void CGNavDevRGSM::changeRouteOptions(const int &routeHandle, const unsigned char &destination, const CHBString &node, const CNavRouteOption &options)
{
    CHBTrace trace(&traceNavigationTopicRG);
    if (trace.isEnabled(64))
        trace.debug(s_callingChangeRouteOptionsHandleDestOptNode, routeHandle, destination, options.toString().c_str(), node.c_str());
    CNavRouteCriteria criteria;
    int count = 32;
    criteria = navRouteCriteria(criteria, count, options);
    CGNavDevByteList list;
    for (int i = 0; i < count; i++)
        list.append(criteria.m_criteria[i]);
    observe(0xf60, 1);
    m_changeRequest = controller()->device().requests().changeTrip(routeHandle, destination, node, list, CNavTripChange());
}

void CGNavDevRGSM::onRouteGuidanceStopped()
{
    removeObservation(0x27a);
    controller()->setRG_DistanceToNextManeuver(CGNavDevManeuverDistance());
    removeObservation(0xdf4);
    m_destinationId = -1;
    m_isDestinationReached = 0;
    removeObservation(0x27b);
    {
        CHBString street;
        controller()->setRG_CurrentStreet(street);
    }
    removeObservation(0x27c);
    {
        CHBString street;
        controller()->setRG_TurnToStreet(street);
    }
    removeObservation(0x47d);
    removeObservation(0x47f);
    controller()->setRG_NextManeuverDescriptor(CGManeuverDescriptor());
    removeObservation(0xd7e);
    controller()->setRG_NextManeuverDescriptorEx(CGManeuverDescriptor());
    removeObservation(0xe7e);
    controller()->setRG_NextManeuverIcon(CHBMemoryStream());
    removeObservation(0xf7f);
    controller()->setRG_DistanceInformation(CGNavDevDistanceInformation());
    removeObservation(0xf67);
    controller()->setRG_DistanceToNextDestination(0);
    controller()->setRG_AirDistanceToNextDestination(0);
    controller()->setRG_TimeToNextDestination(0);
    controller()->setRG_DirectionToNextDestination(0);
    removeObservation(0xf64);
    controller()->setRG_UnfulfilledRouteOptions(CNavRouteOption());
    removeObservation(0xfb2);
    controller()->setRG_LaneRecommendation(CGNavDevLanes());
    removeObservation(0xf8b);
    {
        CGNavDevSignpost signpost;
        controller()->setRG_SignpostDescription(signpost);
    }
    removeObservation(0xf8d);
    controller()->setRG_RerouteInformation(CGNavDevRerouteInformation());
}
