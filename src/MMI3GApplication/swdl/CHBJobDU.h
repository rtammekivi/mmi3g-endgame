#ifndef CHBJOBDU_H
#define CHBJOBDU_H

#include "CHBIpcBase.h"
#include "CHBSWDLJobBase.h"

#pragma interface

class CTimerListener {
public:
    CTimerListener();
    ~CTimerListener();
    virtual void vf00();
    virtual void vf04();
    virtual void timerExpired();

private:
    int m_4[3];
};

class CHBTimer {
public:
    CHBTimer(CTimerListener *listener);
    ~CHBTimer();
    void start(int interval, int count) __asm__("FUN_08094afc");

    int isRunning() const { return m_running != 0; }

private:
    int m_0[3];
    int m_running;
};

class CHBMutex {
public:
    CHBMutex(int recursive, int locked);
    ~CHBMutex();

private:
    int m_0[4];
};

class CHBMutexLock {
public:
    CHBMutexLock(CHBMutex *mutex);
    ~CHBMutexLock();

private:
    int m_0[2];
};

class CHBJobDU : public CHBIpcBase, public CHBSWDLJobBase, public CTimerListener {
public:
    CHBJobDU(CHBSWDLDataObject *dataObject, unsigned short blockId);
    virtual ~CHBJobDU();
    void operator delete(void *object) __asm__("FUN_0807e414");
    void pauseJob() __asm__("FUN_08f9ec3c");
    void continueJob() __asm__("FUN_08f9f2b4");
    virtual void handleMessage(CHBIpcMessage &message) __asm__("FUN_08f9f34c");
    virtual void execute() __asm__("FUN_08f9eed0");
    virtual void deactivate();
    virtual void init() __asm__("FUN_08f9eb28");
    virtual void timerExpired();

private:
    void sendTransferExit() __asm__("FUN_08f9ecc0");
    void sendRequestDownload() __asm__("FUN_08f9eda4");
    void sendTransferData(int next) __asm__("FUN_08f9f030");

    unsigned short m_360;
    unsigned short m_362;
    unsigned short m_364;
    unsigned short m_maxBlockSize;
    char m_368[5];
    char m_373[5];
    unsigned short m_blockCounter;
    unsigned short m_blockId;
    int m_paused;
    int m_transferPending;
    int m_392;
    CHBTimer m_timer;
    CHBMutex m_mutex;
};

#endif
