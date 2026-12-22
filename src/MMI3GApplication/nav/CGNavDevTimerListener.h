#ifndef CGNAVDEVTIMERLISTENER_H
#define CGNAVDEVTIMERLISTENER_H

#pragma interface

#include "CHBTimer.h"

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    virtual void onTimer(const CNavTimerEvent &event);

private:
    int m_4[3];
};

#endif
