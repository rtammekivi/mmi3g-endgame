/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZThn100_N41CEngineeringAccessPresCtrlAudioManagement12processEventERK35CSPAudioManagementNotificationEvent=0x0893980c _ZThn148_N41CEngineeringAccessPresCtrlAudioManagement12processEventERK36CSPHAudioManagementNotificationEvent=0x0893a198 _ZThn116_N41CEngineeringAccessPresCtrlAudioManagement12processEventERK26CSPHSoundNotificationEvent=0x08939b18 _ZN14CSoundPositionC1ERKS_=0x091a9fac _ZN14CSoundPositionD1Ev=0x091a9fc0 */
#include "CEngineeringAccessPresCtrlAudioManagement.h"

extern const CHBTraceInfo traceSetSoundPosition __asm__("d_09d048d0");
extern const CHBTraceInfo traceRequestWriteInt __asm__("d_09d04900");
extern const CHBTraceInfo traceProcessAudioEvent __asm__("d_09d048dc");
extern const CHBTraceInfo traceProcessVolumeEvent __asm__("d_09d048dc");
extern const char sSetDefaultSoundPosition[] __asm__("s_096dbe90");
extern const char sRequestWriteIntKey[] __asm__("s_096dbeb0");
extern const char sEntertainmentVolumeLowering[] __asm__("s_096dbef8");
extern const char sEntertainmentMinimumTurnOnVolume[] __asm__("s_096dbf18");
extern const char sEntertainmentMaximumTurnOnVolume[] __asm__("s_096dbf40");
extern const char sSdsTtsMinimumVolume[] __asm__("s_096dbf68");
extern const char sSdsTtsMaximumVolume[] __asm__("s_096dbf80");
extern const char sNavigationMinimumVolume[] __asm__("s_096dbf98");
extern const char sNavigationMaximumVolume[] __asm__("s_096dbfb4");
extern const char sTelephoneMinimumVolume[] __asm__("s_096dbfd0");
extern const char sTelephoneMaximumVolume[] __asm__("s_096dbfec");
extern const char sTrafficMinimumVolume[] __asm__("s_096dc008");
extern const char sTrafficMaximumVolume[] __asm__("s_096dc020");
extern const char sMwGainOffset[] __asm__("s_096db110");
extern const char sFmGainOffset[] __asm__("s_096db120");
extern const char sMucdGainOffset[] __asm__("s_096dc038");
extern const char sCdcGainOffset[] __asm__("s_096db140");
extern const char sDabGainOffset[] __asm__("s_096db150");
extern const char sDvbtGainOffset[] __asm__("s_096db160");
extern const char sTvGainOffset[] __asm__("s_096db174");
extern const char sSdarsGainOffset[] __asm__("s_096db184");
extern const char sTimGainOffset[] __asm__("s_096db198");
extern const char sMuauxGainOffset[] __asm__("s_096db1a8");
extern const char sMuauxadaptGainOffset[] __asm__("s_096db1bc");
extern const char sMudvdGainOffset[] __asm__("s_096db1d4");
extern const char sMumfpGainOffset[] __asm__("s_096db1e8");
extern const char sMubtdeviceGainOffset[] __asm__("s_096db1fc");
extern const char sSetSoundPosition[] __asm__("s_096dc04c");
extern const char sSetVolumeSettings[] __asm__("s_096dc064");
extern const char sRequestWriteIntSourceSwitch[] __asm__("s_096dc080");
extern const char sRequestWriteIntMuteBehaviourActual[] __asm__("s_096dc0a8");
extern const char sRequestWriteIntInvalidKey[] __asm__("s_096dc0d4");
extern const char sRequestWriteIntThisPointShouldNotBeReached[] __asm__("s_096dc11c");
extern const char sRequestWriteIntRequestWasSendToAppropriateComponent[] __asm__("s_096dc188");
extern const char sRequestWriteIntKeyIsInvalid[] __asm__("s_096dc1f0");
extern const char sProccessEventGotEventWithUpdIdResponseResponseActiveEntertainmentConnection[] __asm__("s_096dbcd0");
extern const char sProccessEventSourceIs[] __asm__("s_096dbd50");
extern const char sProccessEventSourceSwitchRequestedCallingFadeToConnection[] __asm__("s_096dbd98");
extern const char sRequestReadIntGetResponseActiveEntertainmentConnectionFailed[] __asm__("s_096dbe08");
extern const char sGotAnUnexpectedEvent[] __asm__("s_096dbe74");
extern const char sChangeEntertainmentVolumeLoweringTo[] __asm__("s_096db7cc");
extern const char sChangeEntertainmentMinTo[] __asm__("s_096db7fc");
extern const char sChangeEntertainmentMaxTo[] __asm__("s_096db820");
extern const char sWrongSettingTypeI[] __asm__("s_096db844");
extern const char sChangeSdsMinTo[] __asm__("s_096db85c");
extern const char sChangeSdsMaxTo[] __asm__("s_096db874");
extern const char sWrongSettingTypeIi[] __asm__("s_096db88c");
extern const char sChangeNaviMinTo[] __asm__("s_096db8a8");
extern const char sChangeNaviMaxTo[] __asm__("s_096db8c4");
extern const char sWrongSettingTypeIii[] __asm__("s_096db8e0");
extern const char sChangeTelephoneMinTo[] __asm__("s_096db8fc");
extern const char sChangeTelephoneMaxTo[] __asm__("s_096db91c");
extern const char sWrongSettingTypeIv[] __asm__("s_096db93c");
extern const char sChangeTrafficMinTo[] __asm__("s_096db958");
extern const char sChangeTrafficMaxTo[] __asm__("s_096db974");
extern const char sWrongSettingTypeV[] __asm__("s_096db990");
extern const char sWrongSource[] __asm__("s_096db9a8");
extern const char sWrongUpdateOrSinkIdSink[] __asm__("s_096db9b8");
extern const char sSettingValueNotValid[] __asm__("s_096db9e0");
extern const char sProcessEventWrongEvent[] __asm__("s_096db9f8");
extern const CHBTraceInfo traceProcessSoundEvent __asm__("d_09d048dc");
extern const char sProccessEventGotSPHSoundEventWithUpdId[] __asm__("s_096dba44");
extern const char sProccessEventReadVolumeInfoSuccesfully[] __asm__("s_096dbaa4");
extern const char sProccessEventFailedToReadVolumeInfo[] __asm__("s_096dbb00");
extern const char sTunerFmValue[] __asm__("s_096dbb54");
extern const char sTunerMwValue[] __asm__("s_096dbb6c");
extern const char sCdaValue[] __asm__("s_096dbb84");
extern const char sCdcValue[] __asm__("s_096dbb94");
extern const char sTunerDabValue[] __asm__("s_096dbba4");
extern const char sDvbtValue[] __asm__("s_096dbbbc");
extern const char sTvValue[] __asm__("s_096dbbd0");
extern const char sTunerSdarsValue[] __asm__("s_096dbbe0");
extern const char sTunerFmTimValue[] __asm__("s_096dbbf8");
extern const char sMuauxValue[] __asm__("s_096dbc14");
extern const char sMuauxadaptValue[] __asm__("s_096dbc28");
extern const char sMudvdValue[] __asm__("s_096dbc40");
extern const char sMumfpValue[] __asm__("s_096dbc54");
extern const char sMubtdeviceValue[] __asm__("s_096dbc68");
extern const char sProcessEventWrongSource[] __asm__("s_096dbc80");

