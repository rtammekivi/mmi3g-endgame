/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "../profilemanager/CHBTimer.h"

extern const CHBTraceInfo traceCAdbActionQueueProcessEvent __asm__("d_09cff654");
extern const char s_09683474[];

class CAdbAction {
public:
    virtual ~CAdbAction();
    virtual void perform();
    virtual const char *name() const;
    virtual int timeout() const;
};

class CAdbActionList {
public:
    CAdbAction *&operator[](int index) __asm__("FUN_08882f50");

private:
    int m_0[4];
};

class CAdbActionQueue {
public:
    void processEvent(const CHBTimerEvent &event) __asm__("FUN_08882f84");

private:
    int m_0[4];
    CAdbActionList m_actions;
    CHBTimer *m_timer;
};

void CAdbActionQueue::processEvent(const CHBTimerEvent &event)
{
    CHBTrace trace(&traceCAdbActionQueueProcessEvent);
    if (*event.m_timer == *m_timer)
        trace.error(s_09683474, m_actions[0]->name(), m_actions[0]->timeout());
}
