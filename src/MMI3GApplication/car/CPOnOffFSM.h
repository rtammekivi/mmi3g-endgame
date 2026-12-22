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
    int m_nextFireTime;
    int m_active;
};

class COnOffActions {
public:
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void prepareShutdown();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void shutdown(const int &reason, const int &event);
    virtual void enterSpecialMode(const int &mode, const int &resetMode);
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void a19();
    virtual void a20();
    virtual void a21();
    virtual void a22();
    virtual void a23();
    virtual void a24();
    virtual void a25();
    virtual void a26();
    virtual void a27();
    virtual void a28();
    virtual void a29();
    virtual void a30();
    virtual void a31();
    virtual void a32();
    virtual void persistenceTimeOut();
    virtual void enterInteraction(const int &event);
    virtual void a35();
    virtual void a36();
    virtual void enterDiagnosis(const int &mode);
    virtual void enterTransport(const int &mode);
    virtual void a39();
    virtual void a40();
    virtual void finalShutdown();
    virtual void a42();
    virtual void a43();
    virtual void leaveSpecialMode();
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
