/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CRouteManager.h"

extern const char textInvalidRoot[] __asm__("s_09419598");
extern const char textInvalidSegment[] __asm__("s_094195d4");
extern const char textAddFailed[] __asm__("s_09419620");


int CRouteManager::getRoot(int parent, CRouteList *list)
{
    list->reset();
    list->addSegment(m_routes.segment(), parent, 1, m_routes.time());
    list->setStatus(0);
    list->finish();
    list->release();
    return 1;
}

int CRouteManager::getRootNode(const CRouteSegment &segment, int parent, CRouteList *list)
{
    int isAdded = 1;
    list->reset();
    if (segment.type() == SEGMENT_ROOT) {
        CRoute *route = m_routes.findRoute(segment);
        if (route && list->addRoute(route, parent)) {
            logMessage(routeLogInfo, textInvalidRoot);
            isAdded = 0;
        }
    } else {
        CRoute *route = m_routes.findRoute(segment);
        if (!route) {
            logMessage(routeLogWarning, textInvalidSegment);
            isAdded = 0;
        } else {
            if (list->addSegment(route->segment(), parent, route->distance(), route->time())) {
                logMessage(routeLogWarning, textAddFailed);
                isAdded = 0;
            }
        }
    }
    if (isAdded) {
        list->setStatus(0);
        list->finish();
    }
    list->release();
    return isAdded;
}

int CRouteManager::acknowledgeRoute(CNavRequester *client, int handle)
{
    CRoute *route = m_routes.route(ROUTE_ACTIVE);
    if (!route)
        return 0;
    if (route->handle() != handle)
        return 0;
    if (!route->isValid())
        return 0;
    m_engine.m_reporter->sendAcknowledge(client, handle);
    return 1;
}
