/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-cse-skip-blocks */
#pragma interface
#include "navTrace.h"

extern char grmTrace[] __asm__("d_09b0dac8");
extern char grmErrorTrace[] __asm__("d_09b0dad8");
extern const char s_transitionTo[] __asm__("s_0941d100");
extern const char s_dbmFailed[] __asm__("s_0941d138");
extern const char s_scoutFailed[] __asm__("s_0941d174");
extern const char s_corridorFailed[] __asm__("s_0941d1b0");
extern const char s_previousMissing[] __asm__("s_0941d1f0");
extern const char s_cancelPrevious[] __asm__("s_0941d22c");
extern const char s_alreadyFinished[] __asm__("s_0941d260");
extern const char s_waitingForPrevious[] __asm__("s_0941d298");
extern const char s_waitingForDbm[] __asm__("s_0941d2ec");
extern const char s_waitingForScout[] __asm__("s_0941d334");
extern const char s_waitingForCorridor[] __asm__("s_0941d37c");
extern const char s_waitingForCancel[] __asm__("s_0941d3cc");

class CGrmJob {
public:
    virtual ~CGrmJob();
    virtual void release();

    int isActive() const __asm__("FUN_0820c3a8");
    int isFinished() const __asm__("FUN_0820c3e0");
    int getStatus() const __asm__("FUN_0820c3f4");
    void start() __asm__("FUN_0820c640");
    void cancel() __asm__("FUN_0820c4b0");
    void check() __asm__("FUN_0820c524");
};

class CGrmRouteCalculate {
public:
    void setResult(int status) __asm__("FUN_0820a20e");
    int isActive() const __asm__("FUN_0820a2b8");
    int isFinished() const __asm__("FUN_0820a2dc");
    void cancel() __asm__("FUN_0820a3ec");
    void start() __asm__("FUN_0820a5ac");
    void check() __asm__("FUN_0820a5e4");
};

class CGrmPrepareMemCalcRoute;

class CPreviousReference {
public:
    void set(CGrmPrepareMemCalcRoute *previous) __asm__("FUN_081fd4cc");
    int isEmpty() const __asm__("FUN_081fd5c8");
    CGrmPrepareMemCalcRoute *get() const __asm__("FUN_081fd5dc");

private:
    CGrmPrepareMemCalcRoute *m_previous;
};

class CGrmPrepareMemCalcRoute {
public:
    void check() __asm__("FUN_0820aca0");
    void cancel() __asm__("FUN_0820aea0");
    void start() __asm__("FUN_0820afc4");
    int isActive() const __asm__("FUN_0820abd8");

private:
    enum EState { Idle, WaitForPrevious, WaitForDbm, WaitForScout, WaitForCorridor, WaitForCancel, Finished };

    const char *stateName(int state) const __asm__("FUN_0820ac14");
    void transitionTo(int state) __asm__("FUN_0820ac4c");

    int m_0;
    CGrmJob *m_dbmJob;
    CGrmRouteCalculate *m_scoutJob;
    CGrmJob *m_corridorJob;
    CPreviousReference m_previous;
    unsigned m_state;
    int m_canceled;
};

void CGrmPrepareMemCalcRoute::transitionTo(int state)
{
    navTrace(grmTrace, s_transitionTo, this, stateName(m_state), stateName(state));
    m_state = state;
}

static inline int isStepNeeded(unsigned previousState, unsigned state, unsigned steps)
{
    return previousState != state && steps <= 4;
}

void CGrmPrepareMemCalcRoute::check()
{
    unsigned short steps = 0;
    unsigned previousState;
    do {
        previousState = m_state;
        steps++;
        switch (previousState) {
        case WaitForPrevious:
            if (m_previous.isEmpty()) {
                if (!m_canceled) {
                    m_dbmJob->start();
                    transitionTo(WaitForDbm);
                } else {
                    transitionTo(WaitForCancel);
                }
            } else if (m_previous.get()->isActive()) {
                m_previous.get()->check();
            } else {
                m_previous.set(0);
            }
            break;
        case WaitForDbm:
            if (m_dbmJob->isActive()) {
                m_dbmJob->check();
                if (m_dbmJob->isFinished()) {
                    m_scoutJob->setResult(m_dbmJob->getStatus());
                    m_scoutJob->start();
                    transitionTo(WaitForScout);
                }
            } else {
                navTrace(grmErrorTrace, s_dbmFailed);
                transitionTo(WaitForCancel);
            }
            break;
        case WaitForScout:
            if (m_scoutJob->isActive()) {
                m_scoutJob->check();
                if (m_scoutJob->isFinished()) {
                    m_corridorJob->start();
                    transitionTo(WaitForCorridor);
                }
            } else {
                navTrace(grmErrorTrace, s_scoutFailed);
                transitionTo(WaitForCancel);
            }
            break;
        case WaitForCorridor:
            if (m_corridorJob->isActive()) {
                m_corridorJob->check();
                if (m_corridorJob->isFinished()) {
                    m_dbmJob->release();
                    transitionTo(Finished);
                }
            } else {
                navTrace(grmErrorTrace, s_corridorFailed);
                transitionTo(WaitForCancel);
            }
            break;
        case WaitForCancel:
            m_dbmJob->release();
            transitionTo(Idle);
            break;
        }
    } while (isStepNeeded(previousState, m_state, steps));
}

void CGrmPrepareMemCalcRoute::cancel()
{
    if (!m_canceled) {
        m_canceled = 1;
        switch (m_state) {
        case WaitForPrevious:
            if (m_previous.isEmpty()) {
                navTrace(grmErrorTrace, s_previousMissing);
            } else {
                navTrace(grmErrorTrace, s_cancelPrevious);
                m_previous.get()->cancel();
            }
            break;
        case WaitForDbm:
            if (m_dbmJob->isActive())
                m_dbmJob->cancel();
            else
                transitionTo(WaitForCancel);
            break;
        case WaitForScout:
            if (m_scoutJob->isActive())
                m_scoutJob->cancel();
            else
                transitionTo(WaitForCancel);
            break;
        case WaitForCorridor:
            if (m_corridorJob->isActive())
                m_corridorJob->cancel();
            else
                transitionTo(WaitForCancel);
            break;
        case Finished:
            navTrace(grmErrorTrace, s_alreadyFinished);
            break;
        }
        check();
    }
}

void CGrmPrepareMemCalcRoute::start()
{
    m_canceled = 0;
    switch (m_state) {
    case Idle:
    case Finished:
        transitionTo(WaitForPrevious);
        check();
        break;
    case WaitForPrevious:
        navTrace(grmErrorTrace, s_waitingForPrevious);
        break;
    case WaitForDbm:
        navTrace(grmErrorTrace, s_waitingForDbm);
        break;
    case WaitForScout:
        navTrace(grmErrorTrace, s_waitingForScout);
        break;
    case WaitForCorridor:
        navTrace(grmErrorTrace, s_waitingForCorridor);
        break;
    case WaitForCancel:
        navTrace(grmErrorTrace, s_waitingForCancel);
        break;
    }
}
