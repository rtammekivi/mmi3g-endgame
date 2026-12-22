/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CTelDeviceInfoC1ERKS_=0x087366f8 _ZN14CTelDeviceInfoD1Ev=0x08736718 _ZN20CTelRegistrationInfoC1ERKS_=0x08736bb4 _ZN20CTelRegistrationInfoD1Ev=0x08736bd4 _ZN15CTelTemperatureC1Ev=0x08736778 _ZN15CTelTemperatureD1Ev=0x087367c0 _ZN14CTelDriverInfoC1ERKS_=0x091996fc _ZN14CTelDriverInfoD1Ev=0x09199710 _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _Znwj=0x0807e738 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */

#include "CTelephonyDevicePhoneClientBaseImpl.h"

extern const CHBTraceInfo traceSupportedFeatures __asm__("d_09d06f48");
extern const char featuresReset[] __asm__("s_096ffddc");
extern const char rejectCallAdded[] __asm__("s_096ffdf8");
extern const char threeWayAdded[] __asm__("s_096ffe30");
extern const char enhancedCallAdded[] __asm__("s_096ffe64");
extern const char addToConferenceAdded[] __asm__("s_096ffe9c");
extern const char enhancedConferenceAdded[] __asm__("s_096ffedc");
extern const char enhancedStatusAdded[] __asm__("s_096fff20");
extern const char responseHoldAdded[] __asm__("s_096fff58");
extern const CHBTraceInfo traceRegisterStatus __asm__("d_09d06f60");
extern const char noProvider[] __asm__("s_096ff788");
extern const char registerNotRegistered[] __asm__("s_096ff980");
extern const char registerSearching[] __asm__("s_096ff9d0");
extern const char registerHome[] __asm__("s_096ffa28");
extern const char registerDenied[] __asm__("s_096ffa74");
extern const char registerUnknown[] __asm__("s_096ffac4");
extern const char registerRoaming[] __asm__("s_096ffb94");
extern const char registerEmergency[] __asm__("s_096ffb44");
extern const char registerQuality[] __asm__("s_096ffbe4");
extern const char registerNoQuality[] __asm__("s_096ffc20");
extern const char registerQualityUnavailable[] __asm__("s_096ffc5c");
extern const char registerNoProvider[] __asm__("s_096ffcc4");

void CTelephonyDevicePhoneClientBaseImpl::onRegisterStatusUpdate(const int &status, const int &validity)
{
    CHBTrace trace(&traceRegisterStatus);
    CTelRegistrationInfo info = m_phone->getRegistrationInfo();
    m_searchTimer.stop();
    if (validity != 2) {
        m_searchId = 0;
        info.m_provider = noProvider;
        info.m_shortName = noProvider;
    } else {
        switch (status) {
        case 0:
            trace.info(registerNotRegistered);
            m_searchId = 0;
            break;
        case 1:
            trace.info(registerSearching);
            m_searchId = 4;
            break;
        case 2:
            trace.info(registerHome);
            m_searchId = 1;
            break;
        case 3:
            trace.info(registerDenied);
            m_searchId = 3;
            break;
        case 4:
            trace.info(registerUnknown);
            m_searchId = 3;
            break;
        case 6:
            trace.info(registerEmergency);
            m_searchId = 5;
            break;
        case 5:
            trace.info(registerRoaming);
            m_searchId = 2;
            break;
        }
        CTelDeviceStatus *deviceStatus = m_phone->getDevice()->getStatus();
        int qualityValidity = deviceStatus->m_signalQualityValidity;
        unsigned short quality = deviceStatus->m_signalQuality;
        if (qualityValidity != 2)
            quality = 0;
        if (m_phone->isSignalQualityAvailable()) {
            if (m_searchId == 1 || m_searchId == 2) {
                trace.info(registerQuality, m_searchId, quality);
                m_phone->updateSignalQuality(quality);
            } else {
                trace.info(registerNoQuality, m_searchId);
                m_phone->updateSignalQuality(0);
            }
        } else {
            trace.info(registerQualityUnavailable, m_searchId);
        }
    }
    int providerMissing = info.m_provider == CHBString(noProvider) && m_searchId == 2;
    if (providerMissing) {
        trace.warning(registerNoProvider);
        m_searchTimer.start(2000, 1);
    } else {
        info.m_state = m_searchId;
        m_phone->updateRegistration(info);
    }
}

