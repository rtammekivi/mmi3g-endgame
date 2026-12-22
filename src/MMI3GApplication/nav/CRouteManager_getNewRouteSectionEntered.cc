/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "CRouteManager.h"

extern const char textStart[] __asm__("s_09419658");
extern const char textRequest[] __asm__("s_0941968c");
extern const char textNoRoute[] __asm__("s_094196e4");
extern const char textInvalidHandle[] __asm__("s_09419720");
extern const char textInvalidRoute[] __asm__("s_09419770");
extern const char textNoDistances[] __asm__("s_094197ac");
extern const char textEnd[] __asm__("s_094197f0");

int routeDistances(int *distance, int *time) __asm__("FUN_08223da8");

int CRouteManager::getNewRouteSectionEntered(CNavRequester *client, const SNavOrderKey &order, int handle)
{
    navMarkLog->mark(textStart);
    logMessage(routeLogInfo, textRequest, client, order.m_orderNumber, order.m_deviceId, handle);
    CRoute *route = m_routes.route(ROUTE_ACTIVE);
    if (!route) {
        logMessage(routeLogWarning, textNoRoute);
        return 0;
    }
    int activeHandle = route->handle();
    if (activeHandle != handle) {
        logMessage(routeLogWarning, textInvalidHandle, handle, activeHandle);
        return 0;
    }
    if (!route->isValid()) {
        logMessage(routeLogWarning, textInvalidRoute);
        return 0;
    }
    int distance;
    int time;
    if (!routeDistances(&distance, &time)) {
        logMessage(routeLogWarning, textNoDistances);
        return 0;
    }
    m_engine.m_reporter->sendSectionEntered(client, order, route->handle(), distance, time);
    navMarkLog->mark(textEnd);
    return 1;
}
