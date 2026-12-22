#ifndef CSWDLTIMER_H
#define CSWDLTIMER_H

#pragma interface

#include "CHBString.h"

class CSwdlTimerListener {
public:
    CSwdlTimerListener();
    virtual ~CSwdlTimerListener();
    virtual void onTimer(int timer);

private:
    int m_4[3];
};

class CSwdlTimer {
public:
    CSwdlTimer(CSwdlTimerListener *listener, const CHBString &name);
    virtual ~CSwdlTimer();
    virtual void start(int interval, int count) __asm__("FUN_086ed104");
    virtual void stop() __asm__("FUN_086ed11a");
    virtual int isActive() __asm__("FUN_086ed130");
    virtual int isExpired(int timer) __asm__("FUN_086ed146");

    int isRunning() __asm__("FUN_086ed15c");
    CHBString name() const __asm__("FUN_086ed188");

private:
    int m_4[3];
};

#endif
