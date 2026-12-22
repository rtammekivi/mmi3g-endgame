/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN16SCallBarringListC1Ev=0x08735b30 _ZN16SCallBarringListD1Ev=0x08732aa0 _ZN12SCallBarringC1Ev=0x0907c05c _ZN16SCallForwardListC1Ev=0x08735a4c _ZN16SCallForwardListD1Ev=0x087328e8 _ZN12SCallForwardC1Ev=0x0907bd8c _ZN18STelephonyProviderC1ERKS_=0x087368c8 _ZN18STelephonyProviderD1Ev=0x087368e8 _ZN23STelephonyRegisterStateC1ERKS_=0x08736bb4 _ZN23STelephonyRegisterStateD1Ev=0x08736bd4 */
#include "CHBString.h"
#include "CHBTrace.h"
#include "CBthsHmiCtrlClass.h"

struct CConsoleCommand;
struct CConsoleArg;
void getArgString(const CConsoleCommand *command, const CConsoleArg *arg, CHBString *out) __asm__("FUN_0807c09c");
void getArgInt(const CConsoleCommand *command, const CConsoleArg *arg, int *out) __asm__("FUN_0807c07c");

extern const CHBTraceInfo enterPinTrace __asm__("d_09d068e8");
extern const CHBTraceInfo pinActivationTrace __asm__("d_09d06888");
extern const CHBTraceInfo requestCallForwardTrace __asm__("d_09d06870");
extern const CHBTraceInfo networkProviderTrace __asm__("d_09d068c4");
extern const CHBTraceInfo phoneStatusTrace __asm__("d_09d06894");
extern const CConsoleCommand enterPinCommand __asm__("d_09d0668c");
extern const CConsoleArg enterPinCode __asm__("d_09d064b4");
extern const CConsoleCommand pinActivationCommand __asm__("d_09d06590");
extern const CConsoleArg pinActivationMode __asm__("d_09d06474");
extern const CConsoleArg pinActivationCode __asm__("d_09d06464");
extern const CConsoleCommand callForwardCommand __asm__("d_09d06558");
extern const CConsoleArg callForwardMode __asm__("d_09d06454");
extern const CConsoleArg callForwardCondition __asm__("d_09d06444");
extern const CConsoleArg callForwardNumber __asm__("d_09d06434");
extern const CConsoleArg callForwardClass __asm__("d_09d06424");
extern const CConsoleArg callForwardNumberType __asm__("d_09d06414");
extern const CConsoleArg callForwardTime __asm__("d_09d06404");
extern CTelStub *telephonyStub __asm__("d_09a5045c");
extern const char msgEnterPin[] __asm__("s_096f8f88");
extern const char msgNoDevCtrl[] __asm__("s_096f8fb4");
extern const char msgAsNoPhoneAvailable[] __asm__("s_096f9108");
extern const char msgAsPhoneDetached[] __asm__("s_096f9138");
extern const char msgAsPhoneAttachedPowerStatusUnknown[] __asm__("s_096f9164");
extern const char msgAsPhonePowerOff[] __asm__("s_096f91a4");
extern const char msgAsPowerOnLockStatusUnknown[] __asm__("s_096f91d0");
extern const char msgAsPhoneLocked[] __asm__("s_096f9208");
extern const char msgAsPhoneNoLock[] __asm__("s_096f9230");
extern const char msgActivationNotAvailable[] __asm__("s_096f9258");
extern const char msgPsUnknown[] __asm__("s_096f927c");
extern const char msgPsOff[] __asm__("s_096f92a0");
extern const char msgPsSwitchingOff[] __asm__("s_096f92c0");
extern const char msgPsSwitchingOn[] __asm__("s_096f92ec");
extern const char msgPsOn[] __asm__("s_096f9314");
extern const char msgPowerNotAvailable[] __asm__("s_096f9334");
extern const char msgLsUnknown[] __asm__("s_096f9358");
extern const char msgLsUnlockingPhoneInProgress[] __asm__("s_096f937c");
extern const char msgLsNoLock[] __asm__("s_096f93b4");
extern const char msgLsPinRequired[] __asm__("s_096f93d8");
extern const char msgLsPin2Required[] __asm__("s_096f9400");
extern const char msgLsPukRequired[] __asm__("s_096f9428");
extern const char msgLsPinInvalidNewPinRequired[] __asm__("s_096f9450");
extern const char msgLsPuk2Required[] __asm__("s_096f9488");
extern const char msgLsPin2InvalidNewPin2Required[] __asm__("s_096f94b0");
extern const char msgLsPukBlocked[] __asm__("s_096f94ec");
extern const char msgLsPuk2Blocked[] __asm__("s_096f9514");
extern const char msgLsKeypadLocked[] __asm__("s_096f953c");
extern const char msgLsLockcodeRequired[] __asm__("s_096f9564");
extern const char msgLsSeccoRequired[] __asm__("s_096f9590");
extern const char msgLsSeccoBlocked[] __asm__("s_096f95bc");
extern const char msgLsSimNotAvailable[] __asm__("s_096f95e4");
extern const char msgLockNotAvailable[] __asm__("s_096f9610");
extern const char msgLisUnknown[] __asm__("s_096f9634");
extern const char msgLisLineFree[] __asm__("s_096f9654");
extern const char msgLisNoLine[] __asm__("s_096f9674");
extern const char msgLisConnectedLineBusy[] __asm__("s_096f9694");
extern const char msgLisSystemBusy[] __asm__("s_096f96c0");
extern const char msgLineNotAvailable[] __asm__("s_096f96e4");
extern const char msgRsUnknown[] __asm__("s_096f9704");
extern const char msgRsRegistered[] __asm__("s_096f9724");
extern const char msgRsRegisteredAndRoaming[] __asm__("s_096f9748");
extern const char msgRsNotRegisteredAndSearching[] __asm__("s_096f9778");
extern const char msgRsNotRegisteredAndNotSearching[] __asm__("s_096f97b0");
extern const char msgRsRegistrationDenied[] __asm__("s_096f97ec");
extern const char msgRegisterNotAvailable[] __asm__("s_096f9818");
extern const char msgTeldNoPhone[] __asm__("s_096f983c");
extern const char msgTeldInternalSim[] __asm__("s_096f985c");
extern const char msgTeldSimapBths1[] __asm__("s_096f9880");
extern const char msgTeldSimapBths2[] __asm__("s_096f98a0");
extern const char msgTeldExternalSimap[] __asm__("s_096f98c0");
extern const char msgTeldHfp[] __asm__("s_096f98e4");
extern const char msgTeldInProgress[] __asm__("s_096f98fc");
extern const char msgPhonetypeNotAvailable[] __asm__("s_096f991c");
extern const char msgProviderName[] __asm__("s_096fa0bc");
extern const char msgProviderId[] __asm__("s_096fa0e0");
extern const char msgRegmodeManual[] __asm__("s_096fa100");
extern const char msgRegmodeAutomatic[] __asm__("s_096fa14c");
extern const char msgRegmodeUnknown[] __asm__("s_096fa19c");
extern const char msgRegisterstateUnknown[] __asm__("s_096fa1d4");
extern const char msgRegisterstateRegistered[] __asm__("s_096fa228");
extern const char msgRegisterstateRoaming[] __asm__("s_096fa280");
extern const char msgRegisterstateSearching[] __asm__("s_096fa2d4");
extern const char msgRegisterstateNotSearching[] __asm__("s_096fa328");
extern const char msgRegisterstateDenied[] __asm__("s_096fa380");
extern const char msgRegisterStateUnknownValue[] __asm__("s_096fa3d4");
extern const char msgPINActivation[] __asm__("s_096fa40c");
extern const char msgWrongMode[] __asm__("s_096fa450");
extern const char msgRequestCallForward[] __asm__("s_096fa49c");

