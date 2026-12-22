#ifndef CGNAVDEVCOMMANDQUEUESM_H
#define CGNAVDEVCOMMANDQUEUESM_H

#pragma interface

#include "CGNavDevCommand.h"
#include "CGNavDevStateMachines.h"
#include "CGNavDevTimerListener.h"

class CGNavDevCommandList {
public:
    CGNavDevCommandList();
    ~CGNavDevCommandList();
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[3];
};

class CGNavDevCommandQueueSM : public CGNavDevMachine, public CHBTimerListener {
public:
    enum State {
        STATE_DISCONNECTED,
        STATE_IDLE,
        STATE_PROCESSING
    };
    enum { TIMEOUT_SECONDS = 30 };

    CGNavDevCommandQueueSM(CGNavDevCtrl *controller, const CHBString &queueName);
    virtual CHBString stateText() const __asm__("FUN_08d9fdf4");
    virtual ~CGNavDevCommandQueueSM();
    virtual void addCommand(CGNavDevCommand &command);
    virtual void abortAll();
    virtual void processTimer(const CNavTimerEvent &event) __asm__("FUN_08d9fc60");
    virtual const char *stateName() const __asm__("FUN_08d9fdb0");

private:
    CGNavDevCommandQueueSM *self() __asm__("FUN_08d9fc08");

    CGNavDevCommandList m_commands;
    CGNavDevCommand *m_command;
    CHBTimer m_timer;
    CHBString m_queueName;
    int m_isTimedOut;
};

#endif
