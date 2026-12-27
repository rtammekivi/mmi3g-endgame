/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN11CGSegmentIdC1Ev=0x081b030c _ZN11CGSegmentIdD1Ev=0x081b0388 _ZN13CNavSignpostsC1Ei=0x08e34118 _ZN13CNavSignpostsD1Ev=0x08e34290 _ZN15CHBMemoryStreamC1ERKS_=0x0807d454 _ZN15CHBMemoryStreamD1Ev=0x0807d524 _ZN15CNavRouteOptionC1Es=0x0833d394 _ZN15CNavRouteOptionD1Ev=0x0833d48c _ZN16CGNavDevSignpostC1Ev=0x08340e70 _ZN16CGNavDevSignpostD1Ev=0x08052a70 _ZN16CGNavDevTextListC1Ev=0x080642b0 _ZN16CGNavDevTextListD1Ev=0x0804d4b0 _ZN17CGNavDevLaneInfosC1Ev=0x08e3c890 _ZN17CGNavDevLaneInfosD1Ev=0x08e3c860 _ZN17CGNavDevSegmentIdC1Ev=0x083397bc _ZN20CGManeuverDescriptorC1Ehh=0x0833fb60 _ZN20CGManeuverDescriptorD1Ev=0x0833fb48 _ZN20CNavManeuverElementsC1Ei=0x08e37e58 _ZN20CNavManeuverElementsD1Ev=0x08e381ec _ZN24CGNavDevManeuverDistanceC1Ev=0x08345548 _ZN24CGNavDevManeuverDistanceD1Ev=0x0834557e _ZN26CGNavDevRerouteInformationC1ERK9CHBString=0x083390b4 _ZN27CGNavDevDistanceInformationC1ERKS_=0x083356b4 _ZN27CGNavDevDistanceInformationC1Eiiii=0x0833569c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"
#include "CNavSectionInfo.h"

extern const char s_receivedRGStopGuidance[] __asm__("s_0983ff70");
extern const char s_receivedRouteKillRoute[] __asm__("s_0983ff8c");
extern const char s_receivedNewTripRoutehandle[] __asm__("s_0983ffa8");
extern const char s_warningReceivedRouteHandle0InRouteNewTrip[] __asm__("s_0983ffcc");
extern const char s_receivedChangeRouteOptionsRoutehandle[] __asm__("s_09840020");
extern const char s_warningReceivedChangeRouteOptionsNonFittingHandle[] __asm__("s_0984004c");
extern const char s_receivedRGStartGuidanceRh[] __asm__("s_09840090");
extern const char s_receivedRGDistanceToNextManeuver[] __asm__("s_098400b0");
extern const char s_receivedRITripDestinationInfo[] __asm__("s_09840110");
extern const char s_destinationIDChangedTo[] __asm__("s_09840184");
extern const char s_routeGuidanceFinished[] __asm__("s_098401a0");
extern const char s_destinationWithIdReached[] __asm__("s_098401b8");
extern const char s_receivedRGCurrentPositionInfo[] __asm__("s_098401d8");
extern const char s_receivedRGTurnToInfo[] __asm__("s_0984020c");
extern const char s_receivedRGNextTurnToInfo[] __asm__("s_09840234");
extern const char s_receivedRGNextManeuverDescriptor[] __asm__("s_09840260");
extern const char s_receivedRGNextManeuverDescriptorEx[] __asm__("s_09840284");
extern const char s_receivedRGManeuverDescriptionListSize[] __asm__("s_098402ac");
extern const char s_receivedRGNextManeuverDescriptorKombiDisplay[] __asm__("s_098402dc");
extern const char s_receivedRGEstimatedTravelTimeOfNextAnnouncement[] __asm__("s_0984030c");
extern const char s_receivedDTIDistanceTimeToNextDestinationEx[] __asm__("s_09840340");
extern const char s_receivedLRLaneDescription[] __asm__("s_09840398");
extern const char s_laneMElementTypeMAttributeMSegments[] __asm__("s_098403e4");
extern const char s_firstSegment[] __asm__("s_09840418");
extern const char s_nextSegment[] __asm__("s_09840420");
extern const char s_laneDescriptionIsEmpty[] __asm__("s_09840428");
extern const char s_format[] __asm__("s_0983fb74");
extern const char s_receivedRPDeviationCalculate[] __asm__("s_09840444");
extern const char s_warnUndemandedRPDeviationCalculate[] __asm__("s_09840464");
extern const char s_receivedRouteUnfulfilledRouteOptions[] __asm__("s_09840490");
extern const char s_warnIgnoreRouteUnfulfilledRouteOptions[] __asm__("s_098404e0");
extern const char s_receivingRouteRouteSummary[] __asm__("s_09840540");
extern const char s_routeRouteSummarySizeValidStatusDetour[] __asm__("s_09840560");
extern const char s_receivingRGSignPostDescription[] __asm__("s_0984059c");
extern const char s_receivedRGSignPostDescription[] __asm__("s_098405c0");
extern const char s_receivingRGRerouteInformation[] __asm__("s_098405e8");
extern const char s_receivedRGRerouteInformation[] __asm__("s_09840608");
extern const char s_receivedMessageForGDTDeletePaths[] __asm__("s_0984062c");
extern const char s_path[] __asm__("s_09840654");
extern const char s_receivedMessageForGDTVisibilitySegId[] __asm__("s_09840664");
extern const char s_receivedMessageForGDTImportRhPath[] __asm__("s_09840694");
extern const char s_eventNotProcessedWithFuncIDCurrentState[] __asm__("s_098406c4");
extern const CHBTraceInfo traceNavigationTopicRG __asm__("d_09d0f510");
extern const CHBTraceInfo traceTopicRGGuidanceInfo __asm__("d_09d0f504");

