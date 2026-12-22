/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
enum ActivationState {
    AS_NO_PHONE_AVAILABLE,
    AS_PHONE_DETACHED,
    AS_PHONE_ATTACHED_POWER_STATUS_UNKNOWN,
    AS_PHONE_POWER_OFF,
    AS_POWER_ON_LOCK_STATUS_UNKNOWN,
    AS_PHONE_LOCKED,
    AS_PHONE_NO_LOCK,
};

enum PhoneState {
    PHS_UNKNOWN,
    PHS_DETACHED,
    PHS_ATTACHED,
    PHS_NO_CRADLE,
};

enum PowerState {
    PS_UNKNOWN,
    PS_OFF,
    PS_SWITCHING_OFF,
    PS_SWITCHING_ON,
    PS_ON,
};

enum LockState {
    LS_UNKNOWN,
    LS_UNLOCKING_PHONE_IN_PROGRESS,
    LS_NO_LOCK,
    LS_PIN_REQUIRED,
    LS_PIN2_REQUIRED,
    LS_PUK_REQUIRED,
    LS_PIN_INVALID_NEW_PIN_REQUIRED,
    LS_PUK2_REQUIRED,
    LS_PIN2_INVALID_NEW_PIN2_REQUIRED,
    LS_PUK_BLOCKED,
    LS_PUK2_BLOCKED,
    LS_KEYPAD_LOCKED,
    LS_LOCKCODE_REQUIRED,
    LS_SECCO_REQUIRED,
    LS_SECCO_BLOCKED,
    LS_SIM_NOT_AVAILABLE,
};

enum RegistrationState {
    RS_UNKNOWN,
    RS_REGISTERED,
    RS_REGISTERED_AND_ROAMING,
    RS_NOT_REGISTERED_AND_SEARCHING,
    RS_NOT_REGISTERED_AND_NOT_SEARCHING,
    RS_REGISTRATION_DENIED,
};

enum MultiPartyCallState {
    MPCS_IDLE,
    MPCS_1_RINGING,
    MPCS_1_ACTIVE,
    MPCS_1_DIALLING,
    MPCS_1_DISCONNECTING,
    MPCS_1_ON_HOLD,
    MPCS_1_ACTIVE_1_RINGING,
    MPCS_1_ON_HOLD_1_RINGING,
    MPCS_1_ACTIVE_1_ON_HOLD,
    MPCS_1_ON_HOLD_1_DIALLING,
    MPCS_1_ACTIVE_1_ON_HOLD_1_RINGING,
    MPCS_1_ACTIVE_1_ON_HOLD_1_DISCONNECTING,
    MPCS_1_ON_HOLD_1_DISCONNECTING,
    MPCS_1_ACTIVE_1_DISCONNECTING,
    MPCS_1_CONFERENCE,
    MPCS_1_CONFERENCE_1_RINGING,
    MPCS_1_CONFERENCE_1_DISCONNECTING,
    MPCS_1_CONFERENCE_1_ON_HOLD,
    MPCS_1_CONFERENCE_1_ON_HOLD_1_RINGING,
    MPCS_1_CONFERENCE_1_ON_HOLD_1_DISCONNECTING,
    MPCS_1_CONFERENCE_ON_HOLD,
    MPCS_1_CONFERENCE_ON_HOLD_1_RINGING,
    MPCS_1_CONFERENCE_ON_HOLD_1_ACTIVE,
    MPCS_1_CONFERENCE_ON_HOLD_1_DIALLING,
    MPCS_1_CONFERENCE_ON_HOLD_1_ACTIVE_1_RINGING,
    MPCS_1_CONFERENCE_ON_HOLD_1_ACTIVE_1_DISCONNECTING,
    MPCS_1_CONFERENCE_ON_HOLD_1_DISCONNECTING,
};

enum LineState {
    LIS_UNKNOWN,
    LIS_LINE_FREE,
    LIS_NO_LINE,
    LIS_CONNECTED_LINE_BUSY,
    LIS_SYSTEM_BUSY,
};