enum { TRACE_DEBUG = 64 };

int enterPIN() __asm__("FUN_08984894");
int enterPIN()
{
    CHBTrace trace(&enterPinTrace);
    CHBString pin;
    getArgString(&enterPinCommand, &enterPinCode, &pin);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(msgEnterPin, pin.c_str());
    if (!telephonyStub->enterCode(0, pin, CHBString((const char *)0))) {
        trace.error(msgNoDevCtrl);
        return 0;
    }
    return 1;
}

int PINActivation() __asm__("FUN_089857c0");
int PINActivation()
{
    CHBTrace trace(&pinActivationTrace);
    int mode;
    getArgInt(&pinActivationCommand, &pinActivationMode, &mode);
    CHBString code;
    getArgString(&pinActivationCommand, &pinActivationCode, &code);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(msgPINActivation, mode, code.c_str());
    SCallBarringList list;
    SCallBarring entry;
    switch (mode) {
    case 0:
        entry.m_mode = 0;
        break;
    case 1:
        entry.m_mode = 1;
        break;
    default:
        trace.error(msgWrongMode);
        break;
    }
    entry.m_service = 0xff;
    entry.m_facility = 10;
    entry.m_password = code;
    list.append(entry);
    telephonyStub->callBarring(list);
    return 0;
}

