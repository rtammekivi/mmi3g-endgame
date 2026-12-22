/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN11SActivationC1Ev=0x08736698 _ZN11SActivationC1ERKS_=0x087366f8 _ZN11SActivationD1Ev=0x08736718 _ZN10SLockStateC1ERKS_=0x08736828 _ZN10SLockStateD1Ev=0x0873683c _ZN19SNetworkIdentifiersC1ERKS_=0x087369f0 _ZN19SNetworkIdentifiersD1Ev=0x08736a18 */
#include "CBthsHmiCtrlClass.h"

const char *enumText(const CEnumName *table, int value) __asm__("FUN_08825140");

extern const CEnumName telActivationStates[] __asm__("d_0965eca0");
extern const CEnumName telDevices[] __asm__("d_0965ed10");
extern const CEnumName bthsLockStates[] __asm__("d_0965ebf8");
extern const char textSimRemoved[] __asm__("s_0965b75c");
extern const char textSimInserted[] __asm__("s_0965b768");

static inline int isPinState(int powerState)
{
    return powerState == 4 || powerState == 6;
}

static inline int isOff(int activation)
{
    return activation == 1 || activation == 7;
}

static inline int isBlocked(int activation)
{
    return activation == 4 || activation == 2;
}

extern const CHBTraceInfo traceOnNetworkIdentifiersUpdate __asm__("d_09cfcd58");
extern const char msgOnNetworkIdentifiersUpdate[] __asm__("s_0965a3b8");
extern const char msgSendSimId[] __asm__("s_0965a3e8");
extern const char msgEmptySimId[] __asm__("s_0965a434");
extern const char msgSimIdStateNotOk[] __asm__("s_0965a470");
extern const char msgImsiInvalid[] __asm__("s_0965a4b8");
extern const char msgEventSimId[] __asm__("s_0965a518");
extern const char msgSendImei[] __asm__("s_0965a548");
extern const char msgEmptyImei[] __asm__("s_0965a580");
extern const char invalidImei[] __asm__("s_0965a37c");
extern const char msgEventImei[] __asm__("s_0965a5c8");

void CBthsHmiCtrl::onNetworkIdentifiersUpdate(const SNetworkIdentifiers &identifiers, const int &state)
{
    CHBTrace trace(&traceOnNetworkIdentifiersUpdate);
    trace.info(msgOnNetworkIdentifiersUpdate, m_access.m_bthsId);
    CHBString simId;
    CHBString imei;
    bool valid = false;
    if (state == 2) {
        simId = identifiers.m_simId;
        if (simId.length()) {
            if (trace.isEnabled(64))
                trace.debug(msgSendSimId, m_access.m_bthsId, simId.c_str());
            valid = true;
        } else {
            trace.info(msgEmptySimId, m_access.m_bthsId);
        }
    } else {
        trace.info(msgSimIdStateNotOk, m_access.m_bthsId);
    }
    if (!valid) {
        trace.error(msgImsiInvalid, m_access.m_bthsId);
        return;
    }
    trace.info(msgEventSimId, m_access.bthsId(), simId.c_str());
    if (m_access.api())
        m_access.api()->eventSIMID(simId.c_str());
    bool ready = m_btStub.data().deviceTypeState() == 2;
    if (!ready)
        return;
    bool known = false;
    int type = m_btStub.data().deviceType();
    if ((type == 4 || type == 5) && m_btStub.data().deviceAddressState() == 2) {
        imei = m_btStub.data().deviceAddress();
        if (imei.length()) {
            if (trace.isEnabled(64))
                trace.debug(msgSendImei, m_access.bthsId(), imei.c_str());
            known = true;
        } else {
            trace.info(msgEmptyImei, m_access.bthsId());
        }
    }
    if (!known)
        imei = invalidImei;
    if (state == 2) {
        trace.info(msgEventImei, m_access.bthsId());
        if (m_access.api())
            m_access.api()->eventIMEI(imei.c_str());
    }
}

