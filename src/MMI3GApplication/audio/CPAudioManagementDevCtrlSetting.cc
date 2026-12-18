/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceDevCtrl __asm__("d_09cd9180");
extern const char msgNotAvailable[] __asm__("s_09495450");
extern const char msgInvalidSet[] __asm__("s_0949552c");
extern const char msgGetSubwoofer[] __asm__("s_094955a0");
extern const char msgGetSubwooferInvalid[] __asm__("s_094955d4");
extern const char msgGetSubwooferActivity[] __asm__("s_09495688");
extern const char msgGetSubwooferActivityInvalid[] __asm__("s_094956c4");
extern const char msgGetAudiopilot[] __asm__("s_09495774");
extern const char msgGetAudiopilotInvalid[] __asm__("s_094957a8");
extern const char msgGetSurroundOnOff[] __asm__("s_09495858");
extern const char msgGetSurroundOnOffInvalid[] __asm__("s_09495890");
extern const char msgGetSoundSet[] __asm__("s_09495934");
extern const char msgGetSoundSetInvalid[] __asm__("s_09495968");
extern const char msgGetSurroundLevel[] __asm__("s_09495a14");
extern const char msgGetSurroundLevelInvalid[] __asm__("s_09495a4c");
extern const char msgGetVolumeLevel[] __asm__("s_09495af8");
extern const char msgGetVolumeLevelInvalid[] __asm__("s_09495b30");
extern const char msgSetSubwoofer[] __asm__("s_0949555c");
extern const char msgSetSurroundLevel[] __asm__("s_09495998");
extern const char msgSetSurroundLevelInvalid[] __asm__("s_094959e0");
extern const char msgSetVolumeLevel[] __asm__("s_09495a80");
extern const char msgSetVolumeLevelInvalid[] __asm__("s_09495ac4");
extern const char msgSetSubwooferActivity[] __asm__("s_09495604");
extern const char msgSetSubwooferActivityInvalid[] __asm__("s_09495650");
extern const char msgSetAudiopilot[] __asm__("s_094956fc");
extern const char msgSetAudiopilotInvalid[] __asm__("s_09495740");
extern const char msgSetSurroundOnOff[] __asm__("s_094957dc");
extern const char msgSetSurroundOnOffInvalid[] __asm__("s_09495824");
extern const char msgSetSoundSet[] __asm__("s_094958c4");
extern const char msgSetSoundSetInvalid[] __asm__("s_09495904");
extern const char msgGetSetting[] __asm__("s_094953bc");
extern const char msgGetNotCfg[] __asm__("s_09495400");
extern const char msgSetSetting[] __asm__("s_09495488");
extern const char msgSetNotCfg[] __asm__("s_094954dc");

int findSourceSink(const int &src, const int &sink, int &index) __asm__("FUN_08381d78");

class CAudioManager {
public:
    void getSetting(const int &index, const int &feature) __asm__("FUN_08381120");
    void setSetting(const int &index, const int &feature, const short &value) __asm__("FUN_0838124c");
};

struct CAudioManagerRef {
    char m_pad[24];
    int m_state;
    CAudioManager *m_manager;
};

class CPAudioManagementDevCtrl {
public:
    void requestGetSubwoofer(const int &src, const int &sink) __asm__("FUN_08366dc0");
    void requestGetSubwooferActivity(const int &src, const int &sink) __asm__("FUN_08366f38");
    void requestGetAudiopilot(const int &src, const int &sink) __asm__("FUN_083670b0");
    void requestGetSurroundOnOff(const int &src, const int &sink) __asm__("FUN_08367228");
    void requestGetSoundSet(const int &src, const int &sink) __asm__("FUN_083673a0");
    void requestGetSurroundLevel(const int &src, const int &sink) __asm__("FUN_0836751c");
    void requestGetVolumeLevel(const int &src, const int &sink) __asm__("FUN_08367698");
    void requestSetSubwoofer(const int &src, const int &sink, const unsigned char &value) __asm__("FUN_08366cf8");
    void requestSetSurroundLevel(const int &src, const int &sink, const unsigned char &value) __asm__("FUN_08367454");
    void requestSetVolumeLevel(const int &src, const int &sink, const unsigned char &value) __asm__("FUN_083675d0");
    void requestSetSubwooferActivity(const int &src, const int &sink, const int &value) __asm__("FUN_08366e74");
    void requestSetAudiopilot(const int &src, const int &sink, const int &value) __asm__("FUN_08366fec");
    void requestSetSurroundOnOff(const int &src, const int &sink, const int &value) __asm__("FUN_08367164");
    void requestSetSoundSet(const int &src, const int &sink, const int &value) __asm__("FUN_083672dc");
    void requestGetSetting(const int &src, const int &sink, const int &settingType) __asm__("FUN_08366b0c");
    void requestSetSetting(const int &src, const int &sink, const int &settingType, const short &value) __asm__("FUN_08366bf4");

private:
    char m_pad[0x17c];
    CAudioManagerRef m_audio;
};

