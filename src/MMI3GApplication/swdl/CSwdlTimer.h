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
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int isExpired(int timer) __asm__("FUN_086ed146");

    void start(int interval, int count) __asm__("FUN_086ed104");
    void stop() __asm__("FUN_086ed11a");
    int isRunning() __asm__("FUN_086ed15c");
    int isActive() __asm__("FUN_086ed130");
    CHBString name() const __asm__("FUN_086ed188");

private:
    int m_4[3];
};

#endif
