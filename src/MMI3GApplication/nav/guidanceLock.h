#ifndef NAV_GUIDANCELOCK_H
#define NAV_GUIDANCELOCK_H

struct SGuidanceState;

class CGuidanceLock {
public:
    CGuidanceLock(SGuidanceState *state);
    ~CGuidanceLock();

    int isGuiding() __asm__("FUN_082c1f38");

    SGuidanceState *m_state;
};

#endif