class CSPHAudioManagementNotificationEvent : public CEngineeringNotificationEvent {
};

class CSPAudioManagementNotificationEvent : public CEngineeringNotificationEvent {
};

extern short soundPositionFrontLeft __asm__("d_09a50386");
extern short soundPositionFrontRight __asm__("d_09a50384");
extern short soundPositionRearLeft __asm__("d_09a50382");
extern short soundPositionRearRight __asm__("d_09a50380");
extern short soundPositionCenter __asm__("d_09a5037e");
extern short soundPositionSurround __asm__("d_09a5037c");

void CEngineeringAccessPresCtrlAudioManagement::setSoundPosition(const int &position)
{
    CHBTrace trace(&traceSetSoundPosition);
    m_status = ENG_INVALID_KEY;
    switch (position) {
    default: {
        mSPHSoundProxyPtr->requestSoundPosition(2);
        CSoundPosition current = mSPHSoundProxyPtr->getSoundPosition(m_60);
        m_200 = current.m_value;
        trace.info(sSetDefaultSoundPosition, m_200);
        m_status = ENG_OK;
        break;
    }
    case 1:
        mSPHSoundProxyPtr->requestSetBalance(2, 0);
        mSPHSoundProxyPtr->requestSetFader(2, 18);
        m_200 = soundPositionFrontLeft;
        m_status = ENG_OK;
        break;
    case 2:
        mSPHSoundProxyPtr->requestSetBalance(2, 18);
        mSPHSoundProxyPtr->requestSetFader(2, 18);
        m_200 = soundPositionFrontRight;
        m_status = ENG_OK;
        break;
    case 3:
        mSPHSoundProxyPtr->requestSetBalance(2, 0);
        mSPHSoundProxyPtr->requestSetFader(2, 0);
        m_200 = soundPositionRearLeft;
        m_status = ENG_OK;
        break;
    case 4:
        mSPHSoundProxyPtr->requestSetBalance(2, 18);
        mSPHSoundProxyPtr->requestSetFader(2, 0);
        m_200 = soundPositionRearRight;
        m_status = ENG_OK;
        break;
    case 5:
        mSPHSoundProxyPtr->requestSetBalance(2, 9);
        mSPHSoundProxyPtr->requestSetFader(2, 9);
        m_200 = soundPositionCenter;
        m_status = 4;
        break;
    case 6:
        mSPHSoundProxyPtr->requestSetBalance(2, 9);
        mSPHSoundProxyPtr->requestSetFader(2, 9);
        m_200 = soundPositionSurround;
        m_status = 4;
        break;
    }
    m_listener->responseWriteInt(1, 0xb0013, m_status);
}

