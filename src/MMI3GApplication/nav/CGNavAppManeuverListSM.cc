/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CNavIntersectionC1Ev=0x0833b408 _ZN16CNavIntersectionD1Ev=0x0833b30c _ZN17CNavIntersectionsC1Ev=0x080fe408 _ZN17CNavIntersectionsD1Ev=0x080fe54c _ZN20CGNavAppStateMachineC2EP12CGNavAppImpl=0x08150b8c _ZN20CGNavAppStateMachineD2Ev=0x08150ba4 _ZN22CSGNavAppEventListenerC2Ev=0x08108aec _ZN22CSGNavAppEventListenerD2Ev=0x08108b10 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZdlPv=0x0807e414 _ZN22CGNavAppManeuverListSMD1Ev=0x08dac5a8 _ZN22CGNavAppManeuverListSMD0Ev=0x08dac4c4 _ZTV22CGNavAppManeuverListSM=0x0984e5b4 _ZN22CGNavAppManeuverListSMC1EP12CGNavAppImplRK9CHBStringiiiiiii=0x08dac740 _ZN22CGNavAppManeuverListSMD2Ev=0x08dac674 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavAppManeuverListSM.h"
#include "CSGNavEvents.h"

extern const CHBTraceInfo traceInfo __asm__("d_09d0f994");
extern const char notifyText[] __asm__("s_0984e60c");
extern const char disabledFormat[] __asm__("s_0984e614");
extern const char denotifyText[] __asm__("s_0984e670");
extern const char requestListFormat[] __asm__("s_0984e67c");
extern const char pendingFormat[] __asm__("s_0984e698");
extern const char requestFormat[] __asm__("s_0984e6d8");
extern const char processRouteFormat[] __asm__("s_0984e6f4");
extern const char unchangedText[] __asm__("s_0984e714");
extern const char completeFormat[] __asm__("s_0984e744");
extern const char preliminaryFormat[] __asm__("s_0984e774");
extern const char notExpandableFormat[] __asm__("s_0984e7a0");
extern const char noRouteFormat[] __asm__("s_0984e7d4");
extern const char createdFormat[] __asm__("s_0984e8ec");
extern const char updateFormat[] __asm__("s_0984e984");
extern const char nextDistanceFormat[] __asm__("s_0984e9e4");
extern const char remainingFormat[] __asm__("s_0984ea04");
extern const char waitingFormat[] __asm__("s_0984ea34");
extern const char behindEndFormat[] __asm__("s_0984ea74");
extern const char reinitFormat[] __asm__("s_0984ea9c");
extern const char nop_RT2_GetSegmentationResult[] __asm__("s_0984eafc");
extern const char invalid_RT2_GetSegmentationResult[] __asm__("s_0984eb44");
extern const char dataInvalid_RT2_GetSegmentationResult[] __asm__("s_0984eb90");
extern const char requestError_RT2_GetSegmentationResult[] __asm__("s_0984ebe4");
extern const char requestBusy_RT2_GetSegmentationResult[] __asm__("s_0984ec38");
extern const char nop_RT2_Route[] __asm__("s_0984ee04");
extern const char invalid_RT2_Route[] __asm__("s_0984ee3c");
extern const char dataInvalid_RT2_Route[] __asm__("s_0984ee78");
extern const char requestError_RT2_Route[] __asm__("s_0984eebc");
extern const char requestBusy_RT2_Route[] __asm__("s_0984ef00");
extern const char nop_RG_RouteGuidanceState[] __asm__("s_0984ef70");
extern const char invalid_RG_RouteGuidanceState[] __asm__("s_0984efb4");
extern const char dataInvalid_RG_RouteGuidanceState[] __asm__("s_0984effc");
extern const char requestError_RG_RouteGuidanceState[] __asm__("s_0984f04c");
extern const char requestBusy_RG_RouteGuidanceState[] __asm__("s_0984f09c");
extern const char stopGuidanceFormat[] __asm__("s_0984e800");
extern const char setOptionsFormat[] __asm__("s_0984e838");
extern const char parametersFormat[] __asm__("s_0984e85c");
extern const char noChangeText[] __asm__("s_0984e8d0");
extern const char triggerPointFormat[] __asm__("s_0984eab0");
extern const char receivedResultFormat[] __asm__("s_0984ec8c");
extern const char noResultCodeText[] __asm__("s_0984ecb4");
extern const char noSegmentListText[] __asm__("s_0984ece0");
extern const char noMoreElementsText[] __asm__("s_0984ed0c");
extern const char unexpectedResultFormat[] __asm__("s_0984ed40");
extern const char resultErrorFormat[] __asm__("s_0984ed6c");
extern const char wrongSessionFormat[] __asm__("s_0984edac");
extern const char noRouteText[] __asm__("s_0984ef44");
extern const char noGuidanceStateText[] __asm__("s_0984f0ec");
extern const char guidanceStateFormat[] __asm__("s_0984f124");
extern const char unprocessedFormat[] __asm__("s_0984f154");

