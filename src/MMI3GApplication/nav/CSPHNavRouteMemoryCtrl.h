#ifndef CSPHNAVROUTEMEMORYCTRL_H
#define CSPHNAVROUTEMEMORYCTRL_H

#pragma interface
#include "CSGNavEvents.h"
#include "RouteMemoryAh.h"

class CHmiRouteInfo {
public:
    CHmiRouteInfo();

    int m_id;
    void setId(int id) { m_id = id; }
    void setName(const CHBString &name) { m_name = name; }

    CHBString m_name;
};

template <> CHBList<CHmiRouteInfo>::CHBList();
template <> CHBList<CHmiRouteInfo>::~CHBList();
template <> CHBList<CHmiRouteInfo> &CHBList<CHmiRouteInfo>::operator=(const CHBList<CHmiRouteInfo> &other) __asm__("FUN_08590a98");
template <> void CHBList<CHmiRouteInfo>::append(const CHmiRouteInfo &value) __asm__("FUN_085909e8");

class CHmiRouteInfos {
public:
    CHmiRouteInfos();

    void setRmID(unsigned short rmID) { m_rmID = rmID; }

    unsigned short m_rmID;
    CHBList<CHmiRouteInfo> m_infos;
};

template <> CHBList<CHmiRouteInfos>::CHBList();
template <> CHBList<CHmiRouteInfos>::~CHBList();
template <> void CHBList<CHmiRouteInfos>::append(const CHmiRouteInfos &value) __asm__("FUN_08590cec");

class CHmiRoute {
public:
    CHBString toString() const __asm__("FUN_085ceeec");
    void convert(CNavRoute &route) const __asm__("FUN_085cf08c");
};

class CRouteMemoryFSM {
public:
    enum { STATE_INIT = 1, STATE_IDLE = 2, STATE_NONE = 8 };

    CRouteMemoryFSM(RouteMemoryAh *handler);
    virtual ~CRouteMemoryFSM();
    static void *operator new(unsigned size) throw() __asm__("FUN_0807e738");
    CSGNavRouteMemoryProxy *const &getProxy() const { return m_proxy; }
    void setProxy(CSGNavRouteMemoryProxy *proxy) { m_proxy = proxy; }
    void start() __asm__("FUN_085a8a10");
    void setCurrentRouteID(const int &routeID) { m_currentRouteID = routeID; }
    void responseRouteGet() __asm__("FUN_085a918c");
    void responseResult() __asm__("FUN_085a92e8");
    void requestRouteGet() __asm__("FUN_085a8c00");
    void requestRouteAdd() __asm__("FUN_085a9070");

private:
    RouteMemoryAh *m_handler;
    int m_history[9];
    int m_state;
    int m_active;

public:
    int m_resultCode;
    int m_resultRouteID;
    int m_currentRouteID;
    CNavRoute m_currentRoute;
    CNavRoute m_route;
    CHBString m_addName;
    int m_340;
    int m_344;
    CSGNavRouteMemoryProxy *m_proxy;
    int m_routeID;
    CHBString m_getName;
    int m_getResultCode;
};

class CSPHNavRouteMemoryCtrl : public CSGNavRouteMemoryListener {
public:
    CSPHNavRouteMemoryCtrl(CSPHNavPresCtrl *ctrl);
    virtual ~CSPHNavRouteMemoryCtrl();
    virtual void processEvent(const CSGNavRouteMemoryNotificationEvent &event);
    void convertResult(const int &from, int &to) __asm__("FUN_085900ac");
    void updateRouteInfoVector() __asm__("FUN_08590d08");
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
