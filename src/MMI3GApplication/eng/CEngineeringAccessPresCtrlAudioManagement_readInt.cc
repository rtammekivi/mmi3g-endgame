/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CSoundVolumeLimitC1ERKS_=0x091aa2a8 _ZN17CSoundVolumeLimitD1Ev=0x091aa2bc */
#include "CEngineeringAccessPresCtrlAudioManagement.h"

extern const CHBTraceInfo traceRequestReadInt __asm__("d_09d048f4");
extern const char sRequestReadIntKey[] __asm__("s_096daf60");
extern const char sEntertainmentVolumeLowering[] __asm__("s_096dafa4");
extern const char sEntertainmentMinimumTurnOnVolume[] __asm__("s_096dafc8");
extern const char sEntertainmentMaximumTurnOnVolume[] __asm__("s_096daff4");
extern const char sSdsTtsMinimumVolume[] __asm__("s_096db020");
extern const char sSdsTtsMaximumVolume[] __asm__("s_096db03c");
extern const char sNavigationMinimumVolume[] __asm__("s_096db058");
extern const char sNavigationMaximumVolume[] __asm__("s_096db078");
extern const char sTelephoneMinimumVolume[] __asm__("s_096db098");
extern const char sTelephoneMaximumVolume[] __asm__("s_096db0b8");
extern const char sTrafficMinimumVolume[] __asm__("s_096db0d8");
extern const char sTrafficMaximumVolume[] __asm__("s_096db0f4");
extern const char sMwGainOffset[] __asm__("s_096db110");
extern const char sFmGainOffset[] __asm__("s_096db120");
extern const char sCdGainOffset[] __asm__("s_096db130");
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
extern const char sRequestReadIntReasonLowerEntBitIs0x[] __asm__("s_096db214");
extern const char sSoundPosition[] __asm__("s_096db26c");
extern const char sSoundPositionIs[] __asm__("s_096db27c");
extern const char sVolumeSettings[] __asm__("s_096db294");
extern const char sSourceSwitch[] __asm__("s_096db2a8");
extern const char sAudioChannelForUser1[] __asm__("s_096db2b8");
extern const char sGetValidDataForTheAudioChannel[] __asm__("s_096db2d4");
extern const char sGetInvalidDataForTheAudioChannel[] __asm__("s_096db30c");
extern const char sGetValidDataFromRecorder[] __asm__("s_096db340");
extern const char sEntertainmentStereoRecordingIsActive[] __asm__("s_096db360");
extern const char sEntertainmentStereoRecordingIsInactive[] __asm__("s_096db38c");
extern const char sCanNotGetValidDataFromRecorder[] __asm__("s_096db3b8");
extern const char sRequestReadIntMuteBehaviourActual[] __asm__("s_096db3e0");
extern const char sGetValidDataForTheMuteBehaviour[] __asm__("s_096db408");
extern const char sDataForTheMuteBehaviourActual[] __asm__("s_096db438");
extern const char sRequestReadIntProcessControlACtivity[] __asm__("s_096db464");
extern const char sGetValidDataForTheProcessControl[] __asm__("s_096db48c");
extern const char sTheReferenceChannelIsConnectedAecEngine[] __asm__("s_096db4bc");
extern const char sTheReferenceChannelIsDisconnectedAecEngine[] __asm__("s_096db514");
extern const char sCanNotGetValidDataFromAec[] __asm__("s_096db574");
extern const char sTheRecorderIsActive[] __asm__("s_096db59c");
extern const char sTheRecorderIsInactive[] __asm__("s_096db5b4");
extern const char sCanNotGetValidDataFromRecorder2[] __asm__("s_096db5d0");
extern const char sVolumeMaximum[] __asm__("s_096db5f8");
extern const char sGetValidDataFromInterface[] __asm__("s_096db608");
extern const char sCanNotGetValidDataFromInterface[] __asm__("s_096db62c");
extern const char sMutePinState[] __asm__("s_096db654");
extern const char sNoInvalidDataFromInterfaceSPHSound[] __asm__("s_096db664");
extern const char sRequestReadIntDataForKeyIsNotAvailable[] __asm__("s_096db68c");
extern const char sRequestReadIntDataForKeyIsAvailable[] __asm__("s_096db704");
extern const char sRequestReadIntKeyIsInvalid[] __asm__("s_096db764");
extern const char sReturnRetvalX[] __asm__("s_096db7b8");

