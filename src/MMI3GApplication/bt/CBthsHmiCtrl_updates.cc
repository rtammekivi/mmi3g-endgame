/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13SRegistrationC1Ev=0x08736870 _ZN13SRegistrationD1Ev=0x087368e8 _ZN9CBthsInfoC1ERKS_=0x0913fa24 _ZN9CBthsInfoD1Ev=0x0913fa50 */
#include "CBthsHmiCtrlClass.h"

extern const CHBTraceInfo traceOnSignalQualityUpdate __asm__("d_09cfcd88");
extern const char msgOnSignalQualityUpdate[] __asm__("s_0965b23c");
extern const char msgSentSignalQuality[] __asm__("s_0965b268");
extern const char msgSignalDataNotValid[] __asm__("s_0965b2ac");

void CBthsHmiCtrl::onSignalQualityUpdate(const int &value, const int &state)
{
    CHBTrace trace(&traceOnSignalQualityUpdate);
    trace.info(msgOnSignalQualityUpdate, m_access.bthsId());
    int quality = value;
    if (isActive()) {
        if (state == 2) {
            if (quality != 255)
                quality = (quality + 19) / 20;
            else
                quality = 99;
            if (m_access.api())
                m_access.api()->eventSignalQuality(quality, 0);
            trace.info(msgSentSignalQuality, quality);
            signalQualityEvent(quality);
        } else {
            trace.info(msgSignalDataNotValid);
        }
    }
}

extern const CHBTraceInfo traceOnRegisterStateUpdate __asm__("d_09cfcd7c");
extern const char msgOnRegisterStateUpdate[] __asm__("s_0965b2e0");
extern const char msgRegisterState[] __asm__("s_0965b30c");
extern const char msgRegisterNotValid[] __asm__("s_0965b344");
extern const char msgSignalQualityNotValid[] __asm__("s_0965b378");

void CBthsHmiCtrl::onRegisterStateUpdate(const SRegisterState &reg, const int &state)
{
    CHBTrace trace(&traceOnRegisterStateUpdate);
    trace.info(msgOnRegisterStateUpdate, m_access.bthsId());
    int quality = 0;
    if (isActive()) {
        if (state == 2) {
            int registerState = 0;
            if (convertRegisterState(reg.m_state, registerState)) {
                if (m_access.api())
                    m_access.api()->eventRegisterState(registerState);
            }
            trace.info(msgRegisterState, registerState);
            SRegistration registration;
            registration.m_longName = reg.m_longName;
            registration.m_shortName = reg.m_shortName;
            registration.m_mode = reg.m_mode;
            sendRegisterState(registration, state);
        } else {
            trace.info(msgRegisterNotValid);
        }
        if (m_stub.data().signalQualityState() == 2) {
            int dataState = 2;
            m_stub.data().getSignalQualityState(dataState);
            quality = m_stub.data().signalQuality();
            sendSignalQuality(quality, dataState);
        } else {
            trace.info(msgSignalQualityNotValid);
        }
    }
}

extern const CHBTraceInfo traceOnHandsFreeModeUpdate __asm__("d_09cfcd34");
extern const char msgOnHandsFreeModeUpdate[] __asm__("s_0965b3b4");
extern const char msgHandsFreeUpdated[] __asm__("s_0965b3e0");
extern const char msgHandsFreeResponse[] __asm__("s_0965b424");
extern const char msgHandsFreeResponded[] __asm__("s_0965b480");

void CBthsHmiCtrl::onHandsFreeModeUpdate(const int &mode, const int &state)
{
    CHBTrace trace(&traceOnHandsFreeModeUpdate);
    trace.info(msgOnHandsFreeModeUpdate, m_access.bthsId());
    int result = 5;
    int apiMode = 3;
    if (state == 2) {
        if (convertHandsFree(mode, apiMode)) {
            result = 1;
            if (m_request.m_state != 8) {
                if (m_access.api())
                    m_access.api()->eventHandsFreeMode(apiMode);
                trace.info(msgHandsFreeUpdated, m_access.bthsId(), mode, apiMode);
            }
        }
    }
    if (m_request.m_state == 8) {
        m_request.m_timer->stop();
        if (m_access.api())
            m_access.api()->eventHandsFreeMode(apiMode);
        trace.info(msgHandsFreeResponse, m_access.bthsId(), mode, apiMode);
        if (m_access.api())
            m_access.api()->respHandsFreeOnOff(result, m_request.m_userData);
        m_request.m_userData = 0;
        m_request.m_state = -1;
        trace.info(msgHandsFreeResponded, m_access.bthsId());
    }
}

extern const CHBTraceInfo traceOnMICMuteStateUpdate __asm__("d_09cfcd28");
extern const char msgOnMICMuteStateUpdate[] __asm__("s_0965b500");
extern const char msgMicMuteOff[] __asm__("s_0965b52c");
extern const char msgMicMuteOn[] __asm__("s_0965b564");
extern const char msgMicMuteResponse[] __asm__("s_0965b59c");

