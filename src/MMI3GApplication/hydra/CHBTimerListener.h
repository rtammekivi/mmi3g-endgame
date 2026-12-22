#ifndef CHBTIMERLISTENER_H
#define CHBTIMERLISTENER_H

#pragma interface

struct CHBTimerEvent;

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    virtual void processEvent(CHBTimerEvent *event);

    int m_4[3];
};

#endif