static inline int hasNetwork(int mode)
{
    return mode;
}

void CTelephonyDevicePhoneClientBaseImpl::onSupportedFeaturesUpdate(const CTelSupportedFeatures &supported, const int &validity)
{
    CHBTrace trace(&traceSupportedFeatures);
    CTelDeviceInfo info = m_phone->getDeviceInfo();
    int network = m_phone->getNetworkMode();
    if (validity != 2) {
        trace.info(featuresReset);
        info.m_features &= FEATURE_INBAND;
    } else {
        if (supported.m_rejectCall) {
            info.m_features |= FEATURE_REJECT_CALL;
            trace.info(rejectCallAdded);
        } else {
            info.m_features &= ~FEATURE_REJECT_CALL;
        }
        if (supported.m_threeWay && supported.m_threeWayActive && hasNetwork(network)) {
            info.m_features |= FEATURE_THREE_WAY;
            trace.info(threeWayAdded);
        } else {
            info.m_features &= ~FEATURE_THREE_WAY;
        }
        if (supported.m_enhancedCall && supported.m_enhancedCallActive && hasNetwork(network)) {
            info.m_features |= FEATURE_ENHANCED_CALL;
            trace.info(enhancedCallAdded);
        } else {
            info.m_features &= ~FEATURE_ENHANCED_CALL;
        }
        if (supported.m_addToConference && hasNetwork(network)) {
            info.m_features |= FEATURE_ADD_TO_CONFERENCE;
            trace.info(addToConferenceAdded);
        } else {
            info.m_features &= ~FEATURE_ADD_TO_CONFERENCE;
        }
        if (supported.m_enhancedConference) {
            info.m_features |= FEATURE_ENHANCED_CONFERENCE;
            trace.info(enhancedConferenceAdded);
        } else {
            info.m_features &= ~FEATURE_ENHANCED_CONFERENCE;
        }
        if (supported.m_enhancedStatus && hasNetwork(network)) {
            info.m_features |= FEATURE_ENHANCED_STATUS;
            trace.info(enhancedStatusAdded);
        } else {
            info.m_features &= ~FEATURE_ENHANCED_STATUS;
        }
        if (supported.m_responseHold && m_phone->isResponseHoldEnabled()) {
            info.m_features |= FEATURE_RESPONSE_HOLD;
            trace.info(responseHoldAdded);
        } else {
            info.m_features &= ~FEATURE_RESPONSE_HOLD;
        }
    }
    m_phone->updateDeviceInfo(info);
}

extern const CHBTraceInfo traceTemperature __asm__("d_09d06bc4");
extern const char temperatureSet[] __asm__("s_096ff08c");
extern const char temperatureInvalid[] __asm__("s_096ff0b8");
extern const char temperatureValues[] __asm__("s_096ff0e8");
extern const char driverInfoValues[] __asm__("s_096ff128");
extern const char temperatureCriticalInCall[] __asm__("s_096ff190");
extern const char temperatureCritical[] __asm__("s_096ff1f4");
int invalidTemperature() __asm__("FUN_0897a924");
int callInProgress(CTelephonyPhone *phone) __asm__("FUN_0898da68");

