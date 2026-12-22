#ifndef CSWDLTIMERHANDLER_H
#define CSWDLTIMERHANDLER_H

#pragma interface

#include "CHBString.h"

class CSwdlTimerHandler {
public:
    CSwdlTimerHandler();
    virtual ~CSwdlTimerHandler();
    virtual void onTimer(int timer) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSwdlTimer {
public:
    CSwdlTimer(CSwdlTimerHandler *handler, const CHBString &name);
    ~CSwdlTimer();
    void start(int ms, int single) __asm__("FUN_086ed104");
    void stop() __asm__("FUN_086ed11a");
    int isExpired(int timer) const __asm__("FUN_086ed146");
    int isRunning() const __asm__("FUN_086ed15c");

private:
    int m_0;
    int m_4;
    void *m_timer;
    CHBString m_name;
};

#endif
