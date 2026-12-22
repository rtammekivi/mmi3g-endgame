#ifndef CGMMEDEVCTRL_H
#define CGMMEDEVCTRL_H

#pragma interface

#include "CGMmeDBImpl.h"
#include "CGMmeGlobalEventWorker.h"
#include "CGMmeGlobalImpl.h"
#include "CGMmeGlobalOnOffFSM.h"
#include "CGMmeRipImpl.h"
#include "CMmeAudioSource.h"
#include "CMmeDatabaseConnection.h"

class CHBDeviceController {
public:
    CHBDeviceController();
    virtual ~CHBDeviceController();

private:
    int m_4[4];
};

class CHBTimerReceiver {
public:
    CHBTimerReceiver();
    virtual ~CHBTimerReceiver();
    virtual void onTimer();

private:
    int m_4[3];
};

class CMmeReconnectTimer {
public:
    CMmeReconnectTimer(CHBTimerReceiver *receiver);
    ~CMmeReconnectTimer();
    void start(int milliseconds, int isSingleShot) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");

private:
    int m_0[4];
};

class CGMmeOnOffIf {
public:
    CGMmeOnOffIf(CGMmeDevCtrl *devCtrl);
    virtual ~CGMmeOnOffIf();
    void changeState(const int &newState) __asm__("FUN_083d5d68");

private:
    int m_4[26];
    CGMmeDevCtrl *m_devCtrl;
};

enum EMmeReadyState {
    READYSTATE_NOT_CONNECTED,
    READYSTATE_INITIALIZING,
    READYSTATE_OPERATIONAL,
    READYSTATE_LIMITED,
    READYSTATE_SHUTDOWN,
    READYSTATE_OFF,
    READYSTATE_DBERROR,
    READYSTATE_READY_FOR_RESTART,
    READYSTATE_MME_DEAD
};

class CGMmeDevCtrl : public CHBDeviceController,
                     public CGMmeGlobalOnOffActions,
                     public CMmeEventReceiver,
                     public CMediaCopyStatusReceiver,
                     public CHBTimerReceiver {
public:
    CGMmeDevCtrl(CMmeConfig *config);
    virtual ~CGMmeDevCtrl();
    virtual void onEvent(const CMmeEventMessage &message) __asm__("FUN_083d332c");
    virtual void onCopyStatus(const CMediaCopyStatusMessage &message) __asm__("FUN_083d2d7c");
    virtual void onTimer() __asm__("FUN_083d391c");
    virtual void restart() __asm__("FUN_083d4120");
    virtual void shutdownAndRestart(const int &isRestart) __asm__("FUN_083d3160");
    virtual void enterNotConnected() __asm__("FUN_083d3ee0");
    virtual void leaveNotConnected() __asm__("FUN_083d31f0");
    virtual void resetReadyState() __asm__("FUN_083d320c");
    virtual void enterInitializing() __asm__("FUN_083d38fc");
    virtual void enterOperational() __asm__("FUN_083d3240");
    virtual void enterDead() __asm__("FUN_083d3780");
    virtual void enterShutdown() __asm__("FUN_083d4464");
    virtual void enterOff() __asm__("FUN_083d373c");
    virtual void enterDatabaseError() __asm__("FUN_083d32dc");
    virtual void enterReadyForRestart() __asm__("FUN_083d36ec");
    virtual void enterDisconnect() __asm__("FUN_083d32b0");

    void onDatabaseState(int isConnected, int isRestart) __asm__("FUN_083d2f10");
    void onHddState() __asm__("FUN_083d2f4c");
    void setAudioState(int state) __asm__("FUN_083d2fcc");
    int pollingState() __asm__("FUN_083d30a8");
    void stopPolling() __asm__("FUN_083d2ff0");
    void restartDeviceDetection() __asm__("FUN_083d310c");
    void requestState(const int &state) __asm__("FUN_083d3304");
    int startPolling() __asm__("FUN_083d4214");

    CMmeConfig *config() const { return m_config; }
    int state() const { return m_state; }
    CGMmeDmsNotifier &notifier() { return m_database; }
    CMmeEventReceiver &receiver() { return *this; }
    CHBJobQueue &jobs() { return m_jobs; }
    CHBJobQueue &abortJobs() { return m_abortJobs; }

private:
    void initialize() __asm__("FUN_083d3d9c");
    void deinitialize(int leaveEventWorker) __asm__("FUN_083d35d0");
    void connect() __asm__("FUN_083d3804");
    void disconnect(int leaveEventWorker) __asm__("FUN_083d34dc");
    void setConnected(int isConnected) __asm__("FUN_083d3480");
    short startEventWorker(const CHBString &path, const char *name) __asm__("FUN_083d3d74");
    short startPollingWorker(const CHBString &path, const char *name) __asm__("FUN_083d41ec");

    CMmeConfig *m_config;
    CMmeApi m_api;
    CGMmeGlobalImpl m_global;
    CGMmeRipImpl m_rip;
    CGMmeDBImpl m_databaseImpl;
    CMmeDatabaseConnection m_database;
    CMmeHddClient m_hdd;
    CMmeAudioSource *m_audioSource;
    unsigned short m_pollingWorker;
    unsigned short m_eventWorker;
    CHBJobQueue m_jobs;
    CHBJobQueue m_abortJobs;
    int m_state;
    int m_isInitialized;
    CMmeReconnectTimer m_timer;
    CGMmeOnOffIf m_onOffIf;
    CGMmeGlobalOnOffFSM m_fsm;
};

const char *readyStateName(int state) __asm__("FUN_08f75968");
int cancelThread(unsigned short id) __asm__("FUN_080836a4");

#endif