void CPAudioManagementDevCtrl::requestGetSubwoofer(const int &src, const int &sink)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgGetSubwoofer);
    int index = -1;
    if (findSourceSink(src, sink, index)) {
        if (m_audio.m_state == 1) {
            if (m_audio.m_manager) {
                int feature = 7;
                m_audio.m_manager->getSetting(index, feature);
            }
        } else {
            trace.warning(msgNotAvailable);
        }
    } else {
        trace.error(msgGetSubwooferInvalid);
    }
}

void CPAudioManagementDevCtrl::requestGetSubwooferActivity(const int &src, const int &sink)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgGetSubwooferActivity);
    int index = -1;
    if (findSourceSink(src, sink, index)) {
        if (m_audio.m_state == 1) {
            if (m_audio.m_manager) {
                int feature = 20;
                m_audio.m_manager->getSetting(index, feature);
            }
        } else {
            trace.warning(msgNotAvailable);
        }
    } else {
        trace.error(msgGetSubwooferActivityInvalid);
    }
}

void CPAudioManagementDevCtrl::requestGetAudiopilot(const int &src, const int &sink)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgGetAudiopilot);
    int index = -1;
    if (findSourceSink(src, sink, index)) {
        if (m_audio.m_state == 1) {
            if (m_audio.m_manager) {
                int feature = 11;
                m_audio.m_manager->getSetting(index, feature);
            }
        } else {
            trace.warning(msgNotAvailable);
        }
    } else {
        trace.error(msgGetAudiopilotInvalid);
    }
}

void CPAudioManagementDevCtrl::requestGetSurroundOnOff(const int &src, const int &sink)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgGetSurroundOnOff);
    int index = -1;
    if (findSourceSink(src, sink, index)) {
        if (m_audio.m_state == 1) {
            if (m_audio.m_manager) {
                int feature = 35;
                m_audio.m_manager->getSetting(index, feature);
            }
        } else {
            trace.warning(msgNotAvailable);
        }
    } else {
        trace.error(msgGetSurroundOnOffInvalid);
    }
}

void CPAudioManagementDevCtrl::requestGetSoundSet(const int &src, const int &sink)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgGetSoundSet);
    int index = -1;
    if (findSourceSink(src, sink, index)) {
        if (m_audio.m_state == 1) {
            if (m_audio.m_manager) {
                int feature = 10;
                m_audio.m_manager->getSetting(index, feature);
            }
        } else {
            trace.warning(msgNotAvailable);
        }
    } else {
        trace.error(msgGetSoundSetInvalid);
    }
}

void CPAudioManagementDevCtrl::requestGetSurroundLevel(const int &src, const int &sink)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgGetSurroundLevel);
    int index = -1;
    if (findSourceSink(src, sink, index)) {
        if (m_audio.m_state == 1) {
            if (m_audio.m_manager) {
                int feature = 8;
                m_audio.m_manager->getSetting(index, feature);
            }
        } else {
            trace.warning(msgNotAvailable);
        }
    } else {
        trace.error(msgGetSurroundLevelInvalid);
    }
}

void CPAudioManagementDevCtrl::requestGetVolumeLevel(const int &src, const int &sink)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgGetVolumeLevel);
    int index = -1;
    if (findSourceSink(src, sink, index)) {
        if (m_audio.m_state == 1) {
            if (m_audio.m_manager) {
                int feature = 9;
                m_audio.m_manager->getSetting(index, feature);
            }
        } else {
            trace.warning(msgNotAvailable);
        }
    } else {
        trace.error(msgGetVolumeLevelInvalid);
    }
}

void CPAudioManagementDevCtrl::requestSetSubwoofer(const int &src, const int &sink, const unsigned char &value)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgSetSubwoofer, value);
    int index = -1;
    int feature;
    if (findSourceSink(src, sink, index)) {
        if (m_audio.m_state == 1) {
            if (m_audio.m_manager) {
                feature = 7;
                m_audio.m_manager->setSetting(index, feature, (short)value);
            }
        } else {
            trace.warning(msgNotAvailable);
        }
    } else {
        trace.error(msgInvalidSet);
    }
}