enum GeneralResult {
    GR_SUCCESSFUL,
    GR_PHONE_FAILURE,
    GR_SIM_FAILURE,
    GR_CODE_MISSING,
    GR_CODE_WRONG,
    GR_NETWORK_ERROR,
    GR_OPERATION_NOT_POSSIBLE,
    GR_LINE_BUSY,
    GR_UNKNOWN_ERROR,
};

extern const char telephonyTypesSource[] __asm__("s_09935660");
extern const char unexpectedValue[] __asm__("s_09935674");
extern const char invalidName[] __asm__("s_0993568c");
extern const char asNoPhoneAvailable[] __asm__("s_099355b4");
extern const char asPhoneDetached[] __asm__("s_099355cc");
extern const char asPhoneAttachedPowerStatusUnknown[] __asm__("s_099355e0");
extern const char asPhonePowerOff[] __asm__("s_09935608");
extern const char asPowerOnLockStatusUnknown[] __asm__("s_0993561c");
extern const char asPhoneLocked[] __asm__("s_0993563c");
extern const char asPhoneNoLock[] __asm__("s_0993564c");
extern const char phsUnknown[] __asm__("s_09935698");
extern const char phsDetached[] __asm__("s_099356a4");
extern const char phsAttached[] __asm__("s_099356b4");
extern const char phsNoCradle[] __asm__("s_099356c4");
extern const char psUnknown[] __asm__("s_099356d4");
extern const char psOff[] __asm__("s_099356e0");
extern const char psSwitchingOff[] __asm__("s_099356e8");
extern const char psSwitchingOn[] __asm__("s_099356fc");
extern const char psOn[] __asm__("s_0993570c");
extern const char lsUnknown[] __asm__("s_09935714");
extern const char lsUnlockingPhoneInProgress[] __asm__("s_09935720");
extern const char lsNoLock[] __asm__("s_09935740");
extern const char lsPinRequired[] __asm__("s_0993574c");
extern const char lsPin2Required[] __asm__("s_0993575c");
extern const char lsPukRequired[] __asm__("s_09935770");
extern const char lsPinInvalidNewPinRequired[] __asm__("s_09935780");
extern const char lsPuk2Required[] __asm__("s_099357a0");
extern const char lsPin2InvalidNewPin2Required[] __asm__("s_099357b4");
extern const char lsPukBlocked[] __asm__("s_099357d8");
extern const char lsPuk2Blocked[] __asm__("s_099357e8");
extern const char lsKeypadLocked[] __asm__("s_099357f8");
extern const char lsLockcodeRequired[] __asm__("s_0993580c");
extern const char lsSeccoRequired[] __asm__("s_09935824");
extern const char lsSeccoBlocked[] __asm__("s_09935838");
extern const char lsSimNotAvailable[] __asm__("s_0993584c");
extern const char rsUnknown[] __asm__("s_09935864");
extern const char rsRegistered[] __asm__("s_09935870");
extern const char rsRegisteredAndRoaming[] __asm__("s_09935880");
extern const char rsNotRegisteredAndSearching[] __asm__("s_0993589c");
extern const char rsNotRegisteredAndNotSearching[] __asm__("s_099358bc");
extern const char rsRegistrationDenied[] __asm__("s_099358e0");
extern const char mpcsIdle[] __asm__("s_09935998");
extern const char mpcs1Ringing[] __asm__("s_099359a4");
extern const char mpcs1Active[] __asm__("s_099359b4");
extern const char mpcs1Dialling[] __asm__("s_099359c4");
extern const char mpcs1Disconnecting[] __asm__("s_099359d4");
extern const char mpcs1OnHold[] __asm__("s_099359ec");
extern const char mpcs1Active1Ringing[] __asm__("s_099359fc");
extern const char mpcs1OnHold1Ringing[] __asm__("s_09935a14");
extern const char mpcs1Active1OnHold[] __asm__("s_09935a30");
extern const char mpcs1OnHold1Dialling[] __asm__("s_09935a48");
extern const char mpcs1Active1OnHold1Ringing[] __asm__("s_09935a64");
extern const char mpcs1Active1OnHold1Disconnecting[] __asm__("s_09935a88");
extern const char mpcs1OnHold1Disconnecting[] __asm__("s_09935ab0");
extern const char mpcs1Active1Disconnecting[] __asm__("s_09935ad0");
extern const char mpcs1Conference[] __asm__("s_09935af0");
extern const char mpcs1Conference1Ringing[] __asm__("s_09935b04");
extern const char mpcs1Conference1Disconnecting[] __asm__("s_09935b20");
extern const char mpcs1Conference1OnHold[] __asm__("s_09935b44");
extern const char mpcs1Conference1OnHold1Ringing[] __asm__("s_09935b60");
extern const char mpcs1Conference1OnHold1Disconnecting[] __asm__("s_09935b88");
extern const char mpcs1ConferenceOnHold[] __asm__("s_09935bb4");
extern const char mpcs1ConferenceOnHold1Ringing[] __asm__("s_09935bd0");
extern const char mpcs1ConferenceOnHold1Active[] __asm__("s_09935bf4");
extern const char mpcs1ConferenceOnHold1Dialling[] __asm__("s_09935c18");
extern const char mpcs1ConferenceOnHold1Active1Ringing[] __asm__("s_09935c40");
extern const char mpcs1ConferenceOnHold1Active1Disconnecting[] __asm__("s_09935c70");
extern const char mpcs1ConferenceOnHold1Disconnecting[] __asm__("s_09935ca4");
extern const char lisUnknown[] __asm__("s_09935cd0");
extern const char lisLineFree[] __asm__("s_09935cdc");
extern const char lisNoLine[] __asm__("s_09935cec");
extern const char lisConnectedLineBusy[] __asm__("s_09935cf8");
extern const char lisSystemBusy[] __asm__("s_09935d10");
extern const char grSuccessful[] __asm__("s_09935d20");
extern const char grPhoneFailure[] __asm__("s_09935d30");
extern const char grSimFailure[] __asm__("s_09935d44");
extern const char grCodeMissing[] __asm__("s_09935d54");
extern const char grCodeWrong[] __asm__("s_09935d64");
extern const char grNetworkError[] __asm__("s_09935d74");
extern const char grOperationNotPossible[] __asm__("s_09935d88");
extern const char grLineBusy[] __asm__("s_09935da4");
extern const char grUnknownError[] __asm__("s_09935db4");

