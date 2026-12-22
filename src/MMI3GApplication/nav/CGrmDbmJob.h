#ifndef CGRMDBMJOB_H
#define CGRMDBMJOB_H

#pragma interface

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

#endif
