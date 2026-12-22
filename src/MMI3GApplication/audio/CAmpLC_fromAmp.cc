/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo traceAmpFromAmp __asm__("d_09cd91a4");
extern const char msgSinkName[] __asm__("s_094976d0");
extern const char msgSinkNameUnexpected[] __asm__("s_094976e4");
extern const char msgSinkNameRetry[] __asm__("s_09497704");
extern const char msgSinkNameRetriesDone[] __asm__("s_09497724");
extern const char nameAmplifierError[] __asm__("s_0949776c");
extern const char msgSinkNameErrorUnexpected[] __asm__("s_0949777c");
extern const char msgUndefined[] __asm__("s_094977a0");
extern const char msgNotConnected[] __asm__("s_094977c0");
extern const char msgFBlockType[] __asm__("s_094977e8");
extern const char msgFBlockTypeUnexpected[] __asm__("s_094977fc");
extern const char msgFBlockTypeRetry[] __asm__("s_0949781c");
extern const char msgFBlockTypeRetriesDone[] __asm__("s_09497840");
extern const char msgFBlockTypeErrorUnexpected[] __asm__("s_0949788c");
extern const char msgBass[] __asm__("s_094978b4");
extern const char msgBassError[] __asm__("s_094978c4");
extern const char msgBassTimeout[] __asm__("s_094978e4");
extern const char msgTreble[] __asm__("s_09497908");
extern const char msgTrebleError[] __asm__("s_09497918");
extern const char msgTrebleTimeout[] __asm__("s_0949793c");
extern const char msgInputGainOffset[] __asm__("s_09497960");
extern const char msgInputGainOffsetError[] __asm__("s_0949797c");
extern const char msgInputGainOffsetTimeout[] __asm__("s_094979a8");
extern const char msgMixerLevel[] __asm__("s_094979d4");
extern const char msgMixerLevelError[] __asm__("s_094979e8");
extern const char msgMixerLevelTimeout[] __asm__("s_09497a10");
extern const char msgMute[] __asm__("s_09497a38");
extern const char msgMuteError[] __asm__("s_09497a48");
extern const char msgMuteTimeout[] __asm__("s_09497a68");
extern const char msgMixerStart[] __asm__("s_09497a8c");
extern const char msgMixerStartError[] __asm__("s_09497aa0");
extern const char msgMixerStartTimeout[] __asm__("s_09497ac8");
extern const char msgChangeVolume[] __asm__("s_09497af0");
extern const char msgChangeVolumeError[] __asm__("s_09497b08");
extern const char msgChangeVolumeTimeout[] __asm__("s_09497b30");
extern const char msgSurroundSettings[] __asm__("s_09497b5c");
extern const char msgSurroundSettingsError[] __asm__("s_09497b78");
extern const char msgSurroundSettingsTimeout[] __asm__("s_09497ba4");
extern const char msgDynSoundControl[] __asm__("s_09497bd4");
extern const char msgDynSoundControlStatus[] __asm__("s_09497bf0");
extern const char msgDynSoundControlError[] __asm__("s_09497c1c");
extern const char msgDynSoundControlTimeout[] __asm__("s_09497c48");
extern const char msgSubwoofer[] __asm__("s_09497c74");
extern const char msgSubwooferStatus[] __asm__("s_09497c88");
extern const char msgSubwooferError[] __asm__("s_09497c9c");
extern const char msgSubwooferTimeout[] __asm__("s_09497cc0");
extern const char msgSoundRangeSetup[] __asm__("s_09497ce8");
extern const char msgSoundRangeSetupStatus[] __asm__("s_09497d04");
extern const char msgSoundRangeSetupNotExpected[] __asm__("s_09497d1c");
extern const char msgSoundRangeSetupError[] __asm__("s_09497d3c");
extern const char msgSoundListSetup[] __asm__("s_09497d5c");
extern const char msgSoundListSetupStatus[] __asm__("s_09497d74");
extern const char msgSoundListSetupNotExpected[] __asm__("s_09497d8c");
extern const char msgSoundListSetupError[] __asm__("s_09497db0");
extern const char msgSoundListSetupErrorNotExpected[] __asm__("s_09497dd0");
extern const char msgBassBoost[] __asm__("s_09497dec");
extern const char msgReferenceChannel[] __asm__("s_09497e0c");
extern const char msgSpeechOptimizing[] __asm__("s_09497e34");
extern const char msgSpeechOptimizingError[] __asm__("s_09497e5c");
extern const char msgSpeechOptimizingTimeout[] __asm__("s_09497e88");
extern const char msgSubwooferActivity[] __asm__("s_09497eb8");
extern const char msgSubwooferActivityError[] __asm__("s_09497ee0");
extern const char msgSubwooferActivityTimeout[] __asm__("s_09497f0c");
extern const char msgChangeSamplingFrequency[] __asm__("s_09497f3c");
extern const char msgLevelCompensation[] __asm__("s_09497f6c");
extern const char msgLevelCompensationError[] __asm__("s_09497fa0");
extern const char msgLevelCompensationTimeout[] __asm__("s_09497fd8");
extern const char msgMovingLensesState[] __asm__("s_09498014");
extern const char msgMovingLensesStateError[] __asm__("s_09498030");
extern const char msgMovingLensesStateTimeout[] __asm__("s_0949805c");
extern const char msgLowPassFilterSwitch[] __asm__("s_0949808c");
extern const char msgLowPassFilterSwitchError[] __asm__("s_094980b8");
extern const char msgLowPassFilterSwitchTimeout[] __asm__("s_094980e8");
extern const char msgDefault[] __asm__("s_09498118");

