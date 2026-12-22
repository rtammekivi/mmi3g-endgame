#ifndef CPDIAGSER_H
#define CPDIAGSER_H

#pragma interface
#include "CHBTrace.h"
#include "CHBString.h"

class CPDiagSerTimer {
public:
    CPDiagSerTimer(void *listener);
    ~CPDiagSerTimer();
    void *operator new(unsigned size) throw();
    void start(int ms, int once) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");

private:
    int m_0[4];
};

struct CWorkerThreadInfo {
    CWorkerThreadInfo();
    ~CWorkerThreadInfo();

    int m_file;
    CHBString m_device;
    CHBString m_text;
};

class CWorkerThreadListener {
public:
    void connect() __asm__("FUN_085e4f90");
    void disconnect() __asm__("FUN_085e4fec");

private:
    int m_0[13];
};

class CHBThread {
public:
    CHBThread();
    virtual ~CHBThread();
    virtual int execute();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void sendEvent();

private:
    int m_4[10];
};

class CReadThread : public CHBThread {
public:
    CReadThread(const CWorkerThreadInfo &info);
    virtual ~CReadThread();
    virtual int execute() __asm__("FUN_085e619c");

private:
    int m_file;
    CHBString m_expected;
    CHBString m_received;
    CHBString m_device;
};

class CPDiagSer {
public:
    virtual ~CPDiagSer();
    virtual void slot2();
    virtual void slot3();
    virtual void responseResult(const int &result);

    void requestStartTest() __asm__("FUN_085e59e8");
    void requestStopTest() __asm__("FUN_085e5008");
    int getIpodPid() __asm__("FUN_085e5344");

private:
    int m_4[28];
    int m_timerListener[4];
    CWorkerThreadListener m_listener;
    CPDiagSerTimer *m_timer;
    CHBString m_text;
    CHBString m_device;
    int m_file;
    unsigned short m_readThread;
    unsigned short m_writeThread;
    int m_answered;
    unsigned short m_ticks;
    int m_212;
    int m_receivedCount;
    int m_missedCount;
    unsigned short m_tries;
    void *m_sender;
    char *m_command;
};

#endif
