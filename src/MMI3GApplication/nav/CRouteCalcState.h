#ifndef CROUTECALCSTATE_H
#define CROUTECALCSTATE_H

#pragma interface

class CRouteCalcContext;

class CRouteCalcState {
public:
    enum Progress {
        STARTING = 0,
        RUNNING = 1,
        FINISHED = 2
    };

    void change(CRouteCalcContext &context, CRouteCalcState &next) __asm__("FUN_082e9a5c");

protected:
    int m_0[2];
    int m_progress;
};

class CRouteScoutIdleState : public CRouteCalcState {
public:
    void execute(CRouteCalcContext &context) __asm__("FUN_082f0c84");
};

class CRouteScoutState : public CRouteCalcState {
public:
    void execute(CRouteCalcContext &context) __asm__("FUN_082f0dfc");
};

class CRouteScoutNetState : public CRouteCalcState {
public:
    void execute(CRouteCalcContext &context) __asm__("FUN_082f0fc8");
};

class CRouteFullNetState : public CRouteCalcState {
public:
    void execute(CRouteCalcContext &context) __asm__("FUN_082f12ac");
};

class CRouteDetailNetState : public CRouteCalcState {
public:
    void execute(CRouteCalcContext &context) __asm__("FUN_082f1450");
};

#endif