enum {
    FUNCTION_MUTE = 0x113,
    FUNCTION_SINK_NAME = 0x114,
    FUNCTION_BASS = 0x202,
    FUNCTION_TREBLE = 0x203,
    FUNCTION_SUBWOOFER = 0x402,
    FUNCTION_BASS_BOOST = 0x404,
    FUNCTION_INPUT_GAIN_OFFSET = 0x450,
    FUNCTION_MIXER_LEVEL = 0x467,
    FUNCTION_DYN_SOUND_CONTROL = 0x46b,
    FUNCTION_REFERENCE_CHANNEL = 0xced,
    FUNCTION_FBLOCK_TYPE = 0xcfd,
    FUNCTION_CHANGE_VOLUME = 0xd10,
    FUNCTION_SURROUND_SETTINGS = 0xd12,
    FUNCTION_SPEECH_OPTIMIZING = 0xd13,
    FUNCTION_SUBWOOFER_ACTIVITY = 0xd15,
    FUNCTION_CHANGE_SAMPLING_FREQUENCY = 0xd16,
    FUNCTION_LEVEL_COMPENSATION = 0xd17,
    FUNCTION_MOVING_LENSES_STATE = 0xd18,
    FUNCTION_SOUND_RANGE_SETUP = 0xd19,
    FUNCTION_SOUND_LIST_SETUP = 0xd1a,
    FUNCTION_MIXER_START = 0xd1d,
    FUNCTION_LOW_PASS_FILTER_SWITCH = 0xd20
};

enum {
    OPERATION_STATUS,
    OPERATION_RESULT,
    OPERATION_ERROR,
    OPERATION_TIMEOUT
};

enum { AMP_CONNECTED = 1 };

enum {
    SETUP_PENDING,
    SETUP_DONE,
    SETUP_FAILED
};

enum { FBLOCK_TYPE_BASIC = 34 };

class CAmpParameter {
public:
    unsigned char byteValue() { return rawByteValue(); }
    signed char charValue() __asm__("FUN_0809d178");
    int intValue() __asm__("FUN_0809e6ec");
    const CHBString &text() __asm__("FUN_08c57118");

private:
    int rawByteValue() __asm__("FUN_0809d03c");

    int m_0[6];
};

