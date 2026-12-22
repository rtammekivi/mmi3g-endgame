#ifndef ROUTEMEMORYAH_H
#define ROUTEMEMORYAH_H

#pragma interface
#include "CHBTrace.h"
#include "CSGNavRouteMemoryProxy.h"
#include "CSPHNavPresCtrl.h"

class RouteMemoryAh {
public:
    RouteMemoryAh(CSGNavRouteMemoryListener *listener, CSPHNavPresCtrl *ctrl);
    static void *operator new(unsigned size) throw() __asm__("FUN_0807e738");
    void requestRmRouteAdd(CSGNavRouteMemoryProxy *const &proxy, const CNavRoute &route, const CHBString &name) __asm__("FUN_0859cf80");
    void responseRmRouteGetResult(const int &resultCode, const CNavRoute &route) __asm__("FUN_0859d39c");

private:
    int m_0;
    CSGNavRouteMemoryListener *m_listener;
    CSPHNavPresCtrl *m_ctrl;
};

#endif