static inline int engineeringToSource(int value)
{
    return value == 2 ? 18 : value != 3 ? 12 : 29;
}

void CEngineeringAccessPresCtrlAudioManagement::requestWriteInt(const EngKey &key, const int &value)
{
    CHBTrace trace(&traceRequestWriteInt);
    trace.info(sRequestWriteIntKey, key);
    m_status = 4;
    switch (key) {
    case 0xb0000:
        trace.info(sEntertainmentVolumeLowering);
        mSPAudioManagementProxyPtr->requestSetVolume(17, 0, 1, value);
        m_status = ENG_OK;
        break;
    case 0xb0001:
        trace.info(sEntertainmentMinimumTurnOnVolume);
        mSPAudioManagementProxyPtr->requestSetVolume(17, 0, 2, value);
        m_status = ENG_OK;
        break;
    case 0xb0002:
        trace.info(sEntertainmentMaximumTurnOnVolume);
        mSPAudioManagementProxyPtr->requestSetVolume(17, 0, 3, value);
        m_status = ENG_OK;
        break;
    case 0xb0003:
        trace.info(sSdsTtsMinimumVolume);
        mSPAudioManagementProxyPtr->requestSetVolume(60, 0, 2, value);
        m_status = ENG_OK;
        break;
    case 0xb0004:
        trace.info(sSdsTtsMaximumVolume);
        mSPAudioManagementProxyPtr->requestSetVolume(60, 0, 3, value);
        m_status = ENG_OK;
        break;
    case 0xb0005:
        trace.info(sNavigationMinimumVolume);
        mSPAudioManagementProxyPtr->requestSetVolume(62, 0, 2, value);
        m_status = ENG_OK;
        break;
    case 0xb0006:
        trace.info(sNavigationMaximumVolume);
        mSPAudioManagementProxyPtr->requestSetVolume(62, 0, 3, value);
        m_status = ENG_OK;
        break;
    case 0xb0007:
        trace.info(sTelephoneMinimumVolume);
        mSPAudioManagementProxyPtr->requestSetVolume(61, 0, 2, value);
        m_status = ENG_OK;
        break;
    case 0xb0008:
        trace.info(sTelephoneMaximumVolume);
        mSPAudioManagementProxyPtr->requestSetVolume(61, 0, 3, value);
        m_status = ENG_OK;
        break;
    case 0xb0009:
        trace.info(sTrafficMinimumVolume);
        mSPAudioManagementProxyPtr->requestSetVolume(65, 0, 2, value);
        m_status = ENG_OK;
        break;
    case 0xb000a:
        trace.info(sTrafficMaximumVolume);
        mSPAudioManagementProxyPtr->requestSetVolume(65, 0, 3, value);
        m_status = ENG_OK;
        break;
    case 0xb0010:
        trace.info(sMwGainOffset);
        mSPHSoundProxyPtr->requestSetGainOffset(14, value);
        m_status = ENG_OK;
        break;
    case 0xb0011:
        trace.info(sFmGainOffset);
        mSPHSoundProxyPtr->requestSetGainOffset(12, value);
        m_status = ENG_OK;
        break;
    case 0xb0012:
        trace.info(sMucdGainOffset);
        mSPHSoundProxyPtr->requestSetGainOffset(18, value);
        m_status = ENG_OK;
        break;
    case 0xb0020:
        trace.info(sCdcGainOffset);
        mSPHSoundProxyPtr->requestSetGainOffset(22, value);
        m_status = ENG_OK;
        break;
    case 0xb0021:
        trace.info(sDabGainOffset);
        mSPHSoundProxyPtr->requestSetGainOffset(26, value);
        m_status = ENG_OK;
        break;
    case 0xb0022:
        trace.info(sDvbtGainOffset);
        mSPHSoundProxyPtr->requestSetGainOffset(27, value);
        m_status = ENG_OK;
        break;
    case 0xb0023:
        trace.info(sTvGainOffset);
        mSPHSoundProxyPtr->requestSetGainOffset(29, value);
        m_status = ENG_OK;
        break;
    case 0xb0024:
        trace.info(sSdarsGainOffset);
        mSPHSoundProxyPtr->requestSetGainOffset(28, value);
        m_status = ENG_OK;
        break;
    case 0xb0025:
        trace.info(sTimGainOffset);
        mSPHSoundProxyPtr->requestSetGainOffset(30, value);
        m_status = ENG_OK;
        break;
    case 0xb0026:
        trace.info(sMuauxGainOffset);
        mSPHSoundProxyPtr->requestSetGainOffset(16, value);
        m_status = ENG_OK;
        break;
    case 0xb0027:
        trace.info(sMuauxadaptGainOffset);
        mSPHSoundProxyPtr->requestSetGainOffset(17, value);
        m_status = ENG_OK;
        break;
    case 0xb0028:
        trace.info(sMudvdGainOffset);
        mSPHSoundProxyPtr->requestSetGainOffset(19, value);
        m_status = ENG_OK;
        break;
    case 0xb0029:
        trace.info(sMumfpGainOffset);
        mSPHSoundProxyPtr->requestSetGainOffset(20, value);
        m_status = ENG_OK;
        break;
    case 0xb002a:
        trace.info(sMubtdeviceGainOffset);
        mSPHSoundProxyPtr->requestSetGainOffset(21, value);
        m_status = ENG_OK;
        break;
    case 0xb0013:
        trace.info(sSetSoundPosition, value);
        setSoundPosition(value);
        return;
    case 0xb0014:
        trace.info(sSetVolumeSettings, value);
        mSPHSoundProxyPtr->requestVolumeSettings(2, value);
        m_status = ENG_OK;
        break;
    case 0xb0017:
        trace.info(sRequestWriteIntSourceSwitch, value);
        mSPHAudioManagementProxyPtr->requestActiveEntertainmentConnection(engineeringToSource(value));
        m_204 = 1;
        return;
    case 0xb001d: {
        trace.info(sRequestWriteIntMuteBehaviourActual, value);
        int mode;
        switch (value) {
        case 0:
            mode = 0;
            break;
        case 1:
            mode = 1;
            break;
        case 2:
            mode = 2;
            break;
        default:
            m_listener->responseWriteInt(1, key, 4);
            return;
        }
        mSPHAMEngineeringProxyPtr->requestSetMuteBehaviour(mode);
        m_status = ENG_OK;
        break;
    }
    default:
        trace.info(sRequestWriteIntInvalidKey);
        m_status = ENG_INVALID_KEY;
        break;
    }
    switch (m_status) {
    case 4:
        trace.info(sRequestWriteIntThisPointShouldNotBeReached);
        break;
    case ENG_OK:
        trace.info(sRequestWriteIntRequestWasSendToAppropriateComponent);
        break;
    default:
        trace.info(sRequestWriteIntKeyIsInvalid, key);
        break;
    }
    m_listener->responseWriteInt(1, key, m_status);
}