const SGNavAppListOptions &getListOptions(CGNavAppImpl *ctrl) __asm__("FUN_08dabe5c");
int requestSegmentInfo(CSGNavAppProxy *proxy, CSGNavAppEventListener *listener, const CNavIntersection &segment, const int &level, int count, int distance, int isLast) __asm__("FUN_08106990");
int routeState(const CNavIntersection &intersection) __asm__("FUN_0833ac5c");

struct CNavSessionEvent : public CNavCtrlEvent {
    int m_sessionId;
};

enum { ROUTE_PRELIMINARY = 1, ROUTE_COMPLETE };
enum { EVENT_STOP_GUIDANCE = 2, EVENT_SET_LIST_OPTIONS = 4 };

CGNavAppManeuverListSM::CGNavAppManeuverListSM(CGNavAppImpl *ctrl, const CHBString &name, int level,
    int minSegments, int maxSegments, int minDistance, int maxDistance, int isListShrunk, int isEnabled)
    : CGNavAppStateMachine(ctrl), m_name(name), m_level(level), m_minSegments(minSegments), m_maxSegments(maxSegments),
      m_minDistance(minDistance), m_maxDistance(maxDistance), m_distanceOfNextSegment(0), m_isFrozen(0), m_guidanceState(0),
      m_distanceToDestination(0), m_hasMore(0), m_isListShrunk(isListShrunk), m_isEnabled(isEnabled), m_state(STATE_IDLE), m_request(0)
{
    CHBTrace trace(&traceInfo);
    if (m_minSegments && m_maxSegments <= m_minSegments)
        m_maxSegments = m_minSegments + 1;
    if (m_maxDistance < m_minDistance)
        m_maxDistance = m_minDistance;
    if (trace.isEnabled(64))
        trace.debug(createdFormat, m_name.c_str(), m_isEnabled, m_minSegments, m_maxSegments, m_minDistance, m_maxDistance, m_isListShrunk);
    if (m_isEnabled)
        notify();
}

CGNavAppManeuverListSM::~CGNavAppManeuverListSM()
{
    CHBTrace trace(&traceInfo);
    m_ctrl->getNav()->cancelNotification(0xc0000034, this);
    m_ctrl->getNav()->cancelNotification(0xc0000005, this);
    m_ctrl->getNav()->cancelNotification(0xc0000000, this);
}

void CGNavAppManeuverListSM::notify()
{
    CHBTrace trace(&traceInfo);
    trace.info(notifyText);
    if (m_ctrl->isRouteCalculationAvailable()) {
        if (m_isEnabled) {
            m_ctrl->getNav()->requestNotification(0xc0000034, this);
            if (m_isListShrunk) {
                m_ctrl->getNav()->requestNotification(0xc0000005, this);
                m_distanceToDestination = 0xfffffff;
            }
            m_ctrl->getNav()->requestNotification(0xc0000000, this);
        }
    } else {
        trace.warning(disabledFormat, m_name.c_str());
    }
}

void CGNavAppManeuverListSM::denotify()
{
    CHBTrace trace(&traceInfo);
    trace.info(denotifyText);
    if (m_ctrl->isRouteCalculationAvailable()) {
        m_ctrl->getNav()->cancelNotification(0xc0000034, this);
        m_ctrl->getNav()->cancelNotification(0xc0000005, this);
        m_ctrl->getNav()->cancelNotification(0xc0000000, this);
    }
}

