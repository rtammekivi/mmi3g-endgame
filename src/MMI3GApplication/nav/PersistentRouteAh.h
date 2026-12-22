#ifndef PERSISTENTROUTEAH_H
#define PERSISTENTROUTEAH_H

#pragma interface
#include "CHBTrace.h"
#include "CSGNavProxies.h"
#include "CSGNavRouteMemoryProxy.h"

class CPersistentRouteCtrl {
public:
    CSGNavAppListener *navAppListener() { return (CSGNavAppListener *)this; }
    CSGNavRouteMemoryListener *routeMemoryListener() { return (CSGNavRouteMemoryListener *)m_routeMemoryListener; }

private:
    char m_pad0[32];
    char m_routeMemoryListener[16];

public:
    CSGNavAppProxy *m_navApp;
    int m_52;
    CSGNavRouteMemoryProxy *m_routeMemory;
};

class PersistentRouteAh {
public:
    void prepareLdforGetDetails(CNavLocation &location) __asm__("FUN_0859befc");
    void makeRoutePersistent(const CNavRoute &route, const int &index) __asm__("FUN_0859bff0");
    void requestLI_GetDetailsForRmMakeRoutePersistent(const CNavLocation &location) __asm__("FUN_0859c178");
    void setRmPersistentRouteAndResponseRmMakeRoutePersistentResult(const CNavRoute &route, const int &status, const int &result) __asm__("FUN_0859c228");

private:
    int m_0;
    CPersistentRouteCtrl *m_listener;
    CSPHNavPresCtrl *m_ctrl;
};

#endif
