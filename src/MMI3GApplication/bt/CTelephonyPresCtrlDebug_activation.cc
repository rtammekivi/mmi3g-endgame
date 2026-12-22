/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN16SActivationStateC1ERKS_=0x087366f8 _ZN16SActivationStateD1Ev=0x08736718 _ZN18STelephonyProviderC1ERKS_=0x087368c8 _ZN18STelephonyProviderD1Ev=0x087368e8 _ZN23STelephonyRegisterStateC1ERKS_=0x08736bb4 _ZN23STelephonyRegisterStateD1Ev=0x08736bd4 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo activationStateTrace __asm__("d_09d068dc");
extern const char msgActivationstateInit[] __asm__("s_096f9a44");
extern const char msgActivationstateNotAttached[] __asm__("s_096f9a9c");
extern const char msgActivationstateSwitchingOff[] __asm__("s_096f9afc");
extern const char msgActivationstateSwitchingOn[] __asm__("s_096f9b5c");
extern const char msgActivationstatePowerOff[] __asm__("s_096f9bbc");
extern const char msgActivationstatePhoneOn[] __asm__("s_096f9c18");
extern const char msgActivationstatePowerOffHightemp[] __asm__("s_096f9c74");
extern const char msgActivationstateAttachedNotReady[] __asm__("s_096f9cdc");
extern const char msgActivationstateOffNoSwitchOn[] __asm__("s_096f9d44");
extern const char msgActivationstateAttachedNotFunc[] __asm__("s_096f9da8");
extern const char msgActivationStateUnknown[] __asm__("s_096f9e0c");
extern const char msgTelmInternalSim[] __asm__("s_096f9e50");
extern const char msgTelmSimapBths[] __asm__("s_096f9e9c");
extern const char msgTelmExternalSimap[] __asm__("s_096f9ee4");
extern const char msgTelmHfp[] __asm__("s_096f9f30");
extern const char msgTelmNoSimAvailable[] __asm__("s_096f9f70");
extern const char msgFeatures[] __asm__("s_096f9fc0");
extern const char msgHfpVersion[] __asm__("s_096f9fec");
extern const char msgActivationStateInvalid[] __asm__("s_096fa020");
extern const char msgNadNotAvailable[] __asm__("s_096fa044");
extern const char msgNadReady[] __asm__("s_096fa070");
extern const char msgNadInvalid[] __asm__("s_096fa09c");

enum { TRACE_DEBUG = 64 };

enum { DATA_NOT_AVAILABLE, DATA_INVALID, DATA_OK };

struct SActivationState {
    SActivationState(const SActivationState &other);
    ~SActivationState();
    int m_activationState;
    int m_mode;
    unsigned char m_features;
    CHBString m_hfpVersion;
};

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
    bool isActivationStateValid() const { return m_activationStateState == DATA_OK; }
    SActivationState activationState() const { return m_activationState; }
    const int &nadState() const { return m_nadState; }
    const CPhoneDeviceClient &nadClient() const { return m_nadClient; }
    const CPhoneDeviceClient &phoneClient() const { return *m_phoneClient; }

    char m_0[108];
    SActivationState m_activationState;
    int m_nadState;
    char m_128[20];
    STelephonyRegisterState m_registerState;
    STelephonyProvider m_networkProvider;
    char m_176[252];
    int m_activationStateState;
    int m_nadStateState;
    char m_436[584];
    CPhoneDeviceClient m_nadClient;
    char m_1048[8];
    CPhoneDeviceClient *m_phoneClient;
    char m_1060[432];
    CPhoneTypeProxy *m_phoneTypeProxy;
};

class CTelephonyPresCtrlDebug {
public:
    void traceActivationState() __asm__("FUN_089852f4");

private:
    char m_0[56];
    CTelephonyProxy *m_proxy;
};

void CTelephonyPresCtrlDebug::traceActivationState()
{
    CHBTrace trace(&activationStateTrace);
    if (m_proxy->isActivationStateValid()) {
        SActivationState state(m_proxy->activationState());
        switch (state.m_activationState) {
        case 0:
            trace.info(msgActivationstateInit);
            break;
        case 1:
            trace.info(msgActivationstateNotAttached);
            break;
        case 2:
            trace.info(msgActivationstateSwitchingOff);
            break;
        case 3:
            trace.info(msgActivationstateSwitchingOn);
            break;
        case 4:
            trace.info(msgActivationstatePowerOff);
            break;
        case 5:
            trace.info(msgActivationstatePhoneOn);
            break;
        case 6:
            trace.info(msgActivationstatePowerOffHightemp);
            break;
        case 7:
            trace.info(msgActivationstateAttachedNotReady);
            break;
        case 8:
            trace.info(msgActivationstateOffNoSwitchOn);
            break;
        case 9:
            trace.info(msgActivationstateAttachedNotFunc);
            break;
        default:
            trace.warning(msgActivationStateUnknown);
            break;
        }
        switch (state.m_mode) {
        case 0:
            trace.info(msgTelmInternalSim);
            break;
        case 1:
            trace.info(msgTelmSimapBths);
            break;
        case 2:
            trace.info(msgTelmExternalSimap);
            break;
        case 3:
            trace.info(msgTelmHfp);
            break;
        case 4:
            trace.info(msgTelmNoSimAvailable);
            break;
        }
        trace.info(msgFeatures, state.m_features);
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(msgHfpVersion, state.m_hfpVersion.c_str());
    } else {
        trace.info(msgActivationStateInvalid);
    }
    if (m_proxy->m_nadStateState == DATA_OK) {
        switch (m_proxy->nadState()) {
        case 0:
            trace.info(msgNadNotAvailable);
            break;
        case 1:
            trace.info(msgNadReady);
            break;
        }
    } else {
        trace.info(msgNadInvalid);
    }
}

