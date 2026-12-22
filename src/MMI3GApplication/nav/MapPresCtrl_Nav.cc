/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN20CManoeuvreDescriptorC1ERKS_=0x0833ff3c _ZN20CManoeuvreDescriptorD1Ev=0x0833fb48 _ZN18CManoeuvreDistanceC1ERKS_=0x08345560 _ZN18CManoeuvreDistanceD1Ev=0x0834557e _ZN10SGPositionC1Ev=0x08340410 _ZN10SGPositionC1ERKS_=0x08340424 _ZN10SGPositionC1ERKiS1_=0x080c0750 _ZN10SGPositionD1Ev=0x0834043a _ZN18CAlternativeRoutesC1Ev=0x0856a2c4 _ZN18CAlternativeRoutesC1ERK13CNavRouteData=0x0856bbd0 */
#include "MapPresCtrl.h"

int convertCoordinate(int from, int x, int y, int to, int *longitude, int *latitude) __asm__("FUN_08ca85c4");

extern const CHBTraceInfo traceBlockAccepted __asm__("d_09ce07c8");
extern const CHBTraceInfo traceCommandResult __asm__("d_09ce07bc");
extern const CHBTraceInfo traceUnhandledEvent __asm__("d_09ce07b0");
extern const CHBTraceInfo traceNavPresEvent __asm__("d_09ce0774");
extern const CHBTraceInfo traceGuidanceActive __asm__("d_09ce07a4");
extern const CHBTraceInfo traceNextManoeuvre __asm__("d_09ce07d4");
extern const CHBTraceInfo traceManoeuvreDistance __asm__("d_09ce07e0");
extern const CHBTraceInfo traceMetricSystem __asm__("d_09ce078c");
extern const CHBTraceInfo traceReachedDestinations __asm__("d_09ce0780");
extern const char s_nextManoeuvreFailed[] __asm__("s_09561cd0");
extern const char s_nextManoeuvreId[] __asm__("s_09561d14");
extern const char s_updateZoomEngine[] __asm__("s_09561d50");
extern const char s_manoeuvreDistanceFailed[] __asm__("s_09561d94");
extern const char s_manoeuvreDistance[] __asm__("s_09561dd8");
extern const char s_metricSystemFailed[] __asm__("s_09561e20");
extern const char s_reachedDestinationsFailed[] __asm__("s_09561e5c");
extern const char s_reachedDestinations[] __asm__("s_09561ea4");
extern const char s_navAppEventUnhandled[] __asm__("s_09561ee0");
extern const char sMapPresCtrlNavNotifyBlockAcceptedD[] __asm__("s_09561c34");
extern const char sMapPresCtrlNavNotifySetACLineCommandResultS[] __asm__("s_09561c60");
extern const char sMapPresCtrlNavProcessEventNavDevCtrlEventUnhandled[] __asm__("s_09561c94");
extern const char sMapPresCtrlNavSPHNavigationUpdIdDFailed[] __asm__("s_09562118");
extern const char sMapPresCtrlNavSPHNavigationUpdIdRgActiveFailed[] __asm__("s_0956214c");
extern const char sMapPresCtrlNavReceivedUpdateOfRgActive[] __asm__("s_09562184");
extern const char sMapPresCtrlNavSPHNavigationUpdIdRmPersistentRouteGetFailed[] __asm__("s_095621b4");
extern const char sMapPresCtrlNavProcessEventNavPresEventUnhandled[] __asm__("s_095621f8");

int MapPresCtrl_Nav::hasDestinations() const
{
    if (m_route->isCalculating() || m_destinationCount <= 0)
        return 0;
    return 1;
}

SGPosition MapPresCtrl_Nav::locationPosition() const
{
    int longitude = 0;
    int latitude = 0;
    const CMapCoordinate &coordinate = m_locationPosition;
    convertCoordinate(3, (int)coordinate.m_x, (int)coordinate.m_y, 5, &longitude, &latitude);
    return SGPosition(longitude, latitude);
}

void MapPresCtrl_Nav::readLocationPosition()
{
    SGPosition position;
    m_positionReader.read(m_device->m_position);
    if (m_positionReader.position(124, position) == 1)
        m_locationPosition = SGPosition(position).toCoordinate();
    notify(7);
}

void MapPresCtrl_Nav::onNavEvent(const CNavEvent &event)
{
    switch (event.m_id) {
    case 0x80000003:
        readLocationPosition();
        break;
    case 0x80000018: {
        CHBTrace trace(&traceBlockAccepted);
        if (trace.isEnabled(64))
            trace.debug(sMapPresCtrlNavNotifyBlockAcceptedD, m_device->m_isBlockAccepted);
        break;
    }
    case 0x80000010: {
        CHBTrace trace(&traceCommandResult);
        if (trace.isEnabled(64))
            trace.debug(sMapPresCtrlNavNotifySetACLineCommandResultS, m_device->m_commandResult.c_str());
        break;
    }
    default: {
        CHBTrace trace(&traceUnhandledEvent);
        trace.warning(sMapPresCtrlNavProcessEventNavDevCtrlEventUnhandled);
        break;
    }
    }
}

