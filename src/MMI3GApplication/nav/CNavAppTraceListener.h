#ifndef CNAVAPPTRACELISTENER_H
#define CNAVAPPTRACELISTENER_H

#pragma interface
#include "CSGNavProxies.h"

struct CNavAppTraceEvent {
    int m_0[7];
    unsigned m_id;
};

class CNavAppTraceListener {
public:
    void processEvent(const CNavAppTraceEvent &event) __asm__("FUN_08127188");

private:
    int m_0[4];
    CNavInputState m_inputState;
};

#endif
