/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CNavPositionC1Ev=0x08340410 _ZN12CNavPositionD1Ev=0x0834043a _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CLocationC1Ev=0x08343ed8 _ZN9CLocationD1Ev=0x080ff20c _ZN6CRouteC1Ev=0x0833eed4 _ZN6CRouteD1Ev=0x0833edd4 _ZN9CTurnListC1Ev=0x08574124 _ZN9CTurnListD1Ev=0x08574144 _ZN17CRouteDescriptionC1ERKS_=0x08577e08 _ZN17CRouteDescriptionD1Ev=0x08569dd8 */
#include "CSPHNavAudiNG3Impl.h"

int convertCoordinates(int format, int longitude, int latitude, int targetFormat, long *x, long *y)
    __asm__("FUN_08e81000");
void reportDestination(int a, int b, int latitude, int longitude, char guidanceMode,
                       const CHBString &routeOptions, int g, int h) __asm__("FUN_09028c98");

extern const CHBTraceInfo traceAcline __asm__("d_09ce0a5c");
extern const CHBTraceInfo traceGuidance __asm__("d_09ce099c");
extern const CHBTraceInfo traceState __asm__("d_09ce09a8");
extern const CHBTraceInfo traceRouteCalculation __asm__("d_09ce0930");
extern const char sS[] __asm__("d_09565410");
extern const char sCSPHNavAudiNG3ImplSendCurrentRouteMNavAppCtrlGetRGCurrentRouteIsInvalid[] __asm__("s_09565d8c");
extern const char sCSPHNavAudiNG3ImplSendCurrentRouteErrMIndexOfStartedDestinationSetTo0[] __asm__("s_09565de0");
extern const char sCSPHNavAudiNG3ImplSendCurrentRouteSizeOfRouteFromNavAppDNumberOfReachedDestinations[] __asm__("s_09565e30");
extern const char sCSPHNavAudiNG3ImplSendCurrentRouteSizeOfStoredRouteDIndexOfCurrentDestD[] __asm__("s_09565e94");
extern const char sCSPHNavAudiNG3ImplSendCurrentRouteRouteInTheNextLines[] __asm__("s_09565ee8");
extern const char sCSPHNavAudiNG3ImplProcessEventAclineTimerExpiredRepeatD[] __asm__("s_09565f28");
extern const char sCSPHNavAudiNG3ImplRequestRgSetPositionNoGeoPosInMLocationAvailable[] __asm__("s_09566320");
extern const char sCSPHNavAudiNG3ImplRequestRgSetPositionNoGeoPosInMGuidableAvailable[] __asm__("s_09566370");
extern const char sCSPHNavAudiNG3ImplRequestRgSetPositionMOSTDDXACLdLd[] __asm__("s_095663c0");
extern const char sPsdrLdLd0[] __asm__("s_09566404");
extern const char sCSPHNavAudiNG3ImplRequestRgSetPositionPositionInTheNextLine[] __asm__("s_09566414");
extern const char sCSPHNavAudiNG3ImplRequestRgCalculateRouteDRouteInTheNextLines[] __asm__("s_09566620");
extern const char sCSPHNavAudiNG3ImplRequestRgCalculateRouteCallMNavAppCtrlRequestAFATriggerVoiceOutputRg2[] __asm__("s_09566668");
extern const char sRg2[] __asm__("s_095666cc");
extern const char sCSPHNavAudiNG3ImplRequestRgStartGuidanceRouteRouteInTheNextLines[] __asm__("s_095666d4");

void CSPHNavAudiNG3Impl::sendCurrentRoute(int reachedDestinations)
{
    CHBTrace trace(&traceGuidance);
    CRoute route;
    if (m_device->getCurrentRoute(route) != 2) {
        if (trace.isEnabled(2))
            trace.critical(sCSPHNavAudiNG3ImplSendCurrentRouteMNavAppCtrlGetRGCurrentRouteIsInvalid);
        return;
    }
    if (route.count() <= m_route.size()) {
        m_indexOfStartedDestination = m_route.size() - route.count();
    } else {
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavAudiNG3ImplSendCurrentRouteErrMIndexOfStartedDestinationSetTo0);
        m_indexOfStartedDestination = 0;
    }
    m_route.m_current = m_indexOfStartedDestination + reachedDestinations;
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavAudiNG3ImplSendCurrentRouteSizeOfRouteFromNavAppDNumberOfReachedDestinations,
                    route.count(), reachedDestinations);
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavAudiNG3ImplSendCurrentRouteSizeOfStoredRouteDIndexOfCurrentDestD,
                    m_route.count(), m_route.m_current);
    updateCurrentRoute(m_route);
    if (trace.isEnabled(8)) {
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavAudiNG3ImplSendCurrentRouteRouteInTheNextLines);
        for (int i = 0; i < m_route.count(); i++) {
            if (trace.isEnabled(64))
                trace.debug(sS, m_route.at(i).toString().c_str());
        }
    }
    updateDestination(m_route);
    if (m_routeOptionsState & 1) {
        reportDestination(0, 0, m_latitude, m_longitude, m_guidanceMode, m_routeOptions, 0, 0);
        m_routeOptionsState &= ~1;
    }
}