void hbFatal(int line, const char *file, const char *text) __asm__("FUN_0807eea8");
const char *activationStateName(ActivationState state) __asm__("FUN_08f7d534");
const char *phoneStateName(PhoneState state) __asm__("FUN_08f7d5e8");
const char *powerStateName(PowerState state) __asm__("FUN_08f7d678");
const char *lockStateName(LockState state) __asm__("FUN_08f7d714");
const char *registrationStateName(RegistrationState state) __asm__("FUN_08f7d82c");
const char *multiPartyCallStateName(MultiPartyCallState state) __asm__("FUN_08f7d948");
const char *lineStateName(LineState state) __asm__("FUN_08f7dae0");
const char *generalResultName(GeneralResult state) __asm__("FUN_08f7db80");

const char *activationStateName(ActivationState state)
{
    switch (state) {
    case AS_NO_PHONE_AVAILABLE:
        return asNoPhoneAvailable;
    case AS_PHONE_DETACHED:
        return asPhoneDetached;
    case AS_PHONE_ATTACHED_POWER_STATUS_UNKNOWN:
        return asPhoneAttachedPowerStatusUnknown;
    case AS_PHONE_POWER_OFF:
        return asPhonePowerOff;
    case AS_POWER_ON_LOCK_STATUS_UNKNOWN:
        return asPowerOnLockStatusUnknown;
    case AS_PHONE_LOCKED:
        return asPhoneLocked;
    case AS_PHONE_NO_LOCK:
        return asPhoneNoLock;
    default:
        hbFatal(43, telephonyTypesSource, unexpectedValue);
        return invalidName;
    }
}

