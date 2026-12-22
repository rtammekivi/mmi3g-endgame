/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16SNetworkOperatorC1ERKS_=0x087368c8 _ZN16SNetworkOperatorD1Ev=0x087368e8 */
#include "CBthsHmiCtrlClass.h"

const char *enumText(const CEnumName *table, int value) __asm__("FUN_08825140");

static inline int isPinState(int powerState)
{
    return powerState == 4 || powerState == 6;
}

static inline int isOff(int activation)
{
    return activation == 1 || activation == 7;
}

extern const CEnumName telActivationStates[] __asm__("d_0965eca0");
extern const CEnumName telDevices[] __asm__("d_0965ed10");
extern const char textSimRemoved[] __asm__("s_0965b75c");
extern const char textSimInserted[] __asm__("s_0965b768");

extern const CHBTraceInfo traceOnActivationStateUpdate __asm__("d_09cfcdac");
extern const char msgOnActivationStateUpdate[] __asm__("s_0965b72c");
extern const char msgActivationDevice[] __asm__("s_0965b778");
extern const char msgActivationInconsistent[] __asm__("s_0965b7c4");
extern const char msgActivationPowerState[] __asm__("s_0965b804");

void CBthsHmiCtrl::onActivationStateUpdate(const int &activation, const int &state)
{
    CHBTrace trace(&traceOnActivationStateUpdate);
    trace.info(msgOnActivationStateUpdate, m_access.m_bthsId, enumText(telActivationStates, activation));
    if (isActive() && state == 2) {
        int powerState = 1;
        int pinRequired = 0;
        int deviceState = m_btStub.data().deviceTypeState();
        int device = m_btStub.data().deviceType();
        trace.info(msgActivationDevice, m_access.m_bthsId, enumText(telDevices, device),
                   m_phoneState.m_localSimState == 0 ? textSimRemoved : textSimInserted);
        if (deviceState == 2 && convertPowerState(activation, powerState)) {
            if (isPinState(powerState))
                pinRequired = 1;
            if (device != 0 && isOff(activation))
                powerState = 5;
            if (m_phoneState.m_inconsistent) {
                trace.warning(msgActivationInconsistent);
                powerState = 9;
            }
            trace.info(msgActivationPowerState);
            if (m_access.api())
                m_access.api()->eventPowerState(powerState, m_phoneState.m_simState, pinRequired);
        } else if (convertPowerState(activation, powerState)) {
            if (m_access.api())
                m_access.api()->eventPowerState(powerState, 0, 0);
        }
    }
}

extern const CHBTraceInfo traceOnGetPowerState __asm__("d_09cfce90");
extern const char msgOnGetPowerState[] __asm__("s_0965b974");
extern const char msgGetPowerStates[] __asm__("s_0965b99c");
extern const char msgRespGetPowerState[] __asm__("s_0965b9e8");

int CBthsHmiCtrl::onGetPowerState(int userData)
{
    CHBTrace trace(&traceOnGetPowerState);
    trace.info(msgOnGetPowerState, m_access.m_bthsId);
    int result = 1;
    int powerState = 1;
    int pinRequired = 0;
    if (m_stub.data().activationState() != 2) {
        result = 5;
    } else if (m_phoneState.m_inconsistent) {
        powerState = 9;
    } else {
        const int &activation = m_stub.data().activation();
        trace.info(msgGetPowerStates, m_access.m_bthsId, m_phoneState.m_localSimState == 0 ? textSimRemoved : textSimInserted,
                   enumText(telActivationStates, activation));
        if (!convertPowerState(activation, powerState))
            result = 5;
    }
    if (isPinState(powerState))
        pinRequired = 1;
    trace.info(msgRespGetPowerState);
    if (m_access.api())
        m_access.api()->respGetPowerState(powerState, m_phoneState.m_simState, pinRequired, result, userData);
    return 1;
}

extern const CHBTraceInfo traceOnGetNetworkOperator __asm__("d_09cfce18");
extern const char msgOnGetNetworkOperator[] __asm__("s_0965c448");
extern const char msgGetNetworkOperatorResponded[] __asm__("s_0965c474");