void CSPHNavAudiNG3Impl::processEvent(const CNavTimerEvent &event)
{
    if (*event.m_timer == m_distanceTimer) {
        if (m_isDistanceSent == 2)
            sendDistToNextDestination();
        else
            m_isDistanceSent = 0;
        if (m_isTimeSent == 2)
            sendTimeToNextDestination();
        else
            m_isTimeSent = 0;
    } else if (*event.m_timer == m_airDistanceTimer) {
        if (m_isAirDistanceSent == 2)
            sendAirDistanceToNextDestination();
        else
            m_isAirDistanceSent = 0;
    } else if (*event.m_timer == m_aclineTimer) {
        CHBTrace trace(&traceAcline);
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavAudiNG3ImplProcessEventAclineTimerExpiredRepeatD, m_isAclineBusy);
        if (m_aclineQueue.count()) {
            if (!m_isAclineBusy)
                m_aclineQueue.remove(0, 0);
            sendAclineFromQueue();
        }
        m_isAclineBusy = 0;
    }
}

void CSPHNavAudiNG3Impl::requestRgSetPosition(const CLocationDescriptions &descriptions)
{
    CLocation location;
    descriptions.m_location.read(location);
    CHBTrace trace(&traceState);
    CNavPosition position;
    if (!location.position(124, position)) {
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavAudiNG3ImplRequestRgSetPositionNoGeoPosInMLocationAvailable);
        descriptions.m_guidable.read(location);
        if (!location.position(124, position)) {
            if (trace.isEnabled(64))
                trace.debug(sCSPHNavAudiNG3ImplRequestRgSetPositionNoGeoPosInMGuidableAvailable);
            return;
        }
    }
    CHBString command;
    long x;
    long y;
    convertCoordinates(5, position.longitude(), position.latitude(), 3, &x, &y);
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavAudiNG3ImplRequestRgSetPositionMOSTDDXACLdLd, position.longitude(),
                    position.latitude(), x, y);
    command.format(sPsdrLdLd0, x, y);
    sendAclineCommand(command);
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavAudiNG3ImplRequestRgSetPositionPositionInTheNextLine);
    if (trace.isEnabled(64))
        trace.debug(sS, location.toString().c_str());
}

void CSPHNavAudiNG3Impl::requestRgCalculateRoute(const CRouteDescription &description,
                                                 const int &routeCount)
{
    CRoute route;
    checkRouteData(description, route);
    CTurnList turns;
    onTurnListChange(turns);
    CHBTrace trace(&traceRouteCalculation);
    if (trace.isEnabled(8)) {
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavAudiNG3ImplRequestRgCalculateRouteDRouteInTheNextLines, routeCount);
        for (unsigned char i = 0; i < route.count(); i++) {
            if (trace.isEnabled(64))
                trace.debug(sS, route.at(i).toString().c_str());
        }
    }
    if (routeCount) {
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavAudiNG3ImplRequestRgCalculateRouteCallMNavAppCtrlRequestAFATriggerVoiceOutputRg2);
        m_routeCount = routeCount;
        m_requestedRoute = route;
        m_voice->trigger(sRg2, 5);
        m_isRouteRequested = 1;
        startRouteCalculationNow();
    }
    updateDestination(description);
}

void CSPHNavAudiNG3Impl::requestRgStartGuidanceRoute(const CRouteDescription &description)
{
    CTurnList turns;
    onTurnListChange(turns);
    CRoute route;
    checkRouteData(description, route);
    CHBTrace trace(&traceState);
    if (trace.isEnabled(8)) {
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavAudiNG3ImplRequestRgStartGuidanceRouteRouteInTheNextLines);
        for (unsigned char i = 0; i < route.count(); i++) {
            if (trace.isEnabled(64))
                trace.debug(sS, route.at(i).toString().c_str());
        }
    }
    updateDestination(description);
    reportDestination(0, 0, m_latitude, m_longitude, m_guidanceMode, m_routeOptions, 0, 0);
    m_device->startGuidance(route);
}
