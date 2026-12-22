#ifndef CGNAVDEVCOMMANDQUEUESM_H
#define CGNAVDEVCOMMANDQUEUESM_H

#pragma interface
#include "CGNavDevCommands.h"

class CGNavDevTimer {
public:
    void stop() __asm__("FUN_08094a38");
    void start(int milliseconds, int isSingleShot) __asm__("FUN_08094afc");

private:
    int m_data[2];
};

class CGNavDevCommandQueueSM : public CGNavDevContext {
public:
    enum State { STATE_DISCONNECTED, STATE_IDLE, STATE_PROCESSING };

    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual void unused4();
    virtual CHBString stateName() const;
    virtual int state() const;
    virtual void unused7();
    virtual void unused8();
    virtual void unused9();
    virtual void unused10();
    virtual void unused11();
    virtual void unused12();
    virtual void unused13();
    virtual void unused14();
    virtual void setState(int state);

    void abortAll() __asm__("FUN_08da0044");
    void runNext() __asm__("FUN_08da00d8");
    void processError(const CGNavDevMessage &message) __asm__("FUN_08da01b0");
    void processEvent(const CGNavDevMessage &message) __asm__("FUN_08da02b8");
    void add(CGNavDevCommand *command) __asm__("FUN_08da03f0");

private:
    int m_machine[8];
    CHBList<CGNavDevCommand *> m_commands;
    CGNavDevCommand *m_current;
    CGNavDevTimer m_timer;
    int m_64[2];
    CHBString m_name;
    int m_isTimeExceeded;
};

#endif