int requestCallForward() __asm__("FUN_089858f0");
int requestCallForward()
{
    CHBTrace trace(&requestCallForwardTrace);
    int mode;
    int condition;
    CHBString number;
    int serviceClass;
    int numberType;
    int time;
    getArgInt(&callForwardCommand, &callForwardMode, &mode);
    getArgInt(&callForwardCommand, &callForwardCondition, &condition);
    getArgInt(&callForwardCommand, &callForwardClass, &serviceClass);
    getArgInt(&callForwardCommand, &callForwardNumberType, &numberType);
    getArgInt(&callForwardCommand, &callForwardTime, &time);
    getArgString(&callForwardCommand, &callForwardNumber, &number);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(msgRequestCallForward, mode, condition, number.c_str(), serviceClass, numberType, time);
    SCallForwardList list;
    SCallForward entry;
    entry.m_active = mode;
    entry.m_condition = condition;
    entry.m_number = number;
    entry.m_service = serviceClass;
    entry.m_numberType = numberType;
    entry.m_time = time;
    list.append(entry);
    telephonyStub->callForward(list);
    return 0;
}

enum { DATA_NOT_AVAILABLE, DATA_INVALID, DATA_OK };

struct STelephonyRegisterState {
    STelephonyRegisterState(const STelephonyRegisterState &other);
    ~STelephonyRegisterState();
    int m_state;
    int m_4[3];
};

struct STelephonyProvider {
    STelephonyProvider(const STelephonyProvider &other);
    ~STelephonyProvider();
    CHBString m_name;
    CHBString m_id;
    int m_mode;
};

class CPhoneDeviceProxy {
public:
    const int &activationStatus() const { return m_activationStatus; }
    const int &powerState() const { return m_powerState; }
    const int &lockState() const { return m_lockState; }
    const int &registerStatus() const { return m_registerStatus; }
    const int &lineStatus() const { return m_lineStatus; }

    char m_0[120];
    int m_activationStatus;
    char m_124[4];
    int m_powerState;
    int m_lockState;
    int m_registerStatus;
    int m_lineStatus;
    char m_144[428];
    int m_activationStatusState;
    int m_powerStateState;
    int m_lockStateState;
    int m_registerStatusState;
    char m_588[4];
    int m_lineStatusState;
};

class CPhoneDeviceClient {
public:
    const CPhoneDeviceProxy &data() const { return *m_data; }

private:
    char m_0[20];
    CPhoneDeviceProxy *m_data;
    int m_18;
};

class CPhoneTypeProxy {
public:
    const int &phoneType() const { return m_phoneType; }

    char m_0[100];
    int m_phoneType;
    char m_104[28];
    int m_phoneTypeState;
};

class CTelephonyProxy {
public:

    char m_0[148];
    STelephonyRegisterState m_registerState;
    STelephonyProvider m_networkProvider;
    char m_176[844];
    CPhoneDeviceClient m_nadClient;
    char m_1048[8];
    CPhoneDeviceClient *m_phoneClient;
    char m_1060[432];
    CPhoneTypeProxy *m_phoneTypeProxy;
};

class CTelephonyPresCtrlDebug {
public:
    void traceNetworkProvider() __asm__("FUN_08985528");
    void tracePhoneStatus() __asm__("FUN_08984b10");

private:
    char m_0[56];
    CTelephonyProxy *m_proxy;
};

void CTelephonyPresCtrlDebug::traceNetworkProvider()
{
    CHBTrace trace(&networkProviderTrace);
    STelephonyProvider provider(m_proxy->m_networkProvider);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(msgProviderName, provider.m_name.c_str());
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(msgProviderId, provider.m_id.c_str());
    switch (provider.m_mode) {
    case 0:
        trace.info(msgRegmodeManual);
        break;
    case 1:
        trace.info(msgRegmodeAutomatic);
        break;
    default:
        trace.info(msgRegmodeUnknown);
        break;
    }
    STelephonyRegisterState state(m_proxy->m_registerState);
    switch (state.m_state) {
    case 0:
        trace.info(msgRegisterstateUnknown);
        break;
    case 1:
        trace.info(msgRegisterstateRegistered);
        break;
    case 2:
        trace.info(msgRegisterstateRoaming);
        break;
    case 3:
        trace.info(msgRegisterstateSearching);
        break;
    case 4:
        trace.info(msgRegisterstateNotSearching);
        break;
    case 5:
        trace.info(msgRegisterstateDenied);
        break;
    default:
        trace.info(msgRegisterStateUnknownValue);
        break;
    }
}