const char *phoneStateName(PhoneState state)
{
    switch (state) {
    case PHS_UNKNOWN:
        return phsUnknown;
    case PHS_DETACHED:
        return phsDetached;
    case PHS_ATTACHED:
        return phsAttached;
    case PHS_NO_CRADLE:
        return phsNoCradle;
    default:
        hbFatal(71, telephonyTypesSource, unexpectedValue);
        return invalidName;
    }
}

const char *powerStateName(PowerState state)
{
    switch (state) {
    case PS_UNKNOWN:
        return psUnknown;
    case PS_OFF:
        return psOff;
    case PS_SWITCHING_OFF:
        return psSwitchingOff;
    case PS_SWITCHING_ON:
        return psSwitchingOn;
    case PS_ON:
        return psOn;
    default:
        hbFatal(101, telephonyTypesSource, unexpectedValue);
        return invalidName;
    }
}

const char *lockStateName(LockState state)
{
    switch (state) {
    case LS_UNKNOWN:
        return lsUnknown;
    case LS_UNLOCKING_PHONE_IN_PROGRESS:
        return lsUnlockingPhoneInProgress;
    case LS_NO_LOCK:
        return lsNoLock;
    case LS_PIN_REQUIRED:
        return lsPinRequired;
    case LS_PIN2_REQUIRED:
        return lsPin2Required;
    case LS_PUK_REQUIRED:
        return lsPukRequired;
    case LS_PIN_INVALID_NEW_PIN_REQUIRED:
        return lsPinInvalidNewPinRequired;
    case LS_PUK2_REQUIRED:
        return lsPuk2Required;
    case LS_PIN2_INVALID_NEW_PIN2_REQUIRED:
        return lsPin2InvalidNewPin2Required;
    case LS_PUK_BLOCKED:
        return lsPukBlocked;
    case LS_PUK2_BLOCKED:
        return lsPuk2Blocked;
    case LS_KEYPAD_LOCKED:
        return lsKeypadLocked;
    case LS_LOCKCODE_REQUIRED:
        return lsLockcodeRequired;
    case LS_SECCO_REQUIRED:
        return lsSeccoRequired;
    case LS_SECCO_BLOCKED:
        return lsSeccoBlocked;
    case LS_SIM_NOT_AVAILABLE:
        return lsSimNotAvailable;
    default:
        hbFatal(164, telephonyTypesSource, unexpectedValue);
        return invalidName;
    }
}

const char *registrationStateName(RegistrationState state)
{
    switch (state) {
    case RS_UNKNOWN:
        return rsUnknown;
    case RS_REGISTERED:
        return rsRegistered;
    case RS_REGISTERED_AND_ROAMING:
        return rsRegisteredAndRoaming;
    case RS_NOT_REGISTERED_AND_SEARCHING:
        return rsNotRegisteredAndSearching;
    case RS_NOT_REGISTERED_AND_NOT_SEARCHING:
        return rsNotRegisteredAndNotSearching;
    case RS_REGISTRATION_DENIED:
        return rsRegistrationDenied;
    default:
        hbFatal(197, telephonyTypesSource, unexpectedValue);
        return invalidName;
    }
}