void CGNavDevRGSM::processMessage(const CGNavDevMessage &message)
{
    if (message.functionId() == 0x275 && state() == STATE_STOPPING_ROUTE) {
        CHBTrace trace(&traceNavigationTopicRG);
        if (trace.isEnabled(64))
            trace.debug(s_receivedRGStopGuidance);
        onRouteGuidanceStopped();
        requestKillRoute();
        setState(STATE_KILLING_ROUTE);
        return;
    }
    if (message.functionId() == 0x263 && state() == STATE_KILLING_ROUTE) {
        CHBTrace trace(&traceNavigationTopicRG);
        if (trace.isEnabled(64))
            trace.debug(s_receivedRouteKillRoute);
        m_routeHandle = 0;
        m_isRouteValid = 0;
        if (m_hasStartPosition) {
            requestDetails();
            setState(STATE_GETTING_START_DETAILS);
        } else {
            requestNewTrip(m_pendingRoute);
            setState(STATE_CREATING_TRIP);
        }
        return;
    }
    if (message.functionId() == 0x260 && state() == STATE_CREATING_TRIP) {
        CHBTrace trace(&traceNavigationTopicRG);
        unsigned short handle = controller()->device().functions()->newTrip()->routeHandle().get();
        if (trace.isEnabled(64))
            trace.debug(s_receivedNewTripRoutehandle, handle);
        if (handle != 0) {
            m_isRouteValid = 1;
            m_routeHandle = handle;
            controller()->setRG_CurrentRouteHandle(m_routeHandle);
            requestStartGuidance();
            setState(STATE_STARTING_GUIDANCE);
        } else {
            trace.warning(s_warningReceivedRouteHandle0InRouteNewTrip);
            m_routeHandle = 0;
            m_isRouteValid = 0;
            setGuidanceState(GUIDANCE_INACTIVE);
            setState(STATE_IDLE);
        }
        return;
    }
    if (message.functionId() == 0xf60) {
        CHBTrace trace(&traceNavigationTopicRG);
        int handle = 0;
        if (controller()->device().requests().changedTrip(m_changeRequest, handle, 1)) {
            if (trace.isEnabled(64))
                trace.debug(s_receivedChangeRouteOptionsRoutehandle, handle);
            controller()->responseRG_ChangeRouteOptionsResult(0, handle);
        } else {
            trace.warning(s_warningReceivedChangeRouteOptionsNonFittingHandle, m_changeRequest, handle);
        }
        return;
    }
    if (message.functionId() == 0x274 && state() == STATE_STARTING_GUIDANCE) {
        CHBTrace trace(&traceNavigationTopicRG);
        unsigned short handle = controller()->device().functions()->startGuidance()->routeHandle().get();
        if (trace.isEnabled(64))
            trace.debug(s_receivedRGStartGuidanceRh, handle);
        if (m_isRestartedAfterReboot == 1) {
            if (handle == 0) {
                if (m_hasStartPosition) {
                    requestDetails();
                    setState(STATE_GETTING_START_DETAILS);
                } else {
                    requestNewTrip(m_pendingRoute);
                    setState(STATE_CREATING_TRIP);
                }
                controller()->responseRG_RestartRouteGuidanceAfterRebootResult(0, 1);
                return;
            }
            controller()->responseRG_RestartRouteGuidanceAfterRebootResult(0, 0);
        }
        m_isRestartedAfterReboot = 0;
        if (m_routeHandle == 0)
            m_routeHandle = handle;
        setGuidanceState(GUIDANCE_ACTIVE);
        observe(0x27a, 0);
        m_destinationId = -1;
        m_isDestinationReached = 0;
        observe(0xdf4, 0);
        observe(0x27b, 0);
        observe(0x27c, 0);
        observe(0x47d, 0);
        observe(0x47f, 0);
        observe(0xd7e, 0);
        observe(0xf7e, 0);
        observe(0xe7e, 0);
        observe(0xf7f, 0);
        observe(0xf67, 0);
        observe(0xf64, 0);
        observe(0xfb2, 0);
        observe(0xf8b, 0);
        observe(0xf8d, 0);
        return;
    }
    if (m_isGuidanceActive == 1 && message.functionId() == 0x27a) {
        CHBTrace trace(&traceTopicRGGuidanceInfo);
        if (trace.isEnabled(64))
            trace.debug(s_receivedRGDistanceToNextManeuver, controller()->device().functions()->maneuverDistance()->distance().get(), controller()->device().functions()->maneuverDistance()->hasBarGraph().get(), controller()->device().functions()->maneuverDistance()->barGraph().get(), controller()->device().functions()->maneuverDistance()->longDistance().get());
        CGNavDevManeuverDistance distance;
        distance.m_hasBarGraph = controller()->device().functions()->maneuverDistance()->hasBarGraph().get();
        distance.m_barGraph = controller()->device().functions()->maneuverDistance()->barGraph().get();
        distance.m_isValid = 1;
        distance.m_distance = controller()->device().functions()->maneuverDistance()->longDistance().get() * 10;
        controller()->setRG_DistanceToNextManeuver(distance);
        return;
    }
    if (m_isGuidanceActive == 1 && message.functionId() == 0xdf4) {
        CHBTrace trace(&traceTopicRGGuidanceInfo);
        if (state() != STATE_STOPPING_ROUTE && state() != STATE_STOPPING_GUIDANCE) {
            if (trace.isEnabled(64))
                trace.debug(s_receivedRITripDestinationInfo, controller()->device().functions()->tripDestination()->id().get(), controller()->device().functions()->tripDestination()->flags().get(), controller()->device().functions()->tripDestination()->softId().get(), controller()->device().functions()->tripDestination()->softFlags().get());
            unsigned flags = controller()->device().functions()->tripDestination()->flags().get();
            int destinationId = controller()->device().functions()->tripDestination()->id().get();
            if (m_destinationId != destinationId) {
                if (trace.isEnabled(64))
                    trace.debug(s_destinationIDChangedTo, destinationId);
                m_destinationId = destinationId;
                m_isDestinationReached = 0;
                if (destinationId == 0) {
                    if (trace.isEnabled(64))
                        trace.debug(s_routeGuidanceFinished);
                    onRouteGuidanceStopped();
                    setGuidanceState(GUIDANCE_STOPPED);
                    setState(STATE_GUIDANCE_STOPPED);
                }
            }
            int isReached = (flags >> 2) & 1;
            if (isReached && !m_isDestinationReached) {
                if (trace.isEnabled(64))
                    trace.debug(s_destinationWithIdReached, destinationId);
                m_isDestinationReached = 1;
            }
            return;
        }
    }
    if (m_isGuidanceActive == 1 && message.functionId() == 0x27b) {
        CHBTrace trace(&traceTopicRGGuidanceInfo);
        if (trace.isEnabled(64))
            trace.debug(s_receivedRGCurrentPositionInfo, controller()->device().functions()->currentStreet()->text().get().c_str());
        controller()->setRG_CurrentStreet(controller()->device().functions()->currentStreet()->text().get());
        return;
    }
    if (m_isGuidanceActive == 1 && message.functionId() == 0x27c) {
        CHBTrace trace(&traceTopicRGGuidanceInfo);
        if (trace.isEnabled(64))
            trace.debug(s_receivedRGTurnToInfo, controller()->device().functions()->turnToStreet()->text().get().c_str());
        controller()->setRG_TurnToStreet(controller()->device().functions()->turnToStreet()->text().get());
        return;
    }
    if (m_isGuidanceActive == 1 && message.functionId() == 0x47d) {
        CHBTrace trace(&traceTopicRGGuidanceInfo);
        if (trace.isEnabled(64))
            trace.debug(s_receivedRGNextTurnToInfo, controller()->device().functions()->nextTurnToStreet()->text().get().c_str());
        return;
    }
    if (m_isGuidanceActive == 1 && message.functionId() == 0x47f) {
        CHBTrace trace(&traceTopicRGGuidanceInfo);
        if (trace.isEnabled(64))
            trace.debug(s_receivedRGNextManeuverDescriptor);
        unsigned char direction;
        unsigned char angle;
        CNavManeuverElements elements(16);
        controller()->device().requests().nextManeuver(direction, angle, elements);
        CGManeuverDescriptor maneuver(direction, angle);
        navManeuver(elements, maneuver);
        controller()->setRG_NextManeuverDescriptor(maneuver);
        return;
    }
    if (m_isGuidanceActive == 1 && message.functionId() == 0xd7e) {
        CHBTrace trace(&traceTopicRGGuidanceInfo);
        if (trace.isEnabled(64))
            trace.debug(s_receivedRGNextManeuverDescriptorEx);
        unsigned char direction;
        unsigned char angle;
        CNavManeuverElements elements(16);
        controller()->device().requests().nextManeuverEx(direction, angle, elements);
        CGManeuverDescriptor maneuver(direction, angle);
        navManeuver(elements, maneuver);
        controller()->setRG_NextManeuverDescriptorEx(maneuver);
        return;
    }
    if (m_isGuidanceActive == 1 && message.functionId() == 0xf7e) {
        CHBTrace trace(&traceTopicRGGuidanceInfo);
        CHBMemoryStream maneuvers = controller()->device().functions()->maneuverList()->announcement().get();
        if (trace.isEnabled(64))
            trace.debug(s_receivedRGManeuverDescriptionListSize, maneuvers.length());
        controller()->setRG_ManeuverDescriptionList(maneuvers);
        return;
    }
    if (m_isGuidanceActive == 1 && message.functionId() == 0xe7e) {
        CHBTrace trace(&traceTopicRGGuidanceInfo);
        if (trace.isEnabled(64))
            trace.debug(s_receivedRGNextManeuverDescriptorKombiDisplay);
        CHBMemoryStream icon(controller()->device().functions()->maneuverIcon()->icon().get());
        controller()->setRG_NextManeuverIcon(icon);
        return;
    }
    if (m_isGuidanceActive == 1 && message.functionId() == 0xf7f) {
        CHBTrace trace(&traceTopicRGGuidanceInfo);
        if (trace.isEnabled(64))
            trace.debug(s_receivedRGEstimatedTravelTimeOfNextAnnouncement);
        CGNavDevDistanceInformation information(controller()->device().functions()->announcementTime()->maneuverTime().get(), controller()->device().functions()->announcementTime()->announcementTime().get(), controller()->device().functions()->announcementTime()->distance().get(), controller()->device().functions()->announcementTime()->unit().get());
        controller()->setRG_DistanceInformation(CGNavDevDistanceInformation(information));
        return;
    }
    if (m_isGuidanceActive == 1 && message.functionId() == 0xf67) {
        CHBTrace trace(&traceTopicRGGuidanceInfo);
        m_distance = controller()->device().functions()->destinationDistance()->distance().get();
        int time = controller()->device().functions()->destinationDistance()->time().get();
        m_time = time / 60000;
        if (time < 0)
            time = 0;
        m_direction = controller()->device().functions()->destinationDistance()->direction().get();
        int airDistance = controller()->device().functions()->destinationDistance()->airDistance().get();
        if (trace.isEnabled(64))
            trace.debug(s_receivedDTIDistanceTimeToNextDestinationEx, m_distance, airDistance, m_time, time, m_direction);
        controller()->setRG_DistanceToNextDestination(m_distance);
        controller()->setRG_AirDistanceToNextDestination(airDistance);
        controller()->setRG_TimeToNextDestination(m_time);
        controller()->setRG_TimeToNextDestinationEx(time);
        controller()->setRG_DirectionToNextDestination(m_direction);
        return;
    }
    if (m_isGuidanceActive == 1 && message.functionId() == 0xfb2) {
        CHBTrace trace(&traceTopicRGGuidanceInfo);
        unsigned char descriptionId;
        unsigned char maneuverId;
        CGNavDevLaneInfos infos;
        controller()->device().guidance().laneDescription(descriptionId, maneuverId, infos);
        if (trace.isEnabled(64))
            trace.debug(s_receivedLRLaneDescription, descriptionId, maneuverId);
        if (infos.m_lanes.count() != 0) {
            for (int i = 0; i < infos.m_lanes.count(); i++) {
                CHBString text;
                const CGNavDevLaneInfo &lane = infos.m_lanes.at(i);
                unsigned flags = infos.m_lanes.at(i).m_flags;
                text.format(s_laneMElementTypeMAttributeMSegments, i, lane.m_type, flags);
                for (int j = 0; j < infos.m_lanes.at(i).m_directions.count(); j++) {
                    CHBString segment;
                    if (j == 0)
                        segment.format(s_firstSegment, infos.m_lanes.at(i).m_directions.at(0));
                    else
                        segment.format(s_nextSegment, infos.m_lanes.at(i).m_directions.at(j));
                    text.append(segment);
                }
                if (trace.isEnabled(64))
                    trace.debug(s_format, text.c_str());
            }
        } else {
            if (trace.isEnabled(64))
                trace.debug(s_laneDescriptionIsEmpty);
        }
        updateLanes(infos);
        return;
    }
    if (message.functionId() == 0x275 && state() == STATE_STOPPING_GUIDANCE) {
        CHBTrace trace(&traceNavigationTopicRG);
        if (trace.isEnabled(64))
            trace.debug(s_receivedRGStopGuidance);
        onRouteGuidanceStopped();
        setGuidanceState(GUIDANCE_STOPPED);
        setState(STATE_GUIDANCE_STOPPED);
        return;
    }
    if (message.functionId() == 0x466) {
        CHBTrace trace(&traceNavigationTopicRG);
        if (m_isBlocked == 1) {
            if (trace.isEnabled(64))
                trace.debug(s_receivedRPDeviationCalculate);
            m_isBlocked = 0;
            controller()->responseRG_BlockRouteAccepted(1);
        } else {
            trace.warning(s_warnUndemandedRPDeviationCalculate);
        }
        return;
    }
    if (m_isGuidanceActive == 1 && message.functionId() == 0xf64) {
        CHBTrace trace(&traceNavigationTopicRG);
        unsigned short handle = controller()->device().functions()->unfulfilledOptions()->routeHandle().get();
        unsigned short options = controller()->device().functions()->unfulfilledOptions()->options().get();
        if (trace.isEnabled(64))
            trace.debug(s_receivedRouteUnfulfilledRouteOptions, handle, options);
        if (m_activeRouteHandle == handle)
            controller()->setRG_UnfulfilledRouteOptions(CNavRouteOption((short)options));
        else
            trace.warning(s_warnIgnoreRouteUnfulfilledRouteOptions, m_activeRouteHandle, handle);
        return;
    }
    if (message.functionId() == 0x264) {
        CHBTrace trace(&traceNavigationTopicRG);
        if (trace.isEnabled(64))
            trace.debug(s_receivingRouteRouteSummary);
        int count = controller()->device().functions()->routeSummary()->count();
        int isValid = controller()->device().functions()->routeSummary()->isValid(0);
        unsigned short status = controller()->device().functions()->routeSummary()->status(0);
        int hasSummary = isValid == 1 && count != 0;
        if (hasSummary) {
            m_isBlockActive = (status & 0x400) > 0;
            controller()->setRG_BlockActive(m_isBlockActive);
        }
        if (trace.isEnabled(64))
            trace.debug(s_routeRouteSummarySizeValidStatusDetour, count, isValid, status, m_isBlockActive);
        return;
    }
    if (m_isGuidanceActive == 1 && message.functionId() == 0xf8b) {
        CHBTrace trace(&traceNavigationTopicRG);
        if (trace.isEnabled(64))
            trace.debug(s_receivingRGSignPostDescription);
        unsigned short messageId = 0;
        CNavSignposts signposts(16);
        controller()->device().guidance().signpost(messageId, signposts);
        CGNavDevSignpost signpost;
        signpost = navSignpost(signpost, signposts);
        signpost.m_messageId = messageId;
        if (trace.isEnabled(64))
            trace.debug(s_receivedRGSignPostDescription, signpost.toString().c_str());
        controller()->setRG_SignpostDescription(signpost);
        return;
    }
    if (m_isGuidanceActive == 1 && message.functionId() == 0xf8d) {
        CHBTrace trace(&traceNavigationTopicRG);
        if (trace.isEnabled(64))
            trace.debug(s_receivingRGRerouteInformation);
        CHBString text;
        text = controller()->device().functions()->rerouteInformation()->text().get();
        if (trace.isEnabled(64))
            trace.debug(s_receivedRGRerouteInformation, text.c_str());
        CGNavDevRerouteInformation information(text);
        controller()->setRG_RerouteInformation(information);
        return;
    }
    if (message.functionId() == 0xfb9) {
        CHBTrace trace(&traceNavigationTopicRG);
        CGNavDevTextList paths;
        controller()->device().requests().deletedTours(paths);
        if (trace.isEnabled(64))
            trace.debug(s_receivedMessageForGDTDeletePaths);
        for (int i = 0; i < paths.count(); i++) {
            if (trace.isEnabled(64))
                trace.debug(s_path, i, paths.at(i).c_str());
        }
        controller()->responseGDT_DeleteResult(0, paths);
        return;
    }
    if (message.functionId() == 0xfba) {
        CHBTrace trace(&traceNavigationTopicRG);
        CGSegmentId source;
        CGNavDevSegmentId segmentId;
        controller()->device().requests().changedTour(source);
        navDevSegmentId(segmentId, source);
        if (trace.isEnabled(64))
            trace.debug(s_receivedMessageForGDTVisibilitySegId, segmentId.toString().c_str());
        controller()->responseGDT_VisibilityResult(0, segmentId);
        return;
    }
    if (message.functionId() == 0xfb8) {
        CHBTrace trace(&traceNavigationTopicRG);
        CGNavDevImportTours *tours = controller()->device().functions()->importTours();
        CHBString path(tours->path().get());
        int routeHandle = tours->routeHandle().get();
        if (trace.isEnabled(64))
            trace.debug(s_receivedMessageForGDTImportRhPath, routeHandle, path.c_str());
        controller()->responseGDT_ImportResult(0, routeHandle, path);
        return;
    }
    CHBTrace trace(&traceNavigationTopicRG);
    trace.warning(s_eventNotProcessedWithFuncIDCurrentState, mostFunctionName(message.functionId()), message.functionId(), stateText().c_str());
}
