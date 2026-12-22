#ifndef CPDIAGDVDTEST_H
#define CPDIAGDVDTEST_H

#pragma interface
#include "CDiagDVDTestExecuteJob.h"

struct CJobID {
    CJobID() : m_id(0), m_job(0) {}
    CJobID(const CJobID &other) : m_id(other.m_id), m_job(other.m_job) {}
    CJobID &operator=(const CJobID &other)
    {
        m_id = other.m_id;
        m_job = other.m_job;
        return *this;
    }

    int m_id;
    void *m_job;
};

class CJobThread {
public:
    CJobID add(CDiagDVDTestExecuteJob *job) __asm__("FUN_08305dac");
    int cancel(const CJobID &id) __asm__("FUN_08c77aac");
    int start() __asm__("FUN_08c7795c");
};

class CWatchdogTimer {
public:
    void start(int milliseconds, int repeat) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");
    int isActive() const { return m_active != 0; }

private:
    int m_data[3];
    int m_active;
};

struct CTestResultEvent {
    int m_data[5];
    CDVDTestResult m_result;
};

struct CTestTimeoutEvent {
    int m_data[5];
    int m_timeout;
};

struct CTestProgressEvent {
    const unsigned short &getProgress() const { return m_progress; }

    int m_data[5];
    unsigned short m_progress;
};

struct CTestDataRateEvent {
    int m_data[5];
    int m_dataRate;
};

class CDiagDVDTestStub {
public:
    virtual ~CDiagDVDTestStub();
    virtual void slot2();
    virtual void slot3();
    virtual void updateProgress(unsigned short progress);
    virtual void updateMinRate(int rate);
    virtual void updateMaxRate(int rate);
    virtual void updateAverageRate(int rate);
    virtual void updateDefectBlocks(unsigned short count);
    virtual void updateCountBlocks(unsigned short count);
    virtual void updateCurrentDataRate(int rate);
    virtual void updateStatus(unsigned short status);
    virtual void slot12();
    virtual void slot13();
    virtual void responseTest(const int &result);
    virtual void responseStopped();

private:
    int m_data[41];
};

class CDiagDVDTestConsumer {
public:
    virtual ~CDiagDVDTestConsumer();

private:
    int m_data[4];
};

class CTestResultHandler {
public:
    virtual ~CTestResultHandler();
    void enable() __asm__("FUN_085e0758");
    void disable() __asm__("FUN_085e0ad0");

private:
    int m_data[3];
};

class CTestTimeoutHandler {
public:
    virtual ~CTestTimeoutHandler();
    void enable() __asm__("FUN_085e0774");
    void disable() __asm__("FUN_085e0ab4");

private:
    int m_data[3];
};

class CTestProgressHandler {
public:
    virtual ~CTestProgressHandler();
    void enable() __asm__("FUN_085e0790");
    void disable() __asm__("FUN_085e0a98");

private:
    int m_data[3];
};

class CTestDataRateHandler {
public:
    virtual ~CTestDataRateHandler();
    void enable() __asm__("FUN_085e07ac");
    void disable() __asm__("FUN_085e0aec");

private:
    int m_data[3];
};

class CDiagDVDTestTimerListener {
public:
    virtual ~CDiagDVDTestTimerListener();

private:
    int m_data[3];
};

class CPDiagDVDTest : public CDiagDVDTestStub,
                      public CDiagDVDTestConsumer,
                      public CTestResultHandler,
                      public CTestTimeoutHandler,
                      public CTestProgressHandler,
                      public CTestDataRateHandler,
                      public CDiagDVDTestTimerListener {
public:
    void startDVDTest(const unsigned short &mode) __asm__("FUN_085e07c8");
    void abortDVDTest(int reason) __asm__("FUN_085e0958");
    void stopDVDTest() __asm__("FUN_085e09f4");
    void processResult(const CTestResultEvent &event) __asm__("FUN_085e0b18");
    void processTimeout(const CTestTimeoutEvent &event) __asm__("FUN_085e0ccc");
    void processProgress(const CTestProgressEvent &event) __asm__("FUN_085e0d80");
    void processDataRate(const CTestDataRateEvent &event) __asm__("FUN_085e0e00");

private:
    CJobID m_job;
    CJobThread *m_thread;
    CWatchdogTimer *m_timer;
    int m_timeout;
};

#endif