extern const CHBTraceInfo traceOnGetStates __asm__("d_09cfcbb4");
extern const char msgOnGetStates[] __asm__("s_0965b850");
extern const char interfaceVersion[] __asm__("s_0965b870");
extern const char msgActivationNotValid[] __asm__("s_0965b878");
extern const char msgLockNotValid[] __asm__("s_0965b8bc");
extern const char msgRegisterStateNotValid[] __asm__("s_0965b8f8");
extern const char msgRespGetStates[] __asm__("s_0965b938");

int CBthsHmiCtrl::onGetStates(int userData)
{
    CHBTrace trace(&traceOnGetStates);
    trace.info(msgOnGetStates, m_access.bthsId());
    m_stub.notify(0xc0000013, 1);
    CHBString version(interfaceVersion);
    if (m_access.api())
        m_access.api()->eventInterfaceVersion(version);
    const CTelData &data = m_stub.data();
    if (data.activationDataState() == 2) {
        int dataState = 2;
        data.getActivationState(dataState);
        SActivation activation(data.activationData());
        onActivationStateUpdate(activation.m_state, dataState);
    } else {
        trace.info(msgActivationNotValid);
    }
    if (m_stub.data().lockDataState() == 2) {
        int dataState = 2;
        m_stub.data().getLockState(dataState);
        SLockState lock(m_stub.data().lock());
        onLockStateUpdate(lock, dataState);
    } else {
        trace.info(msgLockNotValid);
    }
    if (m_stub.data().registerDataState() == 2) {
        int dataState = 2;
        m_stub.data().getRegisterStateState(dataState);
        onRegisterStateUpdate(m_stub.data().registerState(), dataState);
    } else {
        trace.info(msgRegisterStateNotValid);
    }
    m_phoneBook.updatePhoneBookState();
    m_phoneBook.updateDialedState();
    m_phoneBook.updateReceivedState();
    m_phoneBook.updateMissedState();
    m_phoneBook.updateServiceState();
    m_phoneBook.updateOwnNumberState();
    m_phoneBook.updateCombinedState();
    m_sms.updateState();
    m_persistence.updateState();
    trace.info(msgRespGetStates);
    if (m_access.api())
        m_access.api()->respGetStates(1, userData);
    return 1;
}

extern const CHBTraceInfo traceOnActiveConnection __asm__("d_09cfcbe4");
extern const char msgOnActiveConnection[] __asm__("s_0965ba2c");
extern const char msgConnectionActivationNotValid[] __asm__("s_0965ba98");
extern const char msgConnectionInconsistent[] __asm__("s_0965baec");
extern const char msgConnectionPowerState[] __asm__("s_0965bb38");
extern const char msgConnectionLockState[] __asm__("s_0965bb8c");

void CBthsHmiCtrl::onActiveConnectionEvaluatedUpdate(const int &device, const int &state)
{
    CHBTrace trace(&traceOnActiveConnection);
    if (state == 2) {
        if (!convertSimState(device, m_phoneState.m_simState)) {
            m_phoneState.m_inconsistent = 1;
            m_phoneState.m_simState = 0;
        } else {
            m_phoneState.m_inconsistent = 0;
            if (!m_phoneState.m_localSimState) {
                if (m_access.m_bthsId == 1 && device == 2)
                    m_phoneState.m_inconsistent = 1;
                else if (m_access.m_bthsId == 2 && device == 3)
                    m_phoneState.m_inconsistent = 1;
            }
            if (isActive()) {
                int powerState = 1;
                int pinRequired = 0;
                int dataState = 2;
                m_stub.data().getIdentifiersState(dataState);
                SNetworkIdentifiers identifiers(m_stub.data().identifiers());
                int activationState = m_stub.data().activationState();
                SActivation activation(m_stub.data().activationData());
                trace.info(msgOnActiveConnection, m_access.m_bthsId, enumText(telDevices, device),
                           m_phoneState.m_localSimState == 0 ? textSimRemoved : textSimInserted,
                           enumText(telActivationStates, activation.m_state));
                sendNetworkIdentifiers(identifiers, dataState);
                if (activationState != 2 || !convertPowerState(activation.m_state, powerState)) {
                    trace.error(msgConnectionActivationNotValid, m_access.m_bthsId);
                } else {
                    if (isPinState(powerState))
                        pinRequired = 1;
                    if (device != 0 && isOff(activation.m_state))
                        powerState = 5;
                    if (m_phoneState.m_inconsistent) {
                        trace.warning(msgConnectionInconsistent);
                        powerState = 9;
                    }
                    trace.info(msgConnectionPowerState);
                    if (m_access.api())
                        m_access.api()->eventPowerState(powerState, m_phoneState.m_simState, pinRequired);
                    if (device == 0 && m_phoneState.m_lockState != 8) {
                        m_phoneState.m_lockState = 8;
                        trace.info(msgConnectionLockState, m_access.bthsId(), enumText(bthsLockStates, 8));
                        if (m_access.api())
                            m_access.api()->eventLockState(m_phoneState.m_lockState);
                    }
                }
            }
        }
    }
}