void CBthsHmiCtrl::onMICMuteStateUpdate(const int &mute, const int &state)
{
    CHBTrace trace(&traceOnMICMuteStateUpdate);
    trace.info(msgOnMICMuteStateUpdate, m_access.bthsId());
    int result = 5;
    if (state == 2) {
        result = 1;
        if (mute == 1) {
            if (m_access.api())
                m_access.api()->eventMicMuteState(1);
            trace.info(msgMicMuteOff, m_access.bthsId());
        } else {
            if (m_access.api())
                m_access.api()->eventMicMuteState(0);
            trace.info(msgMicMuteOn, m_access.bthsId());
        }
    }
    if (m_request.m_state == 9) {
        m_request.m_timer->stop();
        if (m_access.api())
            m_access.api()->respMicMuteOnOff(result, m_request.m_userData);
        m_request.m_userData = 0;
        m_request.m_state = -1;
        trace.info(msgMicMuteResponse, m_access.bthsId());
    }
}

extern const CHBTraceInfo traceOnNetworkProviderUpdate __asm__("d_09cfcd70");
extern const char msgOnNetworkProviderUpdate[] __asm__("s_0965c3e0");
extern const char msgOperatorUpdated[] __asm__("s_0965c410");

void CBthsHmiCtrl::onNetworkProviderUpdate(const SNetworkProvider &provider, const int &state)
{
    CHBTrace trace(&traceOnNetworkProviderUpdate);
    trace.info(msgOnNetworkProviderUpdate, m_access.bthsId());
    int quality = 0;
    if (isActive()) {
        if (state == 2) {
            const char *longName = provider.m_longName.c_str();
            const char *shortName = provider.m_shortName.c_str();
            int mode = convertOperatorMode(provider.m_mode);
            if (m_access.api())
                m_access.api()->eventNetworkOperator(longName, shortName, shortName, mode);
            trace.info(msgOperatorUpdated, m_access.bthsId(), mode);
        }
        if (m_stub.data().signalQualityState() == 2) {
            int dataState = 2;
            m_stub.data().getSignalQualityState(dataState);
            quality = m_stub.data().signalQuality();
            sendSignalQuality(quality, dataState);
        }
    }
}

const char *enumText(const CEnumName *table, int value) __asm__("FUN_08825140");

extern const CEnumName telLockStates[] __asm__("d_0965ed58");
extern const CEnumName bthsLockStates[] __asm__("d_0965ebf8");
extern const CHBTraceInfo traceOnLockStateUpdate __asm__("d_09cfcd94");
extern const char msgOnLockStateUpdate[] __asm__("s_0965b0c0");
extern const char msgLockNotOk[] __asm__("s_0965b0f8");
extern const char msgLockConvertFailed[] __asm__("s_0965b140");
extern const char msgLockState[] __asm__("s_0965b194");
extern const char msgEventLockState[] __asm__("s_0965b1d8");

void CBthsHmiCtrl::onLockStateUpdate(const SLockState &lock, const int &state)
{
    CHBTrace trace(&traceOnLockStateUpdate);
    if (isActive()) {
        trace.info(msgOnLockStateUpdate, m_access.bthsId(), enumText(telLockStates, lock.m_state));
        if (state != 2) {
            trace.error(msgLockNotOk, m_access.bthsId());
        } else {
            int lockState = 18;
            if (!convertLockState(lock.m_state, lockState)) {
                trace.error(msgLockConvertFailed, m_access.bthsId());
            } else {
                trace.info(msgLockState, m_access.bthsId(), enumText(bthsLockStates, m_phoneState.m_lockState),
                           lock.m_count);
                if (lockState != 18) {
                    m_phoneState.m_lockState = lockState;
                    trace.info(msgEventLockState, m_access.bthsId(), enumText(bthsLockStates, lockState),
                               lock.m_count);
                    int count = lock.m_count;
                    if (count == 63)
                        count = 99;
                    if (m_access.api())
                        m_access.api()->eventPinCount(count);
                    if (m_access.api())
                        m_access.api()->eventLockState(m_phoneState.m_lockState);
                }
            }
        }
    }
}

extern const CHBTraceInfo traceResponseBthsInfo __asm__("d_09cfcaac");
extern const char msgResponseBthsInfo[] __asm__("s_0965b618");

void CBthsHmiCtrl::responseBthsInfo(const CHBString &bthsName, const CHBString &name)
{
    CHBTrace trace(&traceResponseBthsInfo);
    if (trace.isEnabled(64))
        trace.debug(msgResponseBthsInfo, m_access.m_bthsId, name.c_str());
    CBthsInfo info(ownInfo());
    info.m_name = name;
    bthsInfoEvent(info);
    bthsInfoReceived(bthsName);
}