void CTelephonyDevicePhoneClientBaseImpl::onTemperatureUpdate(const int &result, int value)
{
    CHBTrace trace(&traceTemperature);
    CTelTemperature temperature;
    temperature.m_level = m_phone->getTemperature().m_level;
    CTelDriverInfo info = m_phone->getDriverStub().getInfo();
    if (result == 0) {
        temperature.m_temperature = value;
        info.m_temperature = value;
        if (value > info.m_maximum || info.m_maximum == invalidTemperature())
            m_phone->m_engineering.write(4, 0x5001, 0, value);
        if (value < info.m_minimum || info.m_minimum == invalidTemperature())
            m_phone->m_engineering.write(4, 0x5000, 0, value);
        trace.info(temperatureSet, value);
    } else {
        temperature.m_temperature = invalidTemperature();
        info.m_temperature = invalidTemperature();
        trace.warning(temperatureInvalid);
    }
    m_phone->updateTemperature(temperature);
    m_phone->getDriverStub().updateInfo(info);
    temperature = m_phone->getTemperature();
    trace.info(temperatureValues, temperature.m_temperature, temperature.m_level);
    info = m_phone->getDriverStub().getInfo();
    trace.info(driverInfoValues, info.m_temperature, info.m_12, info.m_16, info.m_minimum, info.m_maximum);
    if (value < -27 || value > 91) {
        CTelephonyCallListFSM *fsm = m_phone->getCallListFSM();
        if ((fsm && fsm->isHangupAllPending()) || callInProgress(m_phone)) {
            trace.warning(temperatureCriticalInCall, value);
        } else {
            trace.warning(temperatureCritical, value);
            m_phone->m_phoneFSM->onTemperatureCritical();
        }
    }
}

extern const CHBTraceInfo traceTemperatureLevel __asm__("d_09d06bd0");
extern const char levelInvalidated[] __asm__("s_096fee80");
extern const char levelUnder[] __asm__("s_096feec4");
extern const char levelHigh[] __asm__("s_096fef08");
extern const char levelWarning[] __asm__("s_096fef4c");
extern const char levelNormal[] __asm__("s_096fef94");
extern const char levelUnknown[] __asm__("s_096fefdc");
extern const char pollingStarted[] __asm__("s_096ff024");
extern const char pollingStopped[] __asm__("s_096ff064");
int temperaturePollingInterval(int level) __asm__("FUN_0897a8dc");

void CTelephonyDevicePhoneClientBaseImpl::onTemperatureLevelUpdate(const int &level, const int &validity)
{
    CHBTrace trace(&traceTemperatureLevel);
    if ((unsigned)validity <= 1) {
        m_retryTimer->stop();
        m_phone->notifyReset(0xc000000f);
        m_phone->getDriverStub().notify(0xc0000004);
        trace.info(levelInvalidated);
        return;
    }
    CTelTemperature temperature;
    temperature.m_temperature = m_phone->getTemperature().m_temperature;
    CTelDriverInfo info = m_phone->getDriverStub().getInfo();
    switch (level) {
    case 4:
        temperature.m_level = 1;
        info.m_12 = 1;
        m_phone->m_phoneFSM->onTemperatureCritical();
        trace.info(levelUnder);
        break;
    case 5:
        temperature.m_level = 3;
        info.m_12 = 3;
        m_phone->m_phoneFSM->onTemperatureCritical();
        trace.info(levelHigh);
        break;
    case 2:
    case 3:
        temperature.m_level = 2;
        info.m_12 = 2;
        trace.info(levelWarning);
        break;
    case 1:
        temperature.m_level = 0;
        info.m_12 = 0;
        trace.info(levelNormal);
        break;
    default:
        temperature.m_level = 4;
        info.m_12 = 4;
        trace.info(levelUnknown);
        break;
    }
    int interval = temperaturePollingInterval(temperature.m_level);
    info.m_16 = interval;
    int noTimer = m_retryTimer == 0;
    int polling = interval != 0;
    if (noTimer & polling)
        m_retryTimer = new CHBTimer(this);
    if (m_retryTimer)
        m_retryTimer->stop();
    int hasTimer = m_retryTimer != 0;
    int stillPolling = interval != 0;
    if ((hasTimer & stillPolling) && m_phone->getNadType() == 1) {
        m_retryTimer->start(interval, -1);
        info.m_16 = interval;
        trace.info(pollingStarted, interval);
    } else {
        trace.info(pollingStopped);
        info.m_16 = 0;
    }
    m_phone->updateTemperature(temperature);
    m_phone->getDriverStub().updateInfo(info);
}