void CGNavAppManeuverListSM::requestList(const CNavIntersection &start)
{
    CHBTrace trace(&traceInfo);
    if (trace.isEnabled(64))
        trace.debug(requestListFormat, m_name.c_str());
    if (m_state == STATE_WAITING_ON_SEGMENTATION) {
        if (trace.isEnabled(64))
            trace.debug(pendingFormat, m_name.c_str());
        m_state = STATE_REQUEST_SEGMENTATION;
    } else {
        if (trace.isEnabled(64))
            trace.debug(requestFormat, m_name.c_str());
        m_state = STATE_WAITING_ON_SEGMENTATION;
        m_start = start;
        m_request = requestSegmentInfo(m_ctrl->getNav(), this, m_start, m_level, m_maxSegments, m_maxDistance, 1);
    }
}

void CGNavAppManeuverListSM::processRoute(const CNavIntersections &route)
{
    CHBTrace trace(&traceInfo);
    if (trace.isEnabled(64))
        trace.debug(processRouteFormat, m_name.c_str());
    CNavIntersection start;
    if (findStart(route, start)) {
        if (start.m_time == m_start.m_time) {
            trace.warning(unchangedText);
        } else {
            int state = routeState(start);
            switch (state) {
            case ROUTE_COMPLETE:
                if (trace.isEnabled(64))
                    trace.debug(completeFormat, m_name.c_str());
                requestList(start);
                break;
            case ROUTE_PRELIMINARY:
                if (trace.isEnabled(64))
                    trace.debug(preliminaryFormat, m_name.c_str());
                m_isFrozen = state;
                break;
            default:
                if (!start.m_8) {
                    if (trace.isEnabled(64))
                        trace.debug(notExpandableFormat, m_name.c_str());
                    updateList(CNavIntersections(), 0, 0);
                }
                break;
            }
        }
    } else {
        if (trace.isEnabled(64))
            trace.debug(noRouteFormat, m_name.c_str());
        reinit();
    }
}

inline void CGNavAppManeuverListSM::requestSegmentation(CHBTrace &trace)
{
    if (m_state != STATE_WAITING_ON_SEGMENTATION) {
        m_request = requestSegmentInfo(m_ctrl->getNav(), this, m_start, m_level, m_maxSegments, m_maxDistance, 1);
        m_state = STATE_WAITING_ON_SEGMENTATION;
    } else {
        trace.warning(waitingFormat, m_name.c_str());
    }
}

void CGNavAppManeuverListSM::updateList(const CNavIntersections &list, int distanceToDestination, int hasMore)
{
    CHBTrace trace(&traceInfo);
    if (trace.isEnabled(64))
        trace.debug(updateFormat, m_name.c_str(), list.count(), distanceToDestination, hasMore);
    int index = 0;
    if (m_ctrl->m_stub.m_rgIsActive.get() && distanceToDestination > 0) {
        int i;
        for (i = 0; i < list.count(); i++) {
            if (list.at(i).distance() <= distanceToDestination)
                break;
        }
        index = i;
    }
    if (index >= 0 && index < list.count())
        m_distanceOfNextSegment = list.at(index).distance();
    else
        m_distanceOfNextSegment = 0;
    trace.info(nextDistanceFormat, m_name.c_str(), m_distanceOfNextSegment);
    populateList(list, index);
    if (hasMore) {
        if (index >= 0 && index < list.count()) {
            int remainingSegments = list.count() - index;
            const CNavIntersection &next = list.at(index);
            const CNavIntersection &last = list.at(list.count() - 1);
            int remainingDistance = next.distance() - last.distance();
            if (trace.isEnabled(64))
                trace.debug(remainingFormat, m_name.c_str(), remainingSegments, remainingDistance);
            if ((m_minSegments > 0 && m_minSegments + 1 > remainingSegments) || (m_maxDistance > 0 && remainingDistance < m_maxDistance))
                requestSegmentation(trace);
            return;
        }
        if (index == list.count() && index) {
            if (trace.isEnabled(64))
                trace.debug(behindEndFormat, m_name.c_str());
            requestSegmentation(trace);
            return;
        }
    }
}