const char *multiPartyCallStateName(MultiPartyCallState state)
{
    switch (state) {
    case MPCS_IDLE:
        return mpcsIdle;
    case MPCS_1_RINGING:
        return mpcs1Ringing;
    case MPCS_1_ACTIVE:
        return mpcs1Active;
    case MPCS_1_DIALLING:
        return mpcs1Dialling;
    case MPCS_1_DISCONNECTING:
        return mpcs1Disconnecting;
    case MPCS_1_ON_HOLD:
        return mpcs1OnHold;
    case MPCS_1_ACTIVE_1_RINGING:
        return mpcs1Active1Ringing;
    case MPCS_1_ON_HOLD_1_RINGING:
        return mpcs1OnHold1Ringing;
    case MPCS_1_ACTIVE_1_ON_HOLD:
        return mpcs1Active1OnHold;
    case MPCS_1_ON_HOLD_1_DIALLING:
        return mpcs1OnHold1Dialling;
    case MPCS_1_ACTIVE_1_ON_HOLD_1_RINGING:
        return mpcs1Active1OnHold1Ringing;
    case MPCS_1_ACTIVE_1_ON_HOLD_1_DISCONNECTING:
        return mpcs1Active1OnHold1Disconnecting;
    case MPCS_1_ON_HOLD_1_DISCONNECTING:
        return mpcs1OnHold1Disconnecting;
    case MPCS_1_ACTIVE_1_DISCONNECTING:
        return mpcs1Active1Disconnecting;
    case MPCS_1_CONFERENCE:
        return mpcs1Conference;
    case MPCS_1_CONFERENCE_1_RINGING:
        return mpcs1Conference1Ringing;
    case MPCS_1_CONFERENCE_1_DISCONNECTING:
        return mpcs1Conference1Disconnecting;
    case MPCS_1_CONFERENCE_1_ON_HOLD:
        return mpcs1Conference1OnHold;
    case MPCS_1_CONFERENCE_1_ON_HOLD_1_RINGING:
        return mpcs1Conference1OnHold1Ringing;
    case MPCS_1_CONFERENCE_1_ON_HOLD_1_DISCONNECTING:
        return mpcs1Conference1OnHold1Disconnecting;
    case MPCS_1_CONFERENCE_ON_HOLD:
        return mpcs1ConferenceOnHold;
    case MPCS_1_CONFERENCE_ON_HOLD_1_RINGING:
        return mpcs1ConferenceOnHold1Ringing;
    case MPCS_1_CONFERENCE_ON_HOLD_1_ACTIVE:
        return mpcs1ConferenceOnHold1Active;
    case MPCS_1_CONFERENCE_ON_HOLD_1_DIALLING:
        return mpcs1ConferenceOnHold1Dialling;
    case MPCS_1_CONFERENCE_ON_HOLD_1_ACTIVE_1_RINGING:
        return mpcs1ConferenceOnHold1Active1Ringing;
    case MPCS_1_CONFERENCE_ON_HOLD_1_ACTIVE_1_DISCONNECTING:
        return mpcs1ConferenceOnHold1Active1Disconnecting;
    case MPCS_1_CONFERENCE_ON_HOLD_1_DISCONNECTING:
        return mpcs1ConferenceOnHold1Disconnecting;
    default:
        hbFatal(357, telephonyTypesSource, unexpectedValue);
        return invalidName;
    }
}

const char *lineStateName(LineState state)
{
    switch (state) {
    case LIS_UNKNOWN:
        return lisUnknown;
    case LIS_LINE_FREE:
        return lisLineFree;
    case LIS_NO_LINE:
        return lisNoLine;
    case LIS_CONNECTED_LINE_BUSY:
        return lisConnectedLineBusy;
    case LIS_SYSTEM_BUSY:
        return lisSystemBusy;
    default:
        hbFatal(387, telephonyTypesSource, unexpectedValue);
        return invalidName;
    }
}

const char *generalResultName(GeneralResult state)
{
    switch (state) {
    case GR_SUCCESSFUL:
        return grSuccessful;
    case GR_PHONE_FAILURE:
        return grPhoneFailure;
    case GR_SIM_FAILURE:
        return grSimFailure;
    case GR_CODE_MISSING:
        return grCodeMissing;
    case GR_CODE_WRONG:
        return grCodeWrong;
    case GR_NETWORK_ERROR:
        return grNetworkError;
    case GR_OPERATION_NOT_POSSIBLE:
        return grOperationNotPossible;
    case GR_LINE_BUSY:
        return grLineBusy;
    case GR_UNKNOWN_ERROR:
        return grUnknownError;
    default:
        hbFatal(429, telephonyTypesSource, unexpectedValue);
        return invalidName;
    }
}
