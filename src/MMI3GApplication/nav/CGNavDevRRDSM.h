#ifndef CGNAVDEVRRDSM_H
#define CGNAVDEVRRDSM_H

#pragma interface

#include "CGNavDevRequests.h"
#include "CGNavDevStateMachines.h"

class CGNavDevRRDSM : public CGNavDevMachine {
public:
    enum State {
        STATE_DISCONNECTED,
        STATE_IDLE,
        STATE_WAITING_FOR_TRIP,
        STATE_WAITING_FOR_REORDER,
        STATE_CALCULATING,
        STATE_CANCELLING,
        STATE_KILLING_ROUTE
    };
    enum { CALCULATION_ACTIVE = 2 };

    explicit CGNavDevRRDSM(CGNavDevCtrl *controller);
    virtual void processEvent(const CGNavDevEvent &event) __asm__("FUN_08d94274");
    virtual void processMessage(const CGNavDevMessage &message) __asm__("FUN_08d940b4");
    virtual void processError(const CGNavDevMessage &message) __asm__("FUN_08d941b0");
    virtual ~CGNavDevRRDSM();
    virtual void startCalculation(const CNavRoute &route) __asm__("FUN_08d93db4");
    virtual void stopCalculation() __asm__("FUN_08d93ec4");
    virtual const char *stateName() const __asm__("FUN_08d94e20");
    virtual void requestTrip(const CNavRoute &route) __asm__("FUN_08d94e98");
    virtual void killRoute() __asm__("FUN_08d94870");
    virtual void startRealRoadDistance() __asm__("FUN_08d94984");
    virtual void cancelRealRoadDistance() __asm__("FUN_08d94a78");
    virtual void cancel() __asm__("FUN_08d94c80");
    virtual void checkPending() __asm__("FUN_08d94b70");
    virtual void processNewTrip() __asm__("FUN_08d94358");
    virtual void processNewTripError();
    virtual void processReorderTripDefinition() __asm__("FUN_08d94528");
    virtual void processReorderTripDefinitionError() __asm__("FUN_08d945c8");
    virtual void processDistanceTimeInfoGet() __asm__("FUN_08d94654");
    virtual void processKillRoute();
    virtual void setCalculationState(int state);
    virtual void setActive(int isActive) __asm__("FUN_08d94d50");
    virtual void clear() __asm__("FUN_08d93fd0");

private:
    int m_isCancelled;
    int m_count;
    int m_routeHandle;
    CNavRoute m_route;
    int m_isPending;
    int m_calculationState;
};

#endif