int CBthsHmiCtrl::onGetNetworkOperator(int userData)
{
    CHBTrace trace(&traceOnGetNetworkOperator);
    trace.info(msgOnGetNetworkOperator, m_access.bthsId());
    int quality = 0;
    int result = 1;
    const char *longName = 0;
    const char *shortName = 0;
    const char *numeric = 0;
    int mode = 0;
    if (m_stub.data().networkOperatorState() == 2) {
        SNetworkOperator networkOperator(m_stub.data().networkOperator());
        longName = networkOperator.m_longName.c_str();
        shortName = networkOperator.m_shortName.c_str();
        numeric = shortName;
        mode = convertOperatorMode(networkOperator.m_mode);
    } else {
        result = 5;
    }
    trace.info(msgGetNetworkOperatorResponded);
    if (m_access.api())
        m_access.api()->respGetNetworkOperator(longName, numeric, shortName, mode, result, userData);
    if (m_stub.data().signalQualityState() == 2) {
        int dataState = 2;
        m_stub.data().getSignalQualityState(dataState);
        quality = m_stub.data().signalQuality();
        sendSignalQuality(quality, dataState);
    }
    return 1;
}

extern const CHBTraceInfo traceUpdateHandsFreeMode __asm__("d_09cfcef0");
extern const char msgHandsFreeNotValid[] __asm__("s_09659ec4");
extern const char textTrue[] __asm__("s_09659f08");
extern const char textFalse[] __asm__("s_09659f10");
extern const char msgCallReleased[] __asm__("s_09659f18");
extern const char msgPrivateBths1[] __asm__("s_09659f54");
extern const char msgPrivateBths2[] __asm__("s_09659fc4");
extern const char msgAlreadyPrivate[] __asm__("s_0965a034");
extern const char msgHandsFree[] __asm__("s_0965a084");
extern const char msgAlreadyHandsFree[] __asm__("s_0965a0f0");

static inline int isPrivateMode(int bthsId, int mode)
{
    return (bthsId == 1 && mode == 1) || (bthsId == 2 && mode == 2);
}

static inline int isOtherMode(int bthsId, int own, int mode)
{
    return bthsId == own && mode != own;
}

int CBthsHmiCtrl::releaseCalls(int released)
{
    CHBTrace trace(&traceUpdateHandsFreeMode);
    int updated = 0;
    int state = m_stub.data().handsFreeState();
    int mode = m_stub.data().handsFree();
    if (state != 2) {
        trace.error(msgHandsFreeNotValid, m_access.m_bthsId);
        return 0;
    }
    trace.info(msgCallReleased, m_access.m_bthsId, released ? textTrue : textFalse);
    int audioState = m_audioState;
    bool active = audioState == 2;
    if (active && !released) {
        const int &connected = m_audioConnected;
        if (connected == 1) {
            int bthsId = m_access.m_bthsId;
            if (isOtherMode(bthsId, 1, mode)) {
                trace.info(msgPrivateBths1, bthsId);
                m_stub.setHandsFree(1);
                updated = 1;
            } else if (isOtherMode(bthsId, 2, mode)) {
                trace.info(msgPrivateBths2, bthsId);
                m_stub.setHandsFree(2);
                updated = 1;
            } else {
                trace.info(msgAlreadyPrivate, bthsId);
            }
        } else {
            int bthsId = m_access.m_bthsId;
            if (isPrivateMode(bthsId, mode)) {
                trace.info(msgHandsFree, bthsId);
                m_stub.setHandsFree(+released);
                updated = 1;
            } else {
                trace.info(msgAlreadyHandsFree, bthsId);
            }
        }
    } else {
        int bthsId = m_access.m_bthsId;
        if (isPrivateMode(bthsId, mode)) {
            trace.info(msgHandsFree, bthsId);
            m_stub.setHandsFree(0);
            updated = 1;
        } else {
            trace.info(msgAlreadyHandsFree, bthsId);
        }
    }
    return updated;
}
