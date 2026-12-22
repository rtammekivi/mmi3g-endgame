#ifndef CGNAVDEVRGALTERNATIVSM_H
#define CGNAVDEVRGALTERNATIVSM_H

#pragma interface

#include "CGNavDevRGSM.h"

class CGNavDevRouteHandles {
public:
    CGNavDevRouteHandles();
    ~CGNavDevRouteHandles();
    int count() const { return m_count; }
    int &at(int index) __asm__("FUN_08073230");
    void append(const int &routeHandle) __asm__("FUN_0806dfe8");
    void remove(int first, int last) __asm__("FUN_08080b58");

private:
    int m_count;
    int m_4[3];
};

class CGNavDevRGAlternativSM : public CGNavDevRGSM {
public:
    explicit CGNavDevRGAlternativSM(CGNavDevCtrl *controller);
    virtual void onConnected();
    virtual void processEvent(const CGNavDevEvent &event) __asm__("FUN_08d717ac");
    virtual void processMessage(const CGNavDevMessage &message) __asm__("FUN_08d71268");
    virtual void processError(const CGNavDevMessage &message) __asm__("FUN_08d71638");
    virtual CHBString stateText() const __asm__("FUN_08d71d24");
    virtual ~CGNavDevRGAlternativSM();
    virtual void startGuidance(const CNavRoute &route) __asm__("FUN_08d7210c");
    virtual void stopGuidance() __asm__("FUN_08d71070");
    virtual void calculate(const CNavRoute &route, const int &isExclusive, const unsigned short &options) __asm__("FUN_08d70de8");
    virtual void startCalculatedGuidance(const int &routeHandle) __asm__("FUN_08d70f38");
    virtual void removeWay(const int &routeHandle) __asm__("FUN_08d722ac");
    virtual void removeAllWays(const int &routeHandle) __asm__("FUN_08d72358");
    virtual void onDetailGet() __asm__("FUN_08d71ee8");
    virtual void requestNewTrip(const CNavRoute &route) __asm__("FUN_08d72520");
    virtual void continueStartGuidance() __asm__("FUN_08d71854");
    virtual void requestCalculateRoute() __asm__("FUN_08d71c54");
    virtual void killRoute(int routeHandle) __asm__("FUN_08d7112c");
    virtual void continueKillWays() __asm__("FUN_08d72074");

private:
    CNavRoute m_plannedRoute;
    int m_isCalculation;
    int m_calculatedRouteHandle;
    int m_isExclusive;
    int m_isStartByHandle;
    CGNavDevRouteHandles m_waysToKill;
    unsigned short m_options;
    int m_isKillingRoute;
};

#endif
