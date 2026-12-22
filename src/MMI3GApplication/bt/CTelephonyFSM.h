#ifndef CTELEPHONYFSM_H
#define CTELEPHONYFSM_H

#pragma interface
#include "CHBString.h"

class CHBEventHandler {
public:
    CHBEventHandler();
    virtual ~CHBEventHandler();
    virtual void vf08();
    virtual void vf0c();

private:
    int m_4[3];
};

class CHBTimer {
public:
    CHBTimer(CHBEventHandler *owner);

private:
    int m_0[4];
};

struct CHBTimerEvent {
    int m_0[5];
    int m_timer;
};

class CTelephonyFSMContext;

class CTelephonyFSMTriggers {
public:
    CTelephonyFSMTriggers();
    virtual void vf00();
    void initialize() __asm__("FUN_09221a94");

private:
    int m_4[3];
};

class CPhoneLockState {
public:
    CPhoneLockState();

private:
    int m_0[8];
};

class CTelephonyFSM : public CHBEventHandler, public CTelephonyFSMTriggers {
public:
    CTelephonyFSM(CTelephonyFSMContext *context);
    void processEvent(const CHBTimerEvent &event) __asm__("FUN_092284fc");
    void onTimerNoLockStateTimeout() __asm__("FUN_09225980");
    void onTimerNoDeviceHardwareStatusTimeout() __asm__("FUN_09225854");
    void onTimerNoPINRetryCounterTimeout() __asm__("FUN_09225728");
    void onTimerTemperatureOutOfRangeRestart() __asm__("FUN_09223370");
    void onTimerNotifySIMRemoved() __asm__("FUN_09223220");
    void onTimerNoNADRestart() __asm__("FUN_092255e0");
    void onTimerForceAttachedNotFunc() __asm__("FUN_09225498");
    void onTimerNoNADPowerStatusUpdate() __asm__("FUN_0922536c");
    void onTimerNetworkIdentifierTimeout() __asm__("FUN_092230d8");
    void onTimerResetTimeout() __asm__("FUN_09225240");
    void onTimerPersistencyRetryTimer() __asm__("FUN_092282cc");

private:
    CTelephonyFSMContext *m_context;
    int m_history[60];
    int m_state;
    int m_inAction;
    CHBTimer m_noLockStateTimeout;
    int m_noLockStateTimeoutMs;
    CHBTimer m_noDeviceHardwareStatusTimeout;
    int m_noDeviceHardwareStatusTimeoutMs;
    CHBTimer m_noPINRetryCounterTimeout;
    int m_noPINRetryCounterTimeoutMs;
    CHBTimer m_temperatureOutOfRangeRestart;
    int m_temperatureOutOfRangeRestartMs;
    CHBTimer m_notifySIMRemoved;
    int m_notifySIMRemovedMs;
    CHBTimer m_noNADRestart;
    int m_noNADRestartMs;
    CHBTimer m_forceAttachedNotFunc;
    int m_forceAttachedNotFuncMs;
    CHBTimer m_noNADPowerStatusUpdate;
    int m_noNADPowerStatusUpdateMs;
    CHBTimer m_networkIdentifierTimeout;
    int m_networkIdentifierTimeoutMs;
    CHBTimer m_resetTimeout;
    int m_resetTimeoutMs;
    CHBTimer m_persistencyRetryTimer;
    int m_persistencyRetryTimerMs;
    CPhoneLockState m_lockState;
    int m_536;
    int m_540;
    int m_544;
    int m_548;
    int m_552;
    int m_556[3];
    CHBString m_568;
    CHBString m_572;
    CHBString m_576;
    CHBString m_580;
    CHBString m_584;
    int m_588;
    int m_592;
    CHBString m_596;
};

#endif
