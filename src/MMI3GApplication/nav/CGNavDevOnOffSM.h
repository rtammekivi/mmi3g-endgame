#ifndef CGNAVDEVONOFFSM_H
#define CGNAVDEVONOFFSM_H

#pragma interface

#include "CGNavDevRequests.h"
#include "CGNavDevStateMachines.h"
#include "CHBTimer.h"

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    virtual void onTimer(const CNavTimerEvent &event);

private:
    int m_4[3];
};

class CGNavDevOnOffSM : public CGNavDevMachine, public CHBTimerListener {
public:
    enum State {
        STATE_DISCONNECTED,
        STATE_INOPERABLE,
        STATE_OPERABLE
    };
    enum NavState {
        NAV_STATE_OFF = 0,
        NAV_STATE_STARTING = 1,
        NAV_STATE_OPERABLE = 2,
        NAV_STATE_UNKNOWN = 3
    };

    explicit CGNavDevOnOffSM(CGNavDevCtrl *controller);
    virtual void processMessage(const CGNavDevMessage &message) __asm__("FUN_08d95dd8");
    virtual CHBString stateText() const __asm__("FUN_08d9610c");
    virtual ~CGNavDevOnOffSM();
    virtual void reset() __asm__("FUN_08d95cfc");
    virtual void processTimer(const CNavTimerEvent &event);
    virtual void setNavState(int navState) __asm__("FUN_08d95f70");
    virtual const char *stateName() const __asm__("FUN_08d960c8");

private:
    CGNavDevOnOffSM *self() __asm__("FUN_08d95cdc");

    CHBTimer m_timer;
    int m_isConnected;
    int m_navState;
};

#endif