static inline int sourceToEngineering(int source)
{
    switch (source) {
    case 12:
        return 1;
    case 18:
        return 2;
    case 29:
        return 3;
    default:
        return 1;
    }
}

void CEngineeringAccessPresCtrlAudioManagement::processEvent(const CSPHAudioManagementNotificationEvent &event)
{
    CHBTrace trace(&traceProcessAudioEvent);
    switch (event.m_id) {
    case 0x80000005: {
        trace.info(sProccessEventGotEventWithUpdIdResponseResponseActiveEntertainmentConnection);
        int source = mSPHAudioManagementProxyPtr->getActiveEntertainmentConnection(m_60);
        if (m_60 == 2) {
            if (trace.isEnabled(64))
                trace.debug(sProccessEventSourceIs, sourceToEngineering(source));
            if (m_204 == 1) {
                trace.info(sProccessEventSourceSwitchRequestedCallingFadeToConnection);
                m_204 = 0;
                mSPHAudioManagementProxyPtr->fadeToConnection(source);
            } else {
                m_listener->responseReadInt(1, 0xb0017, sourceToEngineering(source), ENG_OK);
            }
        } else {
            trace.info(sRequestReadIntGetResponseActiveEntertainmentConnectionFailed);
            m_listener->responseReadInt(1, 0xb0017, 1, 4);
        }
        break;
    }
    default:
        if (trace.isEnabled(64))
            trace.debug(sGotAnUnexpectedEvent, event.m_id);
        break;
    }
}