void CPAudioManagementDevCtrl::requestSetSurroundLevel(const int &src, const int &sink, const unsigned char &value)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgSetSurroundLevel, value);
    int index = -1;
    int feature;
    if (findSourceSink(src, sink, index)) {
        if (m_audio.m_state == 1) {
            if (m_audio.m_manager) {
                feature = 8;
                m_audio.m_manager->setSetting(index, feature, (short)value);
            }
        } else {
            trace.warning(msgNotAvailable);
        }
    } else {
        trace.error(msgSetSurroundLevelInvalid);
    }
}

void CPAudioManagementDevCtrl::requestSetVolumeLevel(const int &src, const int &sink, const unsigned char &value)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgSetVolumeLevel, value);
    int index = -1;
    int feature;
    if (findSourceSink(src, sink, index)) {
        if (m_audio.m_state == 1) {
            if (m_audio.m_manager) {
                feature = 9;
                m_audio.m_manager->setSetting(index, feature, (short)value);
            }
        } else {
            trace.warning(msgNotAvailable);
        }
    } else {
        trace.error(msgSetVolumeLevelInvalid);
    }
}

void CPAudioManagementDevCtrl::requestSetSubwooferActivity(const int &src, const int &sink, const int &value)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgSetSubwooferActivity, value);
    int index = -1;
    int feature;
    if (findSourceSink(src, sink, index)) {
        if (m_audio.m_state == 1) {
            if (m_audio.m_manager) {
                feature = 20;
                m_audio.m_manager->setSetting(index, feature, (short)value);
            }
        } else {
            trace.warning(msgNotAvailable);
        }
    } else {
        trace.error(msgSetSubwooferActivityInvalid);
    }
}

void CPAudioManagementDevCtrl::requestSetAudiopilot(const int &src, const int &sink, const int &value)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgSetAudiopilot, value);
    int index = -1;
    int feature;
    if (findSourceSink(src, sink, index)) {
        if (m_audio.m_state == 1) {
            if (m_audio.m_manager) {
                feature = 11;
                m_audio.m_manager->setSetting(index, feature, (short)value);
            }
        } else {
            trace.warning(msgNotAvailable);
        }
    } else {
        trace.error(msgSetAudiopilotInvalid);
    }
}

void CPAudioManagementDevCtrl::requestSetSurroundOnOff(const int &src, const int &sink, const int &value)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgSetSurroundOnOff, value);
    int index = -1;
    int feature;
    if (findSourceSink(src, sink, index)) {
        if (m_audio.m_state == 1) {
            if (m_audio.m_manager) {
                feature = 35;
                m_audio.m_manager->setSetting(index, feature, (short)value);
            }
        } else {
            trace.warning(msgNotAvailable);
        }
    } else {
        trace.error(msgSetSurroundOnOffInvalid);
    }
}

void CPAudioManagementDevCtrl::requestSetSoundSet(const int &src, const int &sink, const int &value)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgSetSoundSet, value);
    int index = -1;
    int feature;
    if (findSourceSink(src, sink, index)) {
        if (m_audio.m_state == 1) {
            if (m_audio.m_manager) {
                feature = 10;
                m_audio.m_manager->setSetting(index, feature, (short)value);
            }
        } else {
            trace.warning(msgNotAvailable);
        }
    } else {
        trace.error(msgSetSoundSetInvalid);
    }
}

void CPAudioManagementDevCtrl::requestGetSetting(const int &src, const int &sink, const int &settingType)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgGetSetting, settingType);
    int setting = 0x3ff;
    int index = -1;
    switch (settingType) {
    case 0: setting = 1; break;
    case 1: setting = 2; break;
    case 2: setting = 21; break;
    case 3: setting = 22; break;
    default: trace.error(msgGetNotCfg, settingType); break;
    }
    if (findSourceSink(src, sink, index)) {
        if (m_audio.m_state == 1) {
            if (m_audio.m_manager)
                m_audio.m_manager->getSetting(index, setting);
        } else {
            trace.warning(msgNotAvailable);
        }
    }
}

void CPAudioManagementDevCtrl::requestSetSetting(const int &src, const int &sink, const int &settingType, const short &value)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgSetSetting, settingType, value);
    int setting = 0x3ff;
    int index = -1;
    switch (settingType) {
    case 0: setting = 1; break;
    case 1: setting = 2; break;
    case 2: setting = 21; break;
    case 3: setting = 22; break;
    default: trace.error(msgSetNotCfg, settingType); break;
    }
    if (findSourceSink(src, sink, index)) {
        if (m_audio.m_state == 1) {
            if (m_audio.m_manager)
                m_audio.m_manager->setSetting(index, setting, value);
        } else {
            trace.warning(msgNotAvailable);
        }
    } else {
        trace.error(msgInvalidSet);
    }
}
