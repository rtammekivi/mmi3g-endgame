/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "CRouteManager.h"

int CRouteManager::getRoutes(CNavRequester *client, int parent, CRouteList *list, const int isActive)
{
    list->reset();
    m_routes.addRoutes(4, parent, list, 0);
    m_routes.addRoutes(3, parent, list, 0);
    m_routes.addRoutes(9, parent, list, 0);
    m_routes.addRoutes(10, parent, list, 0);
    m_routes.addRoutes(11, parent, list, isActive == 1);
    list->setStatus(0);
    list->finish();
    list->release();
    return 1;
}