extern const CHBTraceInfo traceOnSetSimState __asm__("d_09cfcbf0");
extern const char msgOnSetSimState[] __asm__("s_0965bbf8");
extern const char msgSimCardStatusChanged[] __asm__("s_0965bc20");
extern const char msgSetSimStates[] __asm__("s_0965bc80");
extern const char msgSetSimPowerState[] __asm__("s_0965bccc");
extern const char msgSetSimInconsistent[] __asm__("s_0965bd0c");

int CBthsHmiCtrl::onSetSimState(int inserted, int userData)
{
    CHBTrace trace(&traceOnSetSimState);
    trace.info(msgOnSetSimState, m_access.m_bthsId, inserted);
    int powerState = 1;
    int pinRequired = 0;
    SActivation activation;
    int device = 2;
    if (m_access.m_bthsId == 2)
        device = 3;
    if (inserted == 0)
        m_phoneState.m_localSimState = 1;
    else
        m_phoneState.m_localSimState = 0;
    trace.info(msgSimCardStatusChanged);
    m_btStub.setSimState(device, m_phoneState.m_localSimState);
    int deviceState = m_btStub.data().deviceTypeState();
    int telDevice = m_btStub.data().deviceType();
    if (deviceState != 2 || !convertSimState(telDevice, m_phoneState.m_simState)) {
        m_phoneState.m_inconsistent = 1;
        m_phoneState.m_simState = 0;
    } else if (!m_phoneState.m_localSimState) {
        if (m_access.m_bthsId == 1 && telDevice == 2)
            m_phoneState.m_inconsistent = 1;
        else if (m_access.m_bthsId == 2 && telDevice == 3)
            m_phoneState.m_inconsistent = 1;
        else
            m_phoneState.m_inconsistent = 0;
    } else {
        if (m_access.m_bthsId == 1 && telDevice == 2)
            m_phoneState.m_inconsistent = 0;
        else if (m_access.m_bthsId == 2 && telDevice == 3)
            m_phoneState.m_inconsistent = 0;
        else
            m_phoneState.m_inconsistent = 1;
    }
    int activationState = m_stub.data().activationState();
    bool valid = activationState == 2;
    if (valid) {
        activation = m_stub.data().activationData();
        trace.info(msgSetSimStates, m_access.m_bthsId,
                   m_phoneState.m_localSimState == 0 ? textSimRemoved : textSimInserted,
                   enumText(telActivationStates, activation.m_state));
        if (activationState == 2 && convertPowerState(activation.m_state, powerState)) {
            if (isPinState(powerState))
                pinRequired = 1;
            if (telDevice != 0 && isOff(activation.m_state))
                powerState = 5;
            if (isBlocked(activation.m_state)) {
                trace.info(msgSetSimPowerState);
                if (m_access.api())
                    m_access.api()->eventPowerState(1, 0, pinRequired);
            } else if (m_phoneState.m_inconsistent) {
                trace.warning(msgSetSimInconsistent, m_phoneState.m_localSimState, telDevice);
                powerState = 9;
            } else {
                trace.info(msgSetSimPowerState);
                if (m_access.api())
                    m_access.api()->eventPowerState(powerState, m_phoneState.m_simState, pinRequired);
            }
        }
    }
    if (m_access.api())
        m_access.api()->respSetSimState(1, userData);
    return 1;
}