void CEngineeringAccessPresCtrlAudioManagement::requestReadInt(const EngKey &key)
{
    CHBTrace trace(&traceRequestReadInt);
    trace.info(sRequestReadIntKey, key);
    int value = 0;
    m_60 = 0;
    m_status = ENG_TRANSACTION_FAILED;
    switch (key) {
    case 0xb0000:
        trace.info(sEntertainmentVolumeLowering, m_limits.m_entertainmentLowering);
        mSPAudioManagementProxyPtr->requestVolume(17, 0, 1);
        value = m_limits.m_entertainmentLowering;
        m_status = ENG_OK;
        break;
    case 0xb0001:
        trace.info(sEntertainmentMinimumTurnOnVolume, m_limits.m_entertainmentMin);
        mSPAudioManagementProxyPtr->requestVolume(17, 0, 2);
        value = m_limits.m_entertainmentMin;
        m_status = ENG_OK;
        break;
    case 0xb0002:
        trace.info(sEntertainmentMaximumTurnOnVolume, m_limits.m_entertainmentMax);
        mSPAudioManagementProxyPtr->requestVolume(17, 0, 3);
        value = m_limits.m_entertainmentMax;
        m_status = ENG_OK;
        break;
    case 0xb0003:
        trace.info(sSdsTtsMinimumVolume, m_limits.m_sdsMin);
        mSPAudioManagementProxyPtr->requestVolume(60, 0, 2);
        value = m_limits.m_sdsMin;
        m_status = ENG_OK;
        break;
    case 0xb0004:
        trace.info(sSdsTtsMaximumVolume, m_limits.m_sdsMax);
        mSPAudioManagementProxyPtr->requestVolume(60, 0, 3);
        value = m_limits.m_sdsMax;
        m_status = ENG_OK;
        break;
    case 0xb0005:
        trace.info(sNavigationMinimumVolume, m_limits.m_naviMin);
        mSPAudioManagementProxyPtr->requestVolume(62, 0, 2);
        value = m_limits.m_naviMin;
        m_status = ENG_OK;
        break;
    case 0xb0006:
        trace.info(sNavigationMaximumVolume, m_limits.m_naviMax);
        mSPAudioManagementProxyPtr->requestVolume(62, 0, 3);
        value = m_limits.m_naviMax;
        m_status = ENG_OK;
        break;
    case 0xb0007:
        trace.info(sTelephoneMinimumVolume, m_limits.m_telephoneMin);
        mSPAudioManagementProxyPtr->requestVolume(61, 0, 2);
        value = m_limits.m_telephoneMin;
        m_status = ENG_OK;
        break;
    case 0xb0008:
        trace.info(sTelephoneMaximumVolume, m_limits.m_telephoneMax);
        mSPAudioManagementProxyPtr->requestVolume(61, 0, 3);
        value = m_limits.m_telephoneMax;
        m_status = ENG_OK;
        break;
    case 0xb0009:
        trace.info(sTrafficMinimumVolume, m_limits.m_trafficMin);
        mSPAudioManagementProxyPtr->requestVolume(65, 0, 2);
        value = m_limits.m_trafficMin;
        m_status = ENG_OK;
        break;
    case 0xb000a:
        trace.info(sTrafficMaximumVolume, m_limits.m_trafficMax);
        mSPAudioManagementProxyPtr->requestVolume(65, 0, 3);
        value = m_limits.m_trafficMax;
        m_status = ENG_OK;
        break;
    case 0xb0010:
        trace.info(sMwGainOffset);
        mSPHSoundProxyPtr->requestGainOffset(14);
        return;
    case 0xb0011:
        trace.info(sFmGainOffset);
        mSPHSoundProxyPtr->requestGainOffset(12);
        return;
    case 0xb0012:
        trace.info(sCdGainOffset);
        mSPHSoundProxyPtr->requestGainOffset(18);
        return;
    case 0xb0020:
        trace.info(sCdcGainOffset);
        mSPHSoundProxyPtr->requestGainOffset(22);
        return;
    case 0xb0021:
        trace.info(sDabGainOffset);
        mSPHSoundProxyPtr->requestGainOffset(26);
        return;
    case 0xb0022:
        trace.info(sDvbtGainOffset);
        mSPHSoundProxyPtr->requestGainOffset(27);
        return;
    case 0xb0023:
        trace.info(sTvGainOffset);
        mSPHSoundProxyPtr->requestGainOffset(29);
        return;
    case 0xb0024:
        trace.info(sSdarsGainOffset);
        mSPHSoundProxyPtr->requestGainOffset(28);
        return;
    case 0xb0025:
        trace.info(sTimGainOffset);
        mSPHSoundProxyPtr->requestGainOffset(30);
        return;
    case 0xb0026:
        trace.info(sMuauxGainOffset);
        mSPHSoundProxyPtr->requestGainOffset(16);
        return;
    case 0xb0027:
        trace.info(sMuauxadaptGainOffset);
        mSPHSoundProxyPtr->requestGainOffset(17);
        return;
    case 0xb0028:
        trace.info(sMudvdGainOffset);
        mSPHSoundProxyPtr->requestGainOffset(19);
        return;
    case 0xb0029:
        trace.info(sMumfpGainOffset);
        mSPHSoundProxyPtr->requestGainOffset(20);
        return;
    case 0xb002a:
        trace.info(sMubtdeviceGainOffset);
        mSPHSoundProxyPtr->requestGainOffset(21);
        return;
    case 0xb0016:
        value = mSPHAMEngineeringProxyPtr->getLoweringReason(m_60);
        if (m_60 == 2) {
            trace.info(sRequestReadIntReasonLowerEntBitIs0x, value);
            m_status = ENG_OK;
        } else {
            value = 0;
        }
        break;
    case 0xb0013:
        trace.info(sSoundPosition);
        value = m_200;
        trace.info(sSoundPositionIs, value);
        m_status = ENG_OK;
        break;
    case 0xb0014:
        trace.info(sVolumeSettings);
        mSPHSoundProxyPtr->requestVolume(2);
        m_208 = 1;
        return;
    case 0xb0017:
        trace.info(sSourceSwitch);
        mSPHAudioManagementProxyPtr->requestResponseActiveEntertainmentConnection(1);
        return;
    case 0xb0018: {
        trace.info(sAudioChannelForUser1);
        value = mSPHAMEngineeringProxyPtr->getAudioChannel(m_60);
        int recorderState;
        int recording = mSPHMediaRecorderDiagnosisProxyPtr->getStereoRecording(recorderState);
        if (m_60 == 2) {
            trace.info(sGetValidDataForTheAudioChannel, value);
            m_status = ENG_OK;
        } else {
            trace.info(sGetInvalidDataForTheAudioChannel);
            value = 0;
        }
        if (recorderState == 2) {
            trace.info(sGetValidDataFromRecorder);
            if (recording == 1) {
                trace.info(sEntertainmentStereoRecordingIsActive);
                value |= 64;
            } else {
                trace.info(sEntertainmentStereoRecordingIsInactive);
            }
            m_status = ENG_OK;
        } else {
            trace.info(sCanNotGetValidDataFromRecorder);
        }
        break;
    }
    case 0xb001d: {
        trace.info(sRequestReadIntMuteBehaviourActual);
        int behaviour = mSPHAMEngineeringProxyPtr->getMuteBehaviour(m_60);
        if (m_60 == 2) {
            trace.info(sGetValidDataForTheMuteBehaviour);
            switch (behaviour) {
            case 1:
                value = 1;
                break;
            case 2:
                value = 2;
                break;
            default:
                value = 0;
                break;
            }
            trace.info(sDataForTheMuteBehaviourActual, value);
            m_status = ENG_OK;
        }
        break;
    }
    case 0xb001c: {
        trace.info(sRequestReadIntProcessControlACtivity);
        int processControl = mSPHAMEngineeringProxyPtr->getProcessControl(m_60);
        int recorderState;
        int recorder = mSPHMediaRecorderDiagnosisProxyPtr->getRecorder(recorderState);
        if (m_60 == 2) {
            trace.info(sGetValidDataForTheProcessControl);
            if (processControl == 1) {
                trace.info(sTheReferenceChannelIsConnectedAecEngine);
                value |= 1;
            } else {
                trace.info(sTheReferenceChannelIsDisconnectedAecEngine);
                value |= 2;
            }
            m_status = ENG_OK;
        } else {
            trace.info(sCanNotGetValidDataFromAec);
            value = 0;
        }
        if (recorderState == 2) {
            if (recorder == 1) {
                trace.info(sTheRecorderIsActive);
                value |= 4;
            } else {
                trace.info(sTheRecorderIsInactive);
            }
            m_status = ENG_OK;
        } else {
            trace.info(sCanNotGetValidDataFromRecorder2);
        }
        break;
    }
    case 0xb001e: {
        trace.info(sVolumeMaximum);
        CSoundVolumeLimit limit = mSPHSoundProxyPtr->getVolumeLimit(m_60);
        if (m_60 == 2) {
            value = limit.m_maximum;
            trace.info(sGetValidDataFromInterface, value);
            m_status = ENG_OK;
        } else {
            trace.info(sCanNotGetValidDataFromInterface);
        }
        break;
    }
    case 0xb001f: {
        trace.info(sMutePinState);
        int pin = mSPHSoundProxyPtr->getMutePin(m_60);
        if (m_60 == 2) {
            if (pin == 1)
                value = 1;
            trace.info(sGetValidDataFromInterface, value);
            m_status = ENG_OK;
        } else {
            trace.info(sNoInvalidDataFromInterfaceSPHSound);
        }
        break;
    }
    default:
        m_status = ENG_INVALID_KEY;
        break;
    }
    switch (m_status) {
    case ENG_TRANSACTION_FAILED:
        trace.info(sRequestReadIntDataForKeyIsNotAvailable, key, value);
        break;
    case ENG_OK:
        trace.info(sRequestReadIntDataForKeyIsAvailable, key, value);
        break;
    default:
        trace.info(sRequestReadIntKeyIsInvalid, key);
        break;
    }
    trace.info(sReturnRetvalX, value);
    m_listener->responseReadInt(1, key, value, m_status);
}
