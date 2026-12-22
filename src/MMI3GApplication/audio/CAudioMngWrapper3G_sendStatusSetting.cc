/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceAudioMngWrapper __asm__("d_09cd9120");
extern const char msgStatusSourceInvalid[] __asm__("s_094947bc");

const char *connectionName(const int &connection) __asm__("FUN_0837627c");

enum {
    SETTING_BALANCE = 1,
    SETTING_FADER,
    SETTING_SUBWOOFER = 7,
    SETTING_SURROUND_LEVEL,
    SETTING_VOLUME_LEVEL,
    SETTING_SOUND_SET,
    SETTING_AUDIO_PILOT,
    SETTING_INPUT_GAIN = 13,
    SETTING_SUBWOOFER_ACTIVITY = 20,
    SETTING_BASS,
    SETTING_TREBLE,
    SETTING_SURROUND_ON = 35
};

enum { SPECIFIC_BALANCE, SPECIFIC_FADER, SPECIFIC_BASS, SPECIFIC_TREBLE };

class CAudioStatusDevCtrl {
public:
    void setSpecificSetting(const int &src, const int &setting, const signed char &value) __asm__("FUN_08366330");
    void setAttributeInputGain(const int &src, const short &value) __asm__("FUN_0836641c");
    void setAttributeSubwoofer(const int &src, const short &value) __asm__("FUN_083664fc");
    void setAttributeSubwooferActivity(const int &src, const int &value) __asm__("FUN_083665dc");
    void setAttributeSoundSet(const int &src, const short &value) __asm__("FUN_083666b8");
    void setAttributeAudioPilot(const int &src, const int &value) __asm__("FUN_08366954");
    void setAttributeSurroundLevel(const int &src, const short &value) __asm__("FUN_08366794");
    void setAttributeVolumeLevel(const int &src, const short &value) __asm__("FUN_08366874");
    void setAttributeSurroundOn(const int &src, const int &value) __asm__("FUN_08366a30");
};

class CAudioMngWrapper3G {
public:
    void sendStatusSetting(const int &source, const int &setting, const short &value) __asm__("FUN_08365580");

private:
    int m_0[8];
    CAudioStatusDevCtrl *m_devCtrl;
};

void CAudioMngWrapper3G::sendStatusSetting(const int &source, const int &setting, const short &value)
{
    CHBTrace trace(&traceAudioMngWrapper);
    switch (setting) {
    case SETTING_BALANCE:
        m_devCtrl->setSpecificSetting(source, SPECIFIC_BALANCE, value);
        break;
    case SETTING_FADER:
        m_devCtrl->setSpecificSetting(source, SPECIFIC_FADER, value);
        break;
    case SETTING_BASS:
        m_devCtrl->setSpecificSetting(source, SPECIFIC_BASS, value);
        break;
    case SETTING_TREBLE:
        m_devCtrl->setSpecificSetting(source, SPECIFIC_TREBLE, value);
        break;
    case SETTING_INPUT_GAIN:
        m_devCtrl->setAttributeInputGain(source, value);
        break;
    case SETTING_SUBWOOFER:
        m_devCtrl->setAttributeSubwoofer(source, value);
        break;
    case SETTING_SUBWOOFER_ACTIVITY:
        m_devCtrl->setAttributeSubwooferActivity(source, value != 0);
        break;
    case SETTING_SOUND_SET:
        m_devCtrl->setAttributeSoundSet(source, value);
        break;
    case SETTING_AUDIO_PILOT:
        m_devCtrl->setAttributeAudioPilot(source, value != 0);
        break;
    case SETTING_SURROUND_LEVEL:
        m_devCtrl->setAttributeSurroundLevel(source, value);
        break;
    case SETTING_VOLUME_LEVEL:
        m_devCtrl->setAttributeVolumeLevel(source, value);
        break;
    case SETTING_SURROUND_ON:
        m_devCtrl->setAttributeSurroundOn(source, value != 0);
        break;
    default:
        if (trace.isEnabled(2))
            trace.critical(msgStatusSourceInvalid, connectionName(source));
        break;
    }
}
