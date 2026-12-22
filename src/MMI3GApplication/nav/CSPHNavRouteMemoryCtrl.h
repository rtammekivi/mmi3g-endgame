#ifndef CSPHNAVROUTEMEMORYCTRL_H
#define CSPHNAVROUTEMEMORYCTRL_H

#pragma interface
#include "RouteMemoryAh.h"

class CHmiRoute {
public:
    CHBString toString() const __asm__("FUN_085ceeec");
    void convert(CNavRoute &route) const __asm__("FUN_085cf08c");
};

class CRouteMemoryFSM {
public:
    CRouteMemoryFSM(RouteMemoryAh *handler);
    static void *operator new(unsigned size) throw() __asm__("FUN_0807e738");
    void setProxy(CSGNavRouteMemoryProxy *proxy) { m_proxy = proxy; }
    void start() __asm__("FUN_085a8a10");
    void requestRouteGet() __asm__("FUN_085a8c00");
    void requestRouteAdd() __asm__("FUN_085a9070");

    char m_pad0[200];
    CNavRoute m_route;
    CHBString m_addName;
    char m_pad340[8];
    CSGNavRouteMemoryProxy *m_proxy;
    int m_routeID;
    CHBString m_getName;
    int m_360;
};

class CSPHNavRouteMemoryCtrl : public CSGNavRouteMemoryListener {
public:
    CSPHNavRouteMemoryCtrl(CSPHNavPresCtrl *ctrl);
    virtual ~CSPHNavRouteMemoryCtrl();
    virtual void processEvent(const CSGNavRouteMemoryNotificationEvent &event);
    CSGNavRouteMemoryProxy *getRMProxy(const int &rmID) __asm__("FUN_085900c8");
    void requestRmRouteAdd(const int &rmID, const CHmiRoute &route, const CHBString &name) __asm__("FUN_0859029c");
    void requestRmRouteGet(const int &rmID, const int &routeID, const CHBString &name) __asm__("FUN_085905d4");

private:
    CSGNavRouteMemoryProxy *m_wpProxy;
    CSGNavRouteMemoryProxy *m_rpProxy;
    CSPHNavPresCtrl *m_ctrl;
    RouteMemoryAh *m_handler;
    CRouteMemoryFSM *m_fsm;
    int m_operable;
};

#endif