int CGNavAppManeuverListSM::findStart(const CNavIntersections &route, CNavIntersection &start)
{
    CHBTrace trace(&traceInfo);
    if (m_ctrl->m_stub.m_rgIsActive.get()) {
        for (int i = 0; i < route.count(); i++) {
            if (route.at(i).m_isUnnamed == 1) {
                start = route.at(i);
                return 1;
            }
        }
    } else {
        for (int i = 0; i < route.count(); i++) {
            if (route.at(i).m_isUnnamed == 3 || route.at(i).m_isUnnamed == 4) {
                start = route.at(i);
                return 1;
            }
        }
    }
    return 0;
}

void CGNavAppManeuverListSM::reinit()
{
    CHBTrace trace(&traceInfo);
    if (trace.isEnabled(64))
        trace.debug(reinitFormat, m_name.c_str());
    m_distanceOfNextSegment = 0;
    m_isFrozen = 0;
    m_guidanceState = 0;
    m_hasMore = 0;
    m_state = STATE_IDLE;
    m_list = CNavIntersections();
    m_start = CNavIntersection();
    m_request = 0;
}

void CGNavAppManeuverListSM::processCtrlEvent(int event)
{
    if (event == EVENT_STOP_GUIDANCE) {
        if (m_isEnabled) {
            CHBTrace trace(&traceInfo);
            if (trace.isEnabled(64))
                trace.debug(stopGuidanceFormat, m_name.c_str());
            m_isFrozen = 1;
        }
    } else if (event == EVENT_SET_LIST_OPTIONS) {
        if ((getListOptions(m_ctrl).m_list == 0 && m_level == 66) || (getListOptions(m_ctrl).m_list == 1 && m_level == 64)
            || (getListOptions(m_ctrl).m_list == 2 && m_level == 67) || (getListOptions(m_ctrl).m_list == 3 && m_level == 70)
            || (getListOptions(m_ctrl).m_list == 4 && m_level == 69)) {
            CHBTrace trace(&traceInfo);
            if (trace.isEnabled(64))
                trace.debug(setOptionsFormat, m_name.c_str());
            if (trace.isEnabled(64))
                trace.debug(parametersFormat, m_name.c_str(), m_isEnabled, m_minSegments, m_maxSegments, m_minDistance, m_maxDistance, m_isListShrunk);
            int isEnabled = getListOptions(m_ctrl).m_isEnabled;
            int minSegments = getListOptions(m_ctrl).m_minSegments;
            int maxSegments = getListOptions(m_ctrl).m_maxSegments;
            int minDistance = getListOptions(m_ctrl).m_minDistance;
            int maxDistance = getListOptions(m_ctrl).m_maxDistance;
            int isListShrunk = getListOptions(m_ctrl).m_isListShrunk;
            int hasMinimum = minSegments != 0;
            int isBelowMinimum = maxSegments <= minSegments;
            if (hasMinimum & isBelowMinimum)
                maxSegments = minSegments + 1;

            if (maxDistance < minDistance)
                maxDistance = minDistance;
            if (m_isEnabled != isEnabled || m_minSegments != minSegments || m_maxSegments != maxSegments
                || m_minDistance != minDistance || m_maxDistance != maxDistance || m_isListShrunk != isListShrunk) {
                m_isEnabled = isEnabled;
                m_minSegments = minSegments;
                m_maxSegments = maxSegments;
                m_minDistance = minDistance;
                m_maxDistance = maxDistance;
                m_isListShrunk = isListShrunk;
                updateList(CNavIntersections(), 0, 0);
                reinit();
                denotify();
                if (m_isEnabled)
                    notify();
            } else if (trace.isEnabled(64)) {
                trace.debug(noChangeText);
            }
        }
    }
}