void CEngineeringAccessPresCtrlAudioManagement::processEvent(const CSPAudioManagementNotificationEvent &event)
{
    CHBTrace trace(&traceProcessVolumeEvent);
    switch (event.m_id) {
    case 0xc0000000:
        if (mSPAudioManagementProxyPtr->volumeSettingState() == 2) {
            const CSPAudioManagementProxy::VolumeSetting &setting = mSPAudioManagementProxyPtr->getVolumeSetting(m_60);
            if (setting.sink == 0) {
                switch (setting.source) {
                case 17:
                    switch (setting.type) {
                    case 1:
                        m_limits.m_entertainmentLowering = setting.value;
                        trace.info(sChangeEntertainmentVolumeLoweringTo, setting.value, m_limits.m_entertainmentLowering);
                        break;
                    case 2:
                        m_limits.m_entertainmentMin = setting.value;
                        trace.info(sChangeEntertainmentMinTo, setting.value, m_limits.m_entertainmentMin);
                        break;
                    case 3:
                        m_limits.m_entertainmentMax = setting.value;
                        trace.info(sChangeEntertainmentMaxTo, setting.value, m_limits.m_entertainmentMax);
                        break;
                    default:
                        trace.info(sWrongSettingTypeI, setting.type);
                        break;
                    }
                    break;
                case 60:
                    switch (setting.type) {
                    case 2:
                        m_limits.m_sdsMin = setting.value;
                        trace.info(sChangeSdsMinTo, setting.value, m_limits.m_sdsMin);
                        break;
                    case 3:
                        m_limits.m_sdsMax = setting.value;
                        trace.info(sChangeSdsMaxTo, setting.value, m_limits.m_sdsMax);
                        break;
                    default:
                        trace.info(sWrongSettingTypeIi, setting.type);
                        break;
                    }
                    break;
                case 62:
                    switch (setting.type) {
                    case 2:
                        m_limits.m_naviMin = setting.value;
                        trace.info(sChangeNaviMinTo, setting.value, m_limits.m_naviMin);
                        break;
                    case 3:
                        m_limits.m_naviMax = setting.value;
                        trace.info(sChangeNaviMaxTo, setting.value, m_limits.m_naviMax);
                        break;
                    default:
                        trace.info(sWrongSettingTypeIii, setting.type);
                        break;
                    }
                    break;
                case 61:
                    switch (setting.type) {
                    case 2:
                        m_limits.m_telephoneMin = setting.value;
                        trace.info(sChangeTelephoneMinTo, setting.value, m_limits.m_telephoneMin);
                        break;
                    case 3:
                        m_limits.m_telephoneMax = setting.value;
                        trace.info(sChangeTelephoneMaxTo, setting.value, m_limits.m_telephoneMax);
                        break;
                    default:
                        trace.info(sWrongSettingTypeIv, setting.type);
                        break;
                    }
                    break;
                case 65:
                    switch (setting.type) {
                    case 2:
                        m_limits.m_trafficMin = setting.value;
                        trace.info(sChangeTrafficMinTo, setting.value, m_limits.m_trafficMin);
                        break;
                    case 3:
                        m_limits.m_trafficMax = setting.value;
                        trace.info(sChangeTrafficMaxTo, setting.value, m_limits.m_trafficMax);
                        break;
                    default:
                        trace.info(sWrongSettingTypeV, setting.type);
                        break;
                    }
                    break;
                default:
                    trace.info(sWrongSource, setting.source);
                    break;
                }
            } else if (trace.isEnabled(64)) {
                trace.debug(sWrongUpdateOrSinkIdSink, event.m_id, setting.sink);
            }
        } else {
            trace.info(sSettingValueNotValid);
        }
        break;
    default:
        trace.warning(sProcessEventWrongEvent);
        break;
    }
}