void CTelephonyPresCtrlDebug::tracePhoneStatus()
{
    CHBTrace trace(&phoneStatusTrace);
    if (m_proxy->m_phoneClient->data().m_activationStatusState == DATA_OK) {
        switch (m_proxy->m_phoneClient->data().activationStatus()) {
        case 0:
            trace.info(msgAsNoPhoneAvailable);
            break;
        case 1:
            trace.info(msgAsPhoneDetached);
            break;
        case 2:
            trace.info(msgAsPhoneAttachedPowerStatusUnknown);
            break;
        case 3:
            trace.info(msgAsPhonePowerOff);
            break;
        case 4:
            trace.info(msgAsPowerOnLockStatusUnknown);
            break;
        case 5:
            trace.info(msgAsPhoneLocked);
            break;
        case 6:
            trace.info(msgAsPhoneNoLock);
            break;
        }
    } else {
        trace.info(msgActivationNotAvailable);
    }
    const CPhoneDeviceProxy &nad = m_proxy->m_nadClient.data();
    const int &power = nad.powerState();
    if (nad.m_powerStateState == DATA_OK) {
        switch (power) {
        case 0:
            trace.info(msgPsUnknown);
            break;
        case 1:
            trace.info(msgPsOff);
            break;
        case 2:
            trace.info(msgPsSwitchingOff);
            break;
        case 3:
            trace.info(msgPsSwitchingOn);
            break;
        case 4:
            trace.info(msgPsOn);
            break;
        }
    } else {
        trace.info(msgPowerNotAvailable);
    }
    const CPhoneDeviceProxy &nadLock = m_proxy->m_nadClient.data();
    const int &lock = nadLock.lockState();
    if (nadLock.m_lockStateState == DATA_OK) {
        switch (lock) {
        case 0:
            trace.info(msgLsUnknown);
            break;
        case 1:
            trace.info(msgLsUnlockingPhoneInProgress);
            break;
        case 2:
            trace.info(msgLsNoLock);
            break;
        case 3:
            trace.info(msgLsPinRequired);
            break;
        case 4:
            trace.info(msgLsPin2Required);
            break;
        case 5:
            trace.info(msgLsPukRequired);
            break;
        case 6:
            trace.info(msgLsPinInvalidNewPinRequired);
            break;
        case 7:
            trace.info(msgLsPuk2Required);
            break;
        case 8:
            trace.info(msgLsPin2InvalidNewPin2Required);
            break;
        case 9:
            trace.info(msgLsPukBlocked);
            break;
        case 10:
            trace.info(msgLsPuk2Blocked);
            break;
        case 11:
            trace.info(msgLsKeypadLocked);
            break;
        case 12:
            trace.info(msgLsLockcodeRequired);
            break;
        case 13:
            trace.info(msgLsSeccoRequired);
            break;
        case 14:
            trace.info(msgLsSeccoBlocked);
            break;
        case 15:
            trace.info(msgLsSimNotAvailable);
            break;
        }
    } else {
        trace.info(msgLockNotAvailable);
    }
    const CPhoneDeviceProxy &phone = m_proxy->m_phoneClient->data();
    const int &line = phone.lineStatus();
    if (phone.m_lineStatusState == DATA_OK) {
        switch (line) {
        case 0:
            trace.info(msgLisUnknown);
            break;
        case 1:
            trace.info(msgLisLineFree);
            break;
        case 2:
            trace.info(msgLisNoLine);
            break;
        case 3:
            trace.info(msgLisConnectedLineBusy);
            break;
        case 4:
            trace.info(msgLisSystemBusy);
            break;
        }
    } else {
        trace.info(msgLineNotAvailable);
    }
    const CPhoneDeviceProxy &network = m_proxy->m_phoneClient->data();
    const int &registration = network.registerStatus();
    if (network.m_registerStatusState == DATA_OK) {
        switch (registration) {
        case 0:
            trace.info(msgRsUnknown);
            break;
        case 1:
            trace.info(msgRsRegistered);
            break;
        case 2:
            trace.info(msgRsRegisteredAndRoaming);
            break;
        case 3:
            trace.info(msgRsNotRegisteredAndSearching);
            break;
        case 4:
            trace.info(msgRsNotRegisteredAndNotSearching);
            break;
        case 5:
            trace.info(msgRsRegistrationDenied);
            break;
        }
    } else {
        trace.info(msgRegisterNotAvailable);
    }
    const CPhoneTypeProxy &typeProxy = *m_proxy->m_phoneTypeProxy;
    int state = typeProxy.m_phoneTypeState;
    const int &type = typeProxy.phoneType();
    if (state == DATA_OK) {
        switch (type) {
        case 0:
            trace.info(msgTeldNoPhone);
            break;
        case 1:
            trace.info(msgTeldInternalSim);
            break;
        case 2:
            trace.info(msgTeldSimapBths1);
            break;
        case 3:
            trace.info(msgTeldSimapBths2);
            break;
        case 4:
            trace.info(msgTeldExternalSimap);
            break;
        case 5:
            trace.info(msgTeldHfp);
            break;
        case 6:
            trace.info(msgTeldInProgress);
            break;
        case 7:
            trace.info(msgPhonetypeNotAvailable);
            break;
        }
    } else {
        trace.info(msgPhonetypeNotAvailable);
    }
}