void CGNavAppManeuverListSM::processEvent(const CNavCtrlEvent &event)
{
    if (event.m_id == 0xc0000005) {
        int state;
        m_distanceToDestination = m_ctrl->getNav()->getRG_DistanceToNextDestination(state);
        if (state == 2) {
            if (!m_isFrozen && m_distanceToDestination >= 0) {
                if (m_distanceToDestination == 0) {
                    updateList(CNavIntersections(), 0, 0);
                } else if (m_distanceToDestination <= m_distanceOfNextSegment) {
                    CHBTrace trace(&traceInfo);
                    if (trace.isEnabled(64))
                        trace.debug(triggerPointFormat, m_name.c_str(), m_distanceToDestination, m_distanceOfNextSegment);
                    updateList(m_list, m_distanceToDestination, m_hasMore);
                }
            }
        }
        return;
    }
    CHBTrace trace(&traceInfo);
    if (event.m_id == 0x80000019) {
        WARN_FAILED_NAV_RESULT(event, trace, nop_RT2_GetSegmentationResult, invalid_RT2_GetSegmentationResult, dataInvalid_RT2_GetSegmentationResult, requestError_RT2_GetSegmentationResult, requestBusy_RT2_GetSegmentationResult)
    }
    if (event.m_id == 0x80000019) {
        if (trace.isEnabled(64))
            trace.debug(receivedResultFormat, m_name.c_str());
        const int & sessionId = static_cast<const CNavSessionEvent &>(event).m_sessionId;
        if (sessionId == m_request) {
            int resultState;
            const int &resultCode = m_ctrl->getNav()->getResultCode(resultState);
            if (resultState != 2)
                trace.warning(noResultCodeText);
            if (resultState == 2) {
                if (resultCode == 0) {
                    switch (m_state) {
                    case STATE_WAITING_ON_SEGMENTATION: {
                        m_state = STATE_IDLE;
                        int listState;
                        m_list = m_ctrl->getNav()->getRT2_SegmentList(listState);
                        if (listState != 2)
                            trace.warning(noSegmentListText);
                        if (listState == 2) {
                            int moreState;
                            m_hasMore = m_ctrl->getNav()->getRT2_MoreElementsAvailable(moreState);
                            if (moreState != 2)
                                trace.warning(noMoreElementsText);
                            if (moreState == 2) {
                                m_isFrozen = 0;
                                updateList(m_list, m_distanceToDestination, m_hasMore);
                            }
                        }
                        break;
                    }
                    case STATE_REQUEST_SEGMENTATION:
                        m_state = STATE_IDLE;
                        requestList(m_start);
                        break;
                    default:
                        trace.warning(unexpectedResultFormat, m_name.c_str());
                        break;
                    }
                } else {
                    trace.warning(resultErrorFormat, m_name.c_str());
                    reinit();
                }
            }
        } else {
            trace.info(wrongSessionFormat, m_name.c_str(), m_request, sessionId);
        }
        return;
    }
    if (event.m_id == 0xc0000034) {
        WARN_FAILED_NAV_RESULT(event, trace, nop_RT2_Route, invalid_RT2_Route, dataInvalid_RT2_Route, requestError_RT2_Route, requestBusy_RT2_Route)
        int state;
        const CNavIntersections &route = reinterpret_cast<const CNavIntersections &>(m_ctrl->getNav()->getRT2_Route(state));
        if (state != 2)
            trace.warning(noRouteText);
        if (state == 2) {
            processRoute(route);
            return;
        }
    }
    if (event.m_id == 0xc0000000) {
        WARN_FAILED_NAV_RESULT(event, trace, nop_RG_RouteGuidanceState, invalid_RG_RouteGuidanceState, dataInvalid_RG_RouteGuidanceState, requestError_RG_RouteGuidanceState, requestBusy_RG_RouteGuidanceState)
        int state;
        const int &guidanceState = m_ctrl->getNav()->getRG_RouteGuidanceState(state);
        if (state != 2)
            trace.warning(noGuidanceStateText);
        if (state == 2) {
            if (trace.isEnabled(64))
                trace.debug(guidanceStateFormat, m_name.c_str(), m_guidanceState, guidanceState);
            if (m_guidanceState == 3 && (guidanceState == 1 || guidanceState == 2))
                m_isFrozen = 0;
            else if (guidanceState == 3)
                m_isFrozen = 1;
            m_guidanceState = guidanceState;
            return;
        }
    }
    trace.warning(unprocessedFormat, m_name.c_str());
}
