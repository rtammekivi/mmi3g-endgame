#ifndef CGNAVDEVLIPREPAREROUTESM_H
#define CGNAVDEVLIPREPAREROUTESM_H

#pragma interface

#include "CGNavDevRGSM.h"
#include "CGNavDevRequests.h"
#include "CGNavDevStateMachines.h"

class CGNavDevLIPrepareRouteSM : public CGNavDevMachine, public CGNavDevCommandListener {
public:
    enum State {
        STATE_IDLE,
        STATE_PREPARING_ROUTE
    };
    enum {
        POINT_TYPE_SOFT_DESTINATION = 2,
        POINT_TYPE_WAYPOINT = 128
    };

    explicit CGNavDevLIPrepareRouteSM(CGNavDevCtrl *controller);
    virtual void processMessage(const CGNavDevMessage &message) __asm__("FUN_08d96718");
    virtual void setStateText(const CHBString &text) __asm__("FUN_08d967a4");
    virtual ~CGNavDevLIPrepareRouteSM();
    virtual void reset();
    virtual void prepareRoute(const CNavRoute &route) __asm__("FUN_08d96530");
    virtual void processDetailGet(CGNavDevDetailGet *command) __asm__("FUN_08d96e8c");
    virtual void processDetailGetError(CGNavDevDetailGet *command) __asm__("FUN_08d96624");
    virtual void processDetailGetRelease();
    virtual const char *stateName() const __asm__("FUN_08d9685c");
    virtual void prepareNextPoint() __asm__("FUN_08d968a0");
    virtual void clear() __asm__("FUN_08d96450");

private:
    CNavRoute m_route;
    CNavRoute m_preparedRoute;
    int m_index;
    CGNavDevDetailGet m_detailGet;
    CNavGeoPos m_position;
    CNavLocation m_location;
};

#endif
