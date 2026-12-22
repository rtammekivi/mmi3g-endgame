#ifndef CCALLLISTFSM_H
#define CCALLLISTFSM_H

#pragma interface
#include "CHBString.h"

class CHBEventHandler {
public:
    CHBEventHandler();
    virtual ~CHBEventHandler();
    virtual void vf08();
    virtual void vf0c();

private:
    int m_4[3];
};

class CHBTimer {
public:
    CHBTimer(CHBEventHandler *owner);

private:
    int m_0[4];
};

struct CHBTimerEvent {
    int m_0[5];
    int m_timer;
};

class CCallListFSMContext;

class CReleaseCause {
public:
    CReleaseCause();

private:
    int m_0[6];
};

class CCallListFSMTriggers {
public:
    CCallListFSMTriggers();
    virtual void vf00();
    void initialize() __asm__("FUN_0921a800");

private:
    int m_4[3];
};

class CCallListFSM : public CHBEventHandler, public CCallListFSMTriggers {
public:
    CCallListFSM(CCallListFSMContext *context);
    void processEvent(const CHBTimerEvent &event) __asm__("FUN_0921bd18");
    void onTimerDisconnectTimeout() __asm__("FUN_0921bbec");
    void onTimerNoExtendedReleaseCauseUpdate() __asm__("FUN_0921baa4");
    void onTimerNameResolutionTimeout() __asm__("FUN_0921b978");

private:
    CCallListFSMContext *m_context;
    int m_history[18];
    int m_state;
    int m_inAction;
    CHBTimer m_disconnectTimer;
    int m_disconnectTimeout;
    CHBTimer m_releaseCauseTimer;
    int m_releaseCauseTimeout;
    CHBTimer m_nameResolutionTimer;
    int m_nameResolutionTimeout;
    int m_176;
    int m_180;
    CReleaseCause m_releaseCause;
    int m_208;
    CHBString m_number;
};

#endif