class CAmpFunction {
public:
    void clearError() __asm__("FUN_0836dbf4");
    int setEnabled(int enabled) __asm__("FUN_0836dc08");
    int markForGet() __asm__("FUN_08370a98");
    int send(int operation) __asm__("FUN_08c5ae20");

private:
    int m_0[106];

public:
    CAmpParameter m_value;
    CAmpParameter m_second;
};

class CAmpMixer {
public:
    void statusSubwoofer() __asm__("FUN_0837a510");
    int setLensesState(int state) __asm__("FUN_0837a568");
};

struct CAmpEvent {
    int m_0[6];
    unsigned short m_fblockKey;
    unsigned short m_functionId;
};

class CAmpLC {
public:
    void fromAmp(CAmpEvent *event, unsigned opType) __asm__("FUN_0836e220");

private:
    void statusMute(unsigned char mute, int channel) __asm__("FUN_0836dc48");
    void statusChangeVolume(const unsigned char &channel, const unsigned char &steps) __asm__("FUN_0836dcd0");
    void statusMixerLevel() __asm__("FUN_0836dd28");
    void statusInputGainOffset() __asm__("FUN_0836dd90");
    void statusLowPassFilter(const unsigned char &active) __asm__("FUN_0836ddd4");
    void statusTreble(const signed char &level) __asm__("FUN_0836de28");
    void statusBass(const signed char &level) __asm__("FUN_0836de7c");
    void resultMixerStart() __asm__("FUN_0836df38");
    void resultSoundMode() __asm__("FUN_0836df84");
    void statusSinkName(const char *name) __asm__("FUN_0836dfd8");
    void statusFBlockType(int type) __asm__("FUN_0836e12c");
    void initializeAmplifier() __asm__("FUN_08383604");

    int m_0[7];
    int m_state;
    int m_32[9];
    CAmpMixer *m_mixer;
    int m_72[3];
    CAmpFunction *m_sinkName;
    CAmpFunction *m_bass;
    CAmpFunction *m_treble;
    CAmpFunction *m_inputGainOffset;
    CAmpFunction *m_mixerLevel;
    CAmpFunction *m_mute;
    CAmpFunction *m_changeVolume;
    CAmpFunction *m_surroundSettings;
    CAmpFunction *m_dynSoundControl;
    CAmpFunction *m_subwoofer;
    CAmpFunction *m_mixerStart;
    CAmpFunction *m_soundRangeSetup;
    CAmpFunction *m_soundListSetup;
    CAmpFunction *m_88;
    CAmpFunction *m_8c;
    CAmpFunction *m_levelCompensation;
    CAmpFunction *m_94;
    CAmpFunction *m_subwooferActivity;
    CAmpFunction *m_speechOptimizing;
    CAmpFunction *m_lowPassFilterSwitch;
    CAmpFunction *m_fblockType;
    CAmpFunction *m_movingLensesState;
    int m_172[24];
    int m_rangeState;
    unsigned char m_rangeRetries;
    int m_listState;
    unsigned char m_listRetries;
    int m_typeState;
    unsigned char m_typeRetries;
};

