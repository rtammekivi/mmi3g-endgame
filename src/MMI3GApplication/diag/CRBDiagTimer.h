#ifndef CRBDIAGTIMER_H
#define CRBDIAGTIMER_H

#pragma interface

#include "CRBDiagAsyncSection.h"

class CRBDiagBlockFactory;

class CASWDLTimerListener {
public:
    CASWDLTimerListener();
    virtual ~CASWDLTimerListener();
    virtual void timerExpired() = 0;

private:
    int m_4[3];
};

class CHBTimer {
public:
    CHBTimer(CASWDLTimerListener *listener);
    ~CHBTimer();
    void start(int interval, int count) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");

private:
    int m_0[4];
};

class CRBDiagTimer : public CRBDiagBlock {
public:
    enum { FunctionStart, FunctionStop, FunctionExpired, NoFunction = 0xffff };

    class Impl : public CRBDiagAsyncSection, public CASWDLTimerListener {
    public:
        Impl(CRBDiagBlockFactory *factory, CRBDiagTimer *timer);
        virtual ~Impl();
        virtual void timerExpired();

        int stop() __asm__("FUN_093acd00");
        int start(CRBDiagExecInfo *execInfo, CDiagParameters *values) __asm__("FUN_093acd30");
        int expire(CRBDiagExecInfo *execInfo) __asm__("FUN_093acde8");
        int onDispatch(const CRBDiagInputRef &input, CDiagParameters **result) __asm__("FUN_093ace28");

    private:
        CRBDiagTimer *m_owner;
        int m_interval;
        int m_isExpiring;
        int m_isRunning;
        CHBTimer *m_timer;
    };

    CRBDiagTimer(CRBDiagBlockFactory *factory, const char *name, const char *processor);
    virtual const char *functionName(int function) const;
    virtual int functionId(const char *name) const;

private:
    Impl *m_impl;
};

#endif
