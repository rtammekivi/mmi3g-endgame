#ifndef CPONOFFFSM_H
#define CPONOFFFSM_H

#pragma interface

#include "CHBTrace.h"
#include "CHBString.h"

class CHBTimer;

class CHBTimerEvent {
public:
    int m_0[5];
    const CHBTimer *timer;
};

class CFSMEvent {
public:
    int m_0[5];
    unsigned id;
};

class CHBTimerClient {
public:
    CHBTimerClient();
    virtual ~CHBTimerClient();
    virtual void processEvent(const CHBTimerEvent &event);
    int m_4[3];
};

class CFSMEventClient {
public:
    CFSMEventClient();
    virtual ~CFSMEventClient();
    virtual void processEvent(const CFSMEvent &event);
    void attach() __asm__("FUN_088ebca8");
    int m_4[3];
};

class CHBTimer {
public:
    CHBTimer(CHBTimerClient *client);
    ~CHBTimer();
    int operator==(const CHBTimer &timer) const __asm__("FUN_080949b0");
    int m_0;
    int m_4;
    void stop() __asm__("FUN_08094a38");
    void start(int ms, int singleShot) __asm__("FUN_08094afc");
    int m_nextFireTime;
    int m_active;
};

class COnOffActions {
public:
    virtual void a0();
    virtual void a1();
    virtual void requestOff();
    virtual void restartFromShutdown(const int &transport);
    virtual void requestReset();
    virtual void doStartup();
    virtual void doInteraction();
    virtual void doShutdown();
    virtual void doIocShutdown();
    virtual void powerOn();
    virtual void stopTimer();
    virtual void a11();
    virtual void prepareShutdownEvent(const int &mode, const int &event);
    virtual void prepareSpecialModeEvent(const int &nextMode, const int &resetMode);
    virtual void prepareInteractionEvent(const int &event);
    virtual void prepareCritVoltageEvent();
    virtual void doBiosCtrl();
    virtual void requestPowerDownDelay();
    virtual void doTransportMode();
    virtual void doSleepScreen();
    virtual void enterOff1();
    virtual void doLeaveCritVolOff2StdBy();
    virtual void doCriticalVoltageLeave(const int &mode);
    virtual void requestCriticalShutdown();
    virtual void restartFromCriticalShutdown();
    virtual void doDiagnoseMode();
    virtual void doDownloadMode();
    virtual void startPowerDownDelay();
    virtual void leavePowerDownDelay(const int &event);
    virtual void doStandbyNoMost();
    virtual void doRestartMost();
    virtual void handleTelephonyOn(const int &state);
    virtual void handleTelephonyOff(const int &state);
    virtual void errorPersistenceTimeout();
    virtual void generateInteractionEvent(const int &event);
    virtual void checkShutdown(const int &event);
    virtual void restartOff2Standby();
    virtual void enterDiagnoseMode(const int &mode);
    virtual void enterTransportMode(const int &mode);
    virtual void exitTransportMode();
    virtual void startFinalShutdown();
    virtual void finishFinalShutdown();
    virtual void finishDiagnoseMode();
    virtual void requestTransportMode();
    virtual void generateShutdownEvent();
    virtual void resumePowerDownDelay();
    virtual void setPersistencyStatus(const int &status);
    virtual void finishPowerDownDelay();
    virtual void switchDisplayMode(const int &mode);
    virtual void initShutdown();
    virtual void initSpecialMode();
    virtual void initInteraction();
    virtual void doShutdownLeave(const int &mode);
};

class CPOnOffFSM : public CHBTimerClient, public CFSMEventClient {
public:
    enum State {
        POnOff,
        Startup,
        StartupStandby,
        HmiInteraction,
        InteractionInit,
        InteractionOn,
        InteractionSleepScreen,
        InteractionStandby,
        Shutdown,
        ShutdownInit,
        ShutdownOff,
        ShutdownPersistenceShutdown,
        ShutdownPersistenceReset,
        ShutdownReset,
        ShutdownPowerDownDelay,
        ShutdownCriticalOff,
        ShutdownPersistenceCritical,
        ShutdownFinalOff,
        ShutdownCriticalVoltageStandby,
        ShutdownOffCritical,
        SpecialModes,
        SpecialModeSwdl,
        SpecialModeDiag,
        SpecialModeBiosCtrl,
        SpecialModeInit,
        SpecialModeTransport,
        IocShutdown,
        IocShutdownInit,
        IocShutdownPersistenceShutdown,
        IocShutdownOff,
        IocShutdownFinalOff,
        IocShutdownReset,
        IocShutdownPersistenceReset,
        NoState
    };

    CPOnOffFSM(COnOffActions *actions);
    virtual ~CPOnOffFSM();
    virtual void processEvent(const CHBTimerEvent &event) __asm__("FUN_088ecdb4");
    virtual void processEvent(const CFSMEvent &event) __asm__("FUN_088ee37c");

    void onTimerPersistenceTimeOut() __asm__("FUN_088eca98");
    void onTimerFinalShutdownTimeOut() __asm__("FUN_088ec1c4");
    void systemStateChange(const int &state) __asm__("FUN_088ee40c");
    void onEventShutdown() __asm__("FUN_088edbac");
    void onEventSpecialMode() __asm__("FUN_088ed6c0");
    void onEventInterAction() __asm__("FUN_088ed3d0");
    void onEvent3() __asm__("FUN_088ec0d4");
    void onEventBEM() __asm__("FUN_088ed0b8");
    void onEventTimer() __asm__("FUN_088ecec4");

    int isInState(int state) __asm__("FUN_088ebce0");
    void exitState(int state) __asm__("FUN_088ebd1c");
    void enterState(int state) __asm__("FUN_088ec6b0");
    void resetInitial(int state) __asm__("FUN_088ec678");
    void transition(int parent, int from, int to) __asm__("FUN_088eca04");

    COnOffActions *m_actions;
    int m_initial[NoState + 1];
    int m_state;
    int m_busy;
    CHBTimer m_persistenceTimer;
    int m_persistenceTimeOut;
    CHBTimer m_finalShutdownTimer;
    int m_finalShutdownTimeOut;
    int m_shutdownEvent;
    int m_specialModeEvent;
    int m_interActionEvent;
    int m_event3;
    int m_systemEvent;
    int m_resetMode;
    int m_diagnoseFromTransport;
    int m_transportFromDiagnose;
    int m_storePersistence;
    int m_criticalShutdownInProgress;
    int m_qCriticalIsPending;
    int m_criticalVoltageOffIsPending;
    int m_criticalVoltageStandbyIsPending;
    int m_criticalTemperatureIsPending;
    int m_shutdownRequestIsPending;
    int m_diagnosisIsActive;
    int m_rbDiagnosisIsActive;
    int m_swdlIsActive;
    int m_cdlIsActive;
    int m_phoneActivity;
    int m_powerDownDelayIsEnabled;
    int m_304;
    int m_shutdownInProgress;
    int m_currentPersistencyStatus;
    int m_mostLockIsStable;
    int m_standbyNoMostIsEnabled;
};

#endif