void CAmpLC::fromAmp(CAmpEvent *event, unsigned opType)
{
    CHBTrace trace(&traceAmpFromAmp);
    switch (event->m_functionId) {
    case FUNCTION_SINK_NAME:
        trace.info(msgSinkName);
        if (m_state == AMP_CONNECTED) {
            switch (opType) {
            case OPERATION_STATUS:
            case OPERATION_RESULT:
                if (m_typeState == SETUP_PENDING) {
                    m_typeState = SETUP_DONE;
                    statusSinkName(m_sinkName->m_value.text().c_str());
                } else {
                    trace.error(msgSinkNameUnexpected);
                }
                break;
            case OPERATION_ERROR:
            case OPERATION_TIMEOUT:
                m_sinkName->clearError();
                if (m_typeState == SETUP_PENDING) {
                    if (m_typeRetries < 2) {
                        trace.warning(msgSinkNameRetry);
                        m_typeRetries++;
                        m_sinkName->setEnabled(1);
                        m_sinkName->markForGet();
                        m_sinkName->send(1);
                    } else {
                        trace.error(msgSinkNameRetriesDone);
                        m_typeState = SETUP_FAILED;
                        statusSinkName(nameAmplifierError);
                    }
                } else {
                    trace.error(msgSinkNameErrorUnexpected);
                }
                break;
            default:
                trace.error(msgUndefined, opType);
                break;
            }
        } else {
            trace.error(msgNotConnected);
        }
        break;
    case FUNCTION_FBLOCK_TYPE:
        trace.info(msgFBlockType);
        if (m_state == AMP_CONNECTED) {
            switch (opType) {
            case OPERATION_STATUS:
            case OPERATION_RESULT:
                if (m_typeState == SETUP_PENDING) {
                    m_typeState = SETUP_DONE;
                    statusFBlockType(m_fblockType->m_value.byteValue());
                } else {
                    trace.error(msgFBlockTypeUnexpected);
                }
                break;
            case OPERATION_ERROR:
            case OPERATION_TIMEOUT:
                m_fblockType->clearError();
                if (m_typeState == SETUP_PENDING) {
                    if (m_typeRetries < 2) {
                        trace.warning(msgFBlockTypeRetry);
                        m_typeRetries++;
                        m_fblockType->send(1);
                    } else {
                        trace.error(msgFBlockTypeRetriesDone);
                        m_typeState = SETUP_FAILED;
                        statusFBlockType(FBLOCK_TYPE_BASIC);
                    }
                } else {
                    trace.error(msgFBlockTypeErrorUnexpected);
                }
                break;
            default:
                trace.error(msgUndefined, opType);
                break;
            }
        } else {
            trace.error(msgNotConnected);
        }
        break;
    case FUNCTION_BASS:
        trace.info(msgBass);
        if (m_state == AMP_CONNECTED) {
            switch (opType) {
            case OPERATION_STATUS:
            case OPERATION_RESULT:
                statusBass(m_bass->m_value.charValue());
                break;
            case OPERATION_ERROR:
                trace.error(msgBassError);
                m_bass->clearError();
                statusBass(0);
                break;
            case OPERATION_TIMEOUT:
                trace.error(msgBassTimeout);
                m_bass->clearError();
                statusBass(0);
                break;
            default:
                trace.error(msgUndefined, opType);
                break;
            }
        } else {
            trace.error(msgNotConnected);
        }
        break;
    case FUNCTION_TREBLE:
        trace.info(msgTreble);
        if (m_state == AMP_CONNECTED) {
            switch (opType) {
            case OPERATION_STATUS:
            case OPERATION_RESULT:
                statusTreble(m_treble->m_value.charValue());
                break;
            case OPERATION_ERROR:
                trace.error(msgTrebleError);
                m_treble->clearError();
                statusTreble(0);
                break;
            case OPERATION_TIMEOUT:
                trace.error(msgTrebleTimeout);
                m_treble->clearError();
                statusTreble(0);
                break;
            default:
                trace.error(msgUndefined, opType);
                break;
            }
        } else {
            trace.error(msgNotConnected);
        }
        break;
    case FUNCTION_INPUT_GAIN_OFFSET:
        trace.info(msgInputGainOffset);
        if (m_state == AMP_CONNECTED) {
            switch (opType) {
            case OPERATION_STATUS:
            case OPERATION_RESULT:
                statusInputGainOffset();
                break;
            case OPERATION_ERROR:
                trace.error(msgInputGainOffsetError);
                m_inputGainOffset->clearError();
                statusInputGainOffset();
                break;
            case OPERATION_TIMEOUT:
                trace.error(msgInputGainOffsetTimeout);
                m_inputGainOffset->clearError();
                statusInputGainOffset();
                break;
            default:
                trace.error(msgUndefined, opType);
                break;
            }
        } else {
            trace.error(msgNotConnected);
        }
        break;
    case FUNCTION_MIXER_LEVEL:
        trace.info(msgMixerLevel);
        if (m_state == AMP_CONNECTED) {
            switch (opType) {
            case OPERATION_STATUS:
            case OPERATION_RESULT:
                statusMixerLevel();
                break;
            case OPERATION_ERROR:
                trace.error(msgMixerLevelError);
                m_mixerLevel->clearError();
                statusMixerLevel();
                break;
            case OPERATION_TIMEOUT:
                trace.error(msgMixerLevelTimeout);
                m_mixerLevel->clearError();
                statusMixerLevel();
                break;
            default:
                trace.error(msgUndefined, opType);
                break;
            }
        } else {
            trace.error(msgNotConnected);
        }
        break;
    case FUNCTION_MUTE:
        trace.info(msgMute);
        if (m_state == AMP_CONNECTED) {
            switch (opType) {
            case OPERATION_STATUS:
            case OPERATION_RESULT:
                statusMute(m_mute->m_value.byteValue(), m_mute->m_second.intValue());
                break;
            case OPERATION_ERROR:
                trace.error(msgMuteError);
                m_mute->clearError();
                statusMute(1, 0);
                break;
            case OPERATION_TIMEOUT:
                trace.error(msgMuteTimeout);
                m_mute->clearError();
                statusMute(1, 0);
                break;
            default:
                trace.error(msgUndefined, opType);
                break;
            }
        } else {
            trace.error(msgNotConnected);
        }
        break;
    case FUNCTION_MIXER_START:
        trace.info(msgMixerStart);
        if (m_state == AMP_CONNECTED) {
            switch (opType) {
            case OPERATION_STATUS:
            case OPERATION_RESULT:
                resultMixerStart();
                break;
            case OPERATION_ERROR:
                trace.error(msgMixerStartError);
                m_mixerStart->clearError();
                resultMixerStart();
                break;
            case OPERATION_TIMEOUT:
                trace.error(msgMixerStartTimeout);
                m_mixerStart->clearError();
                resultMixerStart();
                break;
            default:
                trace.error(msgUndefined, opType);
                break;
            }
        } else {
            trace.error(msgNotConnected);
        }
        break;
    case FUNCTION_CHANGE_VOLUME:
        trace.info(msgChangeVolume);
        if (m_state == AMP_CONNECTED) {
            switch (opType) {
            case OPERATION_STATUS:
            case OPERATION_RESULT:
                statusChangeVolume(m_changeVolume->m_value.byteValue(), m_changeVolume->m_second.byteValue());
                break;
            case OPERATION_ERROR:
                trace.error(msgChangeVolumeError);
                m_changeVolume->clearError();
                statusChangeVolume(0, 0);
                break;
            case OPERATION_TIMEOUT:
                trace.error(msgChangeVolumeTimeout);
                m_changeVolume->clearError();
                statusChangeVolume(0, 0);
                break;
            default:
                trace.error(msgUndefined, opType);
                break;
            }
        } else {
            trace.error(msgNotConnected);
        }
        break;
    case FUNCTION_SURROUND_SETTINGS:
        trace.info(msgSurroundSettings);
        if (m_state == AMP_CONNECTED) {
            switch (opType) {
            case OPERATION_STATUS:
            case OPERATION_RESULT:
                resultSoundMode();
                break;
            case OPERATION_ERROR:
                trace.error(msgSurroundSettingsError);
                m_surroundSettings->clearError();
                resultSoundMode();
                break;
            case OPERATION_TIMEOUT:
                trace.error(msgSurroundSettingsTimeout);
                m_surroundSettings->clearError();
                resultSoundMode();
                break;
            default:
                trace.error(msgUndefined, opType);
                break;
            }
        } else {
            trace.error(msgNotConnected);
        }
        break;
    case FUNCTION_DYN_SOUND_CONTROL:
        trace.info(msgDynSoundControl);
        if (m_state == AMP_CONNECTED) {
            switch (opType) {
            case OPERATION_STATUS:
            case OPERATION_RESULT:
                trace.info(msgDynSoundControlStatus);
                break;
            case OPERATION_ERROR:
                trace.error(msgDynSoundControlError);
                m_dynSoundControl->clearError();
                break;
            case OPERATION_TIMEOUT:
                trace.error(msgDynSoundControlTimeout);
                m_dynSoundControl->clearError();
                break;
            default:
                trace.error(msgUndefined, opType);
                break;
            }
        } else {
            trace.error(msgNotConnected);
        }
        break;
    case FUNCTION_SUBWOOFER:
        trace.info(msgSubwoofer);
        if (m_state == AMP_CONNECTED) {
            switch (opType) {
            case OPERATION_STATUS:
            case OPERATION_RESULT:
                trace.info(msgSubwooferStatus);
                if (m_mixer)
                    m_mixer->statusSubwoofer();
                break;
            case OPERATION_ERROR:
                trace.error(msgSubwooferError);
                m_subwoofer->clearError();
                if (m_mixer)
                    m_mixer->statusSubwoofer();
                break;
            case OPERATION_TIMEOUT:
                trace.error(msgSubwooferTimeout);
                m_subwoofer->clearError();
                if (m_mixer)
                    m_mixer->statusSubwoofer();
                break;
            default:
                trace.error(msgUndefined, opType);
                break;
            }
        } else {
            trace.error(msgNotConnected);
        }
        break;
    case FUNCTION_SOUND_RANGE_SETUP:
        trace.info(msgSoundRangeSetup);
        if (m_state == AMP_CONNECTED) {
            switch (opType) {
            case OPERATION_STATUS:
            case OPERATION_RESULT:
                trace.info(msgSoundRangeSetupStatus);
                if (m_rangeState == SETUP_PENDING) {
                    m_rangeState = SETUP_DONE;
                    initializeAmplifier();
                } else {
                    trace.warning(msgSoundRangeSetupNotExpected);
                }
                break;
            case OPERATION_ERROR:
            case OPERATION_TIMEOUT:
                trace.error(msgSoundRangeSetupError);
                m_soundRangeSetup->clearError();
                if (m_rangeState == SETUP_PENDING) {
                    m_rangeRetries++;
                    initializeAmplifier();
                    if (m_rangeState == SETUP_FAILED)
                        initializeAmplifier();
                } else {
                    trace.warning(msgSoundRangeSetupNotExpected);
                }
                break;
            default:
                trace.error(msgUndefined, opType);
                break;
            }
        } else {
            trace.error(msgNotConnected);
        }
        break;
    case FUNCTION_SOUND_LIST_SETUP:
        trace.info(msgSoundListSetup);
        if (m_state == AMP_CONNECTED) {
            switch (opType) {
            case OPERATION_STATUS:
            case OPERATION_RESULT:
                trace.info(msgSoundListSetupStatus);
                if (m_listState == SETUP_PENDING) {
                    m_listState = SETUP_DONE;
                    initializeAmplifier();
                } else {
                    trace.warning(msgSoundListSetupNotExpected);
                }
                break;
            case OPERATION_ERROR:
            case OPERATION_TIMEOUT:
                trace.error(msgSoundListSetupError);
                m_soundListSetup->clearError();
                if (m_listState == SETUP_PENDING) {
                    m_listRetries++;
                    initializeAmplifier();
                    if (m_listState == SETUP_FAILED)
                        initializeAmplifier();
                } else {
                    trace.warning(msgSoundListSetupErrorNotExpected);
                }
                break;
            default:
                trace.error(msgUndefined, opType);
                break;
            }
        } else {
            trace.error(msgNotConnected);
        }
        break;
    case FUNCTION_BASS_BOOST:
        trace.info(msgBassBoost);
        break;
    case FUNCTION_REFERENCE_CHANNEL:
        trace.info(msgReferenceChannel);
        break;
    case FUNCTION_SPEECH_OPTIMIZING:
        trace.info(msgSpeechOptimizing);
        if (m_state == AMP_CONNECTED) {
            switch (opType) {
            case OPERATION_STATUS:
            case OPERATION_RESULT:
                resultSoundMode();
                break;
            case OPERATION_ERROR:
                trace.error(msgSpeechOptimizingError);
                m_speechOptimizing->clearError();
                resultSoundMode();
                break;
            case OPERATION_TIMEOUT:
                trace.error(msgSpeechOptimizingTimeout);
                m_speechOptimizing->clearError();
                resultSoundMode();
                break;
            default:
                trace.error(msgUndefined, opType);
                break;
            }
        } else {
            trace.error(msgNotConnected);
        }
        break;
    case FUNCTION_SUBWOOFER_ACTIVITY:
        trace.info(msgSubwooferActivity);
        if (m_state == AMP_CONNECTED) {
            switch (opType) {
            case OPERATION_STATUS:
            case OPERATION_RESULT:
                resultSoundMode();
                break;
            case OPERATION_ERROR:
                trace.error(msgSubwooferActivityError);
                m_subwooferActivity->clearError();
                resultSoundMode();
                break;
            case OPERATION_TIMEOUT:
                trace.error(msgSubwooferActivityTimeout);
                m_subwooferActivity->clearError();
                resultSoundMode();
                break;
            default:
                trace.error(msgUndefined, opType);
                break;
            }
        } else {
            trace.error(msgNotConnected);
        }
        break;
    case FUNCTION_CHANGE_SAMPLING_FREQUENCY:
        trace.info(msgChangeSamplingFrequency);
        break;
    case FUNCTION_LEVEL_COMPENSATION:
        trace.info(msgLevelCompensation);
        if (m_state == AMP_CONNECTED) {
            switch (opType) {
            case OPERATION_STATUS:
            case OPERATION_RESULT:
                resultSoundMode();
                break;
            case OPERATION_ERROR:
                trace.error(msgLevelCompensationError);
                m_levelCompensation->clearError();
                resultSoundMode();
                break;
            case OPERATION_TIMEOUT:
                trace.error(msgLevelCompensationTimeout);
                m_levelCompensation->clearError();
                resultSoundMode();
                break;
            default:
                trace.error(msgUndefined, opType);
                break;
            }
        } else {
            trace.error(msgNotConnected);
        }
        break;
    case FUNCTION_MOVING_LENSES_STATE:
        trace.info(msgMovingLensesState);
        if (m_state == AMP_CONNECTED) {
            int lensesState = m_movingLensesState->m_value.intValue();
            switch (opType) {
            case OPERATION_STATUS:
            case OPERATION_RESULT:
                if (m_mixer) {
                    if (lensesState != 0)
                        m_mixer->setLensesState(2);
                    else
                        m_mixer->setLensesState(1);
                }
                break;
            case OPERATION_ERROR:
                trace.error(msgMovingLensesStateError);
                m_movingLensesState->clearError();
                break;
            case OPERATION_TIMEOUT:
                trace.error(msgMovingLensesStateTimeout);
                m_movingLensesState->clearError();
                break;
            default:
                trace.error(msgUndefined, opType);
                break;
            }
        } else {
            trace.error(msgNotConnected);
        }
        break;
    case FUNCTION_LOW_PASS_FILTER_SWITCH:
        trace.info(msgLowPassFilterSwitch);
        if (m_state == AMP_CONNECTED) {
            switch (opType) {
            case OPERATION_STATUS:
            case OPERATION_RESULT:
                statusLowPassFilter(0);
                break;
            case OPERATION_ERROR:
                trace.error(msgLowPassFilterSwitchError);
                m_lowPassFilterSwitch->clearError();
                statusLowPassFilter(0);
                break;
            case OPERATION_TIMEOUT:
                trace.error(msgLowPassFilterSwitchTimeout);
                m_lowPassFilterSwitch->clearError();
                statusLowPassFilter(0);
                break;
            default:
                trace.error(msgUndefined, opType);
                break;
            }
        } else {
            trace.error(msgNotConnected);
        }
        break;
    default:
        trace.error(msgDefault);
        break;
    }
}