class CSPHSoundNotificationEvent : public CEngineeringNotificationEvent {
};

void CEngineeringAccessPresCtrlAudioManagement::processEvent(const CSPHSoundNotificationEvent &event)
{
    CHBTrace trace(&traceProcessSoundEvent);
    switch (event.m_id) {
    case 0xc0000000:
        trace.info(sProccessEventGotSPHSoundEventWithUpdId);
        if (m_208 == 1) {
            m_208 = 0;
            CSoundPosition volume = mSPHSoundProxyPtr->getSoundPosition(m_60);
            if (m_60 == 2) {
                trace.info(sProccessEventReadVolumeInfoSuccesfully, volume.m_value);
                m_listener->responseReadInt(1, 0xb0014, volume.m_value, ENG_OK);
            } else {
                trace.info(sProccessEventFailedToReadVolumeInfo);
                m_listener->responseReadInt(1, 0xb0014, 0, 4);
            }
        }
        break;
    case 0xc000000b:
        if (mSPHSoundProxyPtr->gainOffsetState() == 2) {
            const CSPHSoundProxy::GainOffset &offset = mSPHSoundProxyPtr->getGainOffset(m_60);
            switch (offset.source) {
            case 12:
                trace.info(sTunerFmValue, offset.value);
                m_listener->responseReadInt(1, 0xb0011, offset.value, ENG_OK);
                break;
            case 14:
                trace.info(sTunerMwValue, offset.value);
                m_listener->responseReadInt(1, 0xb0010, offset.value, ENG_OK);
                break;
            case 18:
                trace.info(sCdaValue, offset.value);
                m_listener->responseReadInt(1, 0xb0012, offset.value, ENG_OK);
                break;
            case 22:
                trace.info(sCdcValue, offset.value);
                m_listener->responseReadInt(1, 0xb0020, offset.value, ENG_OK);
                break;
            case 26:
                trace.info(sTunerDabValue, offset.value);
                m_listener->responseReadInt(1, 0xb0021, offset.value, ENG_OK);
                break;
            case 27:
                trace.info(sDvbtValue, offset.value);
                m_listener->responseReadInt(1, 0xb0022, offset.value, ENG_OK);
                break;
            case 29:
                trace.info(sTvValue, offset.value);
                m_listener->responseReadInt(1, 0xb0023, offset.value, ENG_OK);
                break;
            case 28:
                trace.info(sTunerSdarsValue, offset.value);
                m_listener->responseReadInt(1, 0xb0024, offset.value, ENG_OK);
                break;
            case 30:
                trace.info(sTunerFmTimValue, offset.value);
                m_listener->responseReadInt(1, 0xb0025, offset.value, ENG_OK);
                break;
            case 16:
                trace.info(sMuauxValue, offset.value);
                m_listener->responseReadInt(1, 0xb0026, offset.value, ENG_OK);
                break;
            case 17:
                trace.info(sMuauxadaptValue, offset.value);
                m_listener->responseReadInt(1, 0xb0027, offset.value, ENG_OK);
                break;
            case 19:
                trace.info(sMudvdValue, offset.value);
                m_listener->responseReadInt(1, 0xb0028, offset.value, ENG_OK);
                break;
            case 20:
                trace.info(sMumfpValue, offset.value);
                m_listener->responseReadInt(1, 0xb0029, offset.value, ENG_OK);
                break;
            case 21:
                trace.info(sMubtdeviceValue, offset.value);
                m_listener->responseReadInt(1, 0xb002a, offset.value, ENG_OK);
                break;
            default:
                trace.warning(sProcessEventWrongSource, offset.source);
                break;
            }
        }
        break;
    default:
        trace.warning(sProcessEventWrongEvent);
        break;
    }
}
