/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-cse-skip-blocks */
#pragma interface
#include "navTrace.h"

extern char grmTrace[] __asm__("d_09b0dac8");
extern char grmErrorTrace[] __asm__("d_09b0dad8");
extern const char s_transitionTo[] __asm__("s_0941d934");
extern const char s_startActive[] __asm__("s_0941d95c");

struct SGrmJobResult {
    void reset() __asm__("FUN_0820c302");

    int m_status;
    int m_error;
    int m_finished;
};

class CGrmDbmJob {
public:
    enum EState { Idle, Init, Running, Retry, Successful };
    enum { Pending = -2, StatusSuccessful = 4 };

    virtual ~CGrmDbmJob();
    virtual void release();
    virtual int initJob();
    virtual void startJob();
    virtual void finalCleanUp();
    virtual void finishJob();
    virtual void cancelJob();
    virtual void storeResult();

    void start() __asm__("FUN_0820c640");
    void cancel() __asm__("FUN_0820c4b0");
    void check() __asm__("FUN_0820c524");

protected:
    int isActive() const __asm__("FUN_0820c3a8");
    int isRetryPossible() const __asm__("FUN_0820c3c8");
    const char *stateName(int state) const __asm__("FUN_0820c420");
    void transitionTo(int state) __asm__("FUN_0820c458");
    void setJobReturnStatus(int status, int error) __asm__("FUN_0820c688");
    void setJobType(int type) __asm__("FUN_0820c714");
    static void jobCallback(int status, int error, void *job) __asm__("FUN_0820c6cc");

    int m_state;
    const char *m_name;
    SGrmJobResult m_result;
    int m_canceled;
    int m_28;
    int m_waiting;
};

void CGrmDbmJob::transitionTo(int state)
{
    navTrace(grmTrace, s_transitionTo, m_name, stateName(m_state), stateName(state));
    m_state = state;
}

void CGrmDbmJob::start()
{
    if (!isActive()) {
        m_canceled = 0;
        transitionTo(Init);
    } else {
        navTrace(grmErrorTrace, s_startActive);
    }
}

void CGrmDbmJob::cancel()
{
    if (!m_canceled) {
        switch (m_state) {
        case Successful:
            transitionTo(Idle);
            break;
        case Running:
            cancelJob();
            break;
        case Retry:
            finalCleanUp();
            transitionTo(Idle);
            break;
        case Init:
            finalCleanUp();
            transitionTo(Idle);
            break;
        }
        m_canceled = 1;
    }
}

void CGrmDbmJob::check()
{
    switch (m_state) {
    case Init:
        if (initJob()) {
            m_result.reset();
            startJob();
            transitionTo(Running);
        } else if (!m_waiting) {
            finalCleanUp();
            transitionTo(Idle);
        }
        break;
    case Running:
        if (m_result.m_finished) {
            if (m_result.m_status == StatusSuccessful) {
                storeResult();
                finishJob();
                if (!m_canceled)
                    transitionTo(Successful);
                else
                    transitionTo(Idle);
            } else {
                if (!m_canceled)
                    transitionTo(Retry);
                else
                    transitionTo(Idle);
            }
            finalCleanUp();
        }
        break;
    case Retry:
        if (isRetryPossible()) {
            transitionTo(Init);
        } else {
            finalCleanUp();
            transitionTo(Idle);
        }
        break;
    }
}

class CGrmDbmListJob : public CGrmDbmJob {
protected:
    char m_list[88];
    int m_128;
};

class CGrmDbmJobWriteDestination : public CGrmDbmListJob {
public:
    void startJob() __asm__("FUN_08209c38");
};

class CGrmDbmJobReadDestination : public CGrmDbmListJob {
public:
    void startJob() __asm__("FUN_0820b7ac");
};

int writeDestination(void *list, void (*callback)(int, int, void *), void *job) __asm__("FUN_08ebd328");
int readDestination(void *list, void (*callback)(int, int, void *), void *job) __asm__("FUN_08ebd258");

void CGrmDbmJobWriteDestination::startJob()
{
    setJobType(2);
    int result = writeDestination(m_list, jobCallback, this);
    if (result == Pending)
        setJobReturnStatus(2, -1);
    else if (result < 0)
        setJobReturnStatus(5, -1);
}

void CGrmDbmJobReadDestination::startJob()
{
    setJobType(1);
    int result = readDestination(m_list, jobCallback, this);
    if (result == Pending)
        setJobReturnStatus(2, -1);
    else if (result < 0)
        setJobReturnStatus(5, -1);
}