static inline int isUpdateFailed(int status)
{
    int isNotAvailable = status != 514;
    int isNotValid = status != 512;
    return isNotAvailable & isNotValid;
}

inline void MapPresCtrl_Nav::onGuidanceActive(int status)
{
    CHBTrace trace(&traceGuidanceActive);
    if (isUpdateFailed(status)) {
        trace.error(sMapPresCtrlNavSPHNavigationUpdIdRgActiveFailed);
    } else {
        trace.info(sMapPresCtrlNavReceivedUpdateOfRgActive);
        notify(3);
    }
}

void MapPresCtrl_Nav::onNavPresEvent(const CNavEvent &event)
{
    CHBTrace trace(&traceNavPresEvent);
    int status = event.m_status;
    if (isUpdateFailed(status)) {
        const unsigned int &id = event.m_id;
        trace.error(sMapPresCtrlNavSPHNavigationUpdIdDFailed, id);
    } else {
        switch (event.m_id) {
        case 0xc0000000:
            onGuidanceActive(status);
            break;
        case 0xc0000025: {
            int routeStatus = m_route->m_persistentRouteStatus;
            m_persistentRoute = m_route->m_persistentRoute;
            if (routeStatus == 2)
                updatePersistentRoute();
            else
                trace.error(sMapPresCtrlNavSPHNavigationUpdIdRmPersistentRouteGetFailed);
            break;
        }
        case 0xc0000029:
            notify(5);
            break;
        default: {
            CHBTrace unhandledTrace(&traceUnhandledEvent);
            unhandledTrace.warning(sMapPresCtrlNavProcessEventNavPresEventUnhandled);
            break;
        }
        }
    }
}

CAlternativeRoutes MapPresCtrl_Nav::alternativeRoutes() const
{
    const CNavRoute *route = m_route;
    const CNavRouteData &data = route->m_alternatives;
    if (route->m_alternativesStatus != 2)
        return CAlternativeRoutes();
    return CAlternativeRoutes(data);
}

void MapPresCtrl_Nav::onNavAppEvent(const CNavEvent &event)
{
    int status = event.m_status;
    switch (event.m_id) {
    case 0xc0000006: {
        CHBTrace trace(&traceNextManoeuvre);
        if (isUpdateFailed(status)) {
            trace.error(s_nextManoeuvreFailed);
        } else {
            int manoeuvreStatus = m_app->m_manoeuvreStatus;
            CManoeuvreDescriptor manoeuvre(m_app->m_manoeuvre);
            if (trace.isEnabled(64))
                trace.debug(s_nextManoeuvreId, manoeuvre.id());
            if (manoeuvreStatus != 2)
                trace.error(s_nextManoeuvreFailed);
            if (manoeuvre.id() != 0 && m_manoeuvre.id() != manoeuvre.id()) {
                trace.info(s_updateZoomEngine);
                notify(0);
            }
            m_manoeuvre = manoeuvre;
        }
        break;
    }
    case 0xc0000005: {
        CHBTrace trace(&traceManoeuvreDistance);
        if (isUpdateFailed(status)) {
            trace.error(s_manoeuvreDistanceFailed);
        } else {
            int distanceStatus = m_app->m_manoeuvreDistanceStatus;
            CManoeuvreDistance distance(m_app->m_manoeuvreDistance);
            if (trace.isEnabled(64))
                trace.debug(s_manoeuvreDistance, distance.toString().c_str(), distance.m_isBargraphShown, m_isDistanceAwaited);
            if (distanceStatus != 2)
                trace.error(s_manoeuvreDistanceFailed);
            if (m_isDistanceAwaited && distance.m_isBargraphShown) {
                m_isDistanceAwaited = 0;
                notify(1);
            }
        }
        break;
    }
    case 0xc000002a: {
        CHBTrace trace(&traceMetricSystem);
        if (isUpdateFailed(status))
            trace.error(s_metricSystemFailed);
        else
            notify(6);
        break;
    }
    case 0xc0000041: {
        CHBTrace trace(&traceReachedDestinations);
        if (isUpdateFailed(status)) {
            trace.error(s_reachedDestinationsFailed);
        } else {
            m_reachedDestinations = m_app->m_reachedDestinations;
            notify(8);
            trace.info(s_reachedDestinations, m_reachedDestinations);
        }
        break;
    }
    default: {
        CHBTrace trace(&traceUnhandledEvent);
        trace.warning(s_navAppEventUnhandled);
        break;
    }
    }
}
