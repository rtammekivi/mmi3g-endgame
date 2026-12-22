#ifndef CSWTIMER_H
#define CSWTIMER_H

#pragma interface

#include "CHBString.h"

class CSWTimer;

class CASWDLTimerListener {
public:
    CASWDLTimerListener();
    virtual ~CASWDLTimerListener();
    virtual void onTimer(const CSWTimer *timer) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSWTimer {
public:
    CSWTimer(CASWDLTimerListener *listener, const CHBString &name);
    virtual ~CSWTimer();
    virtual void start(int milliseconds, int count) __asm__("FUN_086ed104");
    virtual void stop() __asm__("FUN_086ed11a");
    virtual void v4();
    virtual bool matches(const CSWTimer *timer) const __asm__("FUN_086ed146");
    unsigned remaining() const __asm__("FUN_086ed15c");
    CHBString name() const __asm__("FUN_086ed188");

private:
    int m_4;
    int m_8;
    int m_12;
};

#endif
