#ifndef CTELEPHONYACTIONHANDLERIMPL_H
#define CTELEPHONYACTIONHANDLERIMPL_H

#include "CTelephonyPhone.h"

enum TelActivationState {
    ACTIVATIONSTATE_INIT = 0,
    ACTIVATIONSTATE_EMERGENCY_CALL = 3,
    ACTIVATIONSTATE_POWER_OFF = 4,
    ACTIVATIONSTATE_PHONE_ON = 5,
    ACTIVATIONSTATE_POWER_OFF_HIGHTEMP = 6
};

enum TelAttachState {
    AS_NO_PHONE_AVAILABLE = 0,
    AS_PHONE_DETACHED = 1,
    AS_PHONE_ATTACHED_POWER_STATUS_UNKNOWN = 2,
    AS_PHONE_POWER_OFF = 3,
    AS_POWER_ON_LOCK_STATUS_UNKNOWN = 4,
    AS_PHONE_LOCKED = 5,
    AS_PHONE_NO_LOCK = 6
};

enum TelLockCodeType {
    TLC_UNDEF = 0,
    TLC_PIN = 1,
    TLC_PIN2 = 2,
    TLC_PUK = 3,
    TLC_PUK2 = 4,
    TLC_LOCKCODE = 5,
    TLC_KEYPAD_LOCKCODE = 6,
    TLC_BARRING_PASSWORD = 7,
    TLC_SIM = 8
};

enum TelPowerState {
    POWER_UNKNOWN = 0,
    POWER_OFF = 1,
    POWER_OFF_HIGHTEMP = 2,
    POWER_SWITCHING = 3,
    POWER_ON = 4
};

enum TelValidity {
    VALIDITY_NOT_AVAILABLE = 1,
    VALIDITY_VALID = 2
};

enum TelPhoneEvent {
    EVENT_NO_PHONE = 3,
    EVENT_NAD_NOT_FUNCTIONAL = 5,
    EVENT_POWER_OFF = 8,
    EVENT_CODE_REQUIRED = 12,
    EVENT_DEVICE_CONNECTED = 13,
    EVENT_PHONE_ATTACHED = 20,
    EVENT_LOCK_STATE_VALID = 21,
    EVENT_DEVICE_CHANGED = 23,
    EVENT_NAD_DEACTIVATED = 24,
    EVENT_NAD_POWER_NOT_ON = 25,
    EVENT_NAD_POWER_ON = 26,
    EVENT_POWER_STATE_UNKNOWN = 29,
    EVENT_POWER_STATE_SWITCHING = 30,
    EVENT_POWER_STATE_ON = 31,
    EVENT_POWER_STATE_HIGHTEMP = 32,
    EVENT_POWER_STATE_OFF = 33
};

enum {
    ENGINEERING_NAMESPACE = 0,
    ENGINEERING_PHONE_POWER = 0x20627
};

class CTelephonyActionHandlerImpl {
public:
    virtual ~CTelephonyActionHandlerImpl();
    void reset_FSM() __asm__("FUN_08998af8");
    void connect_device() __asm__("FUN_08998b4c");
    void set_AS_INIT() __asm__("FUN_08998d0c");
    void set_AS_PHONE_ON() __asm__("FUN_08998e3c");
    void set_AS_POWER_OFF() __asm__("FUN_08998eec");
    void set_AS_POWER_OFF_HIGHTEMP() __asm__("FUN_08998fc8");
    void register_ActiveConnection() __asm__("FUN_08999174");
    void deregister_ActiveConnection() __asm__("FUN_089991fc");
    void check_telDevice() __asm__("FUN_08999288");
    void check_phoneSystemPowerStatus() __asm__("FUN_08999324");
    void check_teldeviceActivationstate() __asm__("FUN_08999474");
    void request_codeRetryCounter() __asm__("FUN_0899957c");
    void check_lockState() __asm__("FUN_089995fc");
    void check_nadStatus() __asm__("FUN_08999768");
    void enterPINAutomatically() __asm__("FUN_0899981c");
    void setNADResetToTrue() __asm__("FUN_08999a5c");
    void prepareHWInformation() __asm__("FUN_08999aa0");
    void setLockState() __asm__("FUN_08999b4c");
    void sendResultSwitchPhonePower(const int &result, const int &status) __asm__("FUN_08999cc8");
    void switchPhonePower(const int &on) __asm__("FUN_08999d78");
    void notifyExternalLockStateTimeout() __asm__("FUN_08999e9c");
    void setDefaultNetworkIdentifiers() __asm__("FUN_0899a098");
    void sendNetworkIdentifiersUpdate() __asm__("FUN_0899a194");
    void sendFinalNetworkIdentifiersUpdate() __asm__("FUN_0899a324");
    void dialEmergencyCall() __asm__("FUN_0899a4e4");
    void check_currentPowerState() __asm__("FUN_0899a5d4");
    void checkNadPowerOn() __asm__("FUN_08999ffc");

private:
    int m_4;
    CTelephonyPhone *m_phone;
};

extern const CHBString emptyCallString __asm__("d_09a6b4c0");

#endif
