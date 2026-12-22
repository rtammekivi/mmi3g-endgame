/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10SGPositionC1Ev=0x08340410 _ZN10SGPositionC1ERKS_=0x08340424 _ZN10SGPositionC1ERKiS1_=0x080c0750 _ZN10SGPositionD1Ev=0x0834043a _ZN18CAlternativeRoutesC1Ev=0x0856a2c4 _ZN18CAlternativeRoutesC1ERK13CNavRouteData=0x0856bbd0 */
#include "MapPresCtrl.h"

int convertCoordinate(int from, int x, int y, int to, int *longitude, int *latitude) __asm__("FUN_08ca85c4");

extern const CHBTraceInfo traceBlockAccepted __asm__("d_09ce07c8");
extern const CHBTraceInfo traceCommandResult __asm__("d_09ce07bc");
extern const CHBTraceInfo traceUnhandledEvent __asm__("d_09ce07b0");
extern const CHBTraceInfo traceNavPresEvent __asm__("d_09ce0774");
extern const CHBTraceInfo traceGuidanceActive __asm__("d_09ce07a4");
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
