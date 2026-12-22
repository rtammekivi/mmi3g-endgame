/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CAudioAttributeSC1Ev=0x08392bb6 _ZN16CAudioAttributeSD1Ev=0x08392bf6 _ZN16CAudioAttributeIC1Ev=0x08392c04 _ZN16CAudioAttributeID1Ev=0x08392c3a _ZN23CAudioAttributeSoundSetC1Ev=0x08392c48 _ZN23CAudioAttributeSoundSetD1Ev=0x08392c7e _ZN22CAudioAttributeSettingC1Ev=0x08392b60 _ZN22CAudioAttributeSettingD1Ev=0x08392ba8 */
#include "CHBTrace.h"

extern const CHBTraceInfo traceDevCtrl __asm__("d_09cd9180");
extern const char msgInputGainNoSource[] __asm__("s_09494d78");
extern const char msgInputGainNoMapping[] __asm__("s_09494db4");
extern const char msgInputGain[] __asm__("s_09494df8");
extern const char msgSubwooferNoSource[] __asm__("s_09494e3c");
extern const char msgSubwooferNoMapping[] __asm__("s_09494e78");
extern const char msgSubwoofer[] __asm__("s_09494ebc");
extern const char msgSurroundLevelNoSource[] __asm__("s_0949509c");
extern const char msgSurroundLevelNoMapping[] __asm__("s_094950dc");
extern const char msgSurroundLevel[] __asm__("s_09495124");
extern const char msgVolumeLevelNoSource[] __asm__("s_0949516c");
extern const char msgVolumeLevelNoMapping[] __asm__("s_094951a8");
extern const char msgVolumeLevel[] __asm__("s_094951ec");
extern const char msgSubwooferActivityNoSource[] __asm__("s_09494f00");
extern const char msgSubwooferActivityNoMapping[] __asm__("s_09494f44");
extern const char msgSubwooferActivity[] __asm__("s_09494f90");
extern const char msgAudioPilotNoSource[] __asm__("s_09495234");
extern const char msgAudioPilotNoMapping[] __asm__("s_09495270");
extern const char msgAudioPilot[] __asm__("s_094952b4");
extern const char msgSurroundOnNoSource[] __asm__("s_094952f8");
extern const char msgSurroundOnNoMapping[] __asm__("s_09495334");
extern const char msgSurroundOn[] __asm__("s_09495378");
extern const char msgSoundSetNoSource[] __asm__("s_09494fdc");
extern const char msgSoundSetNoMapping[] __asm__("s_09495018");
extern const char msgSoundSet[] __asm__("s_09495058");
extern const char msgSpecificSettingNoSource[] __asm__("s_09494cb8");
extern const char msgSpecificSettingNoMapping[] __asm__("s_09494cf0");
extern const char msgSpecificSetting[] __asm__("s_09494d30");

const char *sourceName(int source) __asm__("FUN_083816d8");
const char *sinkName(int sink) __asm__("FUN_08381cb0");
int findMapping(const int &src, int &source, int &sink) __asm__("FUN_08381e10");

struct CAudioAttributeS {
    CAudioAttributeS();
    ~CAudioAttributeS();
    int m_source;
    int m_sink;
    short m_value;
};

struct CAudioAttributeI {
    CAudioAttributeI();
    ~CAudioAttributeI();
    int m_source;
    int m_sink;
    int m_value;
};

struct CAudioAttributeSoundSet {
    CAudioAttributeSoundSet();
    ~CAudioAttributeSoundSet();
    int m_source;
    int m_sink;
    int m_value;
};

struct CAudioAttributeSetting {
    CAudioAttributeSetting();
    ~CAudioAttributeSetting();
    int m_source;
    int m_sink;
    int m_setting;
    short m_value;
};

class CPAudioManagementDevCtrl {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void sendSpecificSetting(const CAudioAttributeSetting &a);
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void sendInputGain(const CAudioAttributeS &a);
    virtual void sendAudioPilot(const CAudioAttributeI &a);
    virtual void sendSoundSet(const CAudioAttributeSoundSet &a);
    virtual void sendSubwoofer(const CAudioAttributeS &a);
    virtual void sendSubwooferActivity(const CAudioAttributeI &a);
    virtual void sendSurroundLevel(const CAudioAttributeS &a);
    virtual void sendVolumeLevel(const CAudioAttributeS &a);
    virtual void sendSurroundOn(const CAudioAttributeI &a);

    void setAttributeInputGain(const int &src, const short &value) __asm__("FUN_0836641c");
    void setAttributeSubwoofer(const int &src, const short &value) __asm__("FUN_083664fc");
    void setAttributeSurroundLevel(const int &src, const short &value) __asm__("FUN_08366794");
    void setAttributeVolumeLevel(const int &src, const short &value) __asm__("FUN_08366874");
    void setAttributeSubwooferActivity(const int &src, const int &value) __asm__("FUN_083665dc");
    void setAttributeAudioPilot(const int &src, const int &value) __asm__("FUN_08366954");
    void setAttributeSurroundOn(const int &src, const int &value) __asm__("FUN_08366a30");
    void setAttributeSoundSet(const int &src, const short &value) __asm__("FUN_083666b8");
    void setSpecificSetting(const int &src, const int &setting, const signed char &value) __asm__("FUN_08366330");
};

void CPAudioManagementDevCtrl::setAttributeInputGain(const int &src, const short &value)
{
    CHBTrace trace(&traceDevCtrl);
    CAudioAttributeS attr;
    attr.m_source = -2;
    attr.m_sink = -2;
    attr.m_value = value;
    if (src == -1)
        trace.warning(msgInputGainNoSource);
    else if (!findMapping(src, attr.m_source, attr.m_sink))
        trace.warning(msgInputGainNoMapping);
    trace.info(msgInputGain, sourceName(attr.m_source), sinkName(attr.m_sink), value);
    sendInputGain(attr);
}

void CPAudioManagementDevCtrl::setAttributeSubwoofer(const int &src, const short &value)
{
    CHBTrace trace(&traceDevCtrl);
    CAudioAttributeS attr;
    attr.m_source = -2;
    attr.m_sink = -2;
    attr.m_value = value;
    if (src == -1)
        trace.warning(msgSubwooferNoSource);
    else if (!findMapping(src, attr.m_source, attr.m_sink))
        trace.warning(msgSubwooferNoMapping);
    trace.info(msgSubwoofer, sourceName(attr.m_source), sinkName(attr.m_sink), value);
    sendSubwoofer(attr);
}

void CPAudioManagementDevCtrl::setAttributeSurroundLevel(const int &src, const short &value)
{
    CHBTrace trace(&traceDevCtrl);
    CAudioAttributeS attr;
    attr.m_source = -2;
    attr.m_sink = -2;
    attr.m_value = value;
    if (src == -1)
        trace.warning(msgSurroundLevelNoSource);
    else if (!findMapping(src, attr.m_source, attr.m_sink))
        trace.warning(msgSurroundLevelNoMapping);
    trace.info(msgSurroundLevel, sourceName(attr.m_source), sinkName(attr.m_sink), value);
    sendSurroundLevel(attr);
}

void CPAudioManagementDevCtrl::setAttributeVolumeLevel(const int &src, const short &value)
{
    CHBTrace trace(&traceDevCtrl);
    CAudioAttributeS attr;
    attr.m_source = -2;
    attr.m_sink = -2;
    attr.m_value = value;
    if (src == -1)
        trace.warning(msgVolumeLevelNoSource);
    else if (!findMapping(src, attr.m_source, attr.m_sink))
        trace.warning(msgVolumeLevelNoMapping);
    trace.info(msgVolumeLevel, sourceName(attr.m_source), sinkName(attr.m_sink), value);
    sendVolumeLevel(attr);
}

void CPAudioManagementDevCtrl::setAttributeSubwooferActivity(const int &src, const int &value)
{
    CHBTrace trace(&traceDevCtrl);
    CAudioAttributeI attr;
    attr.m_source = -2;
    attr.m_sink = -2;
    attr.m_value = value;
    if (src == -1)
        trace.warning(msgSubwooferActivityNoSource);
    else if (!findMapping(src, attr.m_source, attr.m_sink))
        trace.warning(msgSubwooferActivityNoMapping);
    trace.info(msgSubwooferActivity, sourceName(attr.m_source), sinkName(attr.m_sink), value);
    sendSubwooferActivity(attr);
}

void CPAudioManagementDevCtrl::setAttributeAudioPilot(const int &src, const int &value)
{
    CHBTrace trace(&traceDevCtrl);
    CAudioAttributeI attr;
    attr.m_source = -2;
    attr.m_sink = -2;
    attr.m_value = value;
    if (src == -1)
        trace.warning(msgAudioPilotNoSource);
    else if (!findMapping(src, attr.m_source, attr.m_sink))
        trace.warning(msgAudioPilotNoMapping);
    trace.info(msgAudioPilot, sourceName(attr.m_source), sinkName(attr.m_sink), value);
    sendAudioPilot(attr);
}

void CPAudioManagementDevCtrl::setAttributeSurroundOn(const int &src, const int &value)
{
    CHBTrace trace(&traceDevCtrl);
    CAudioAttributeI attr;
    attr.m_source = -2;
    attr.m_sink = -2;
    attr.m_value = value;
    if (src == -1)
        trace.warning(msgSurroundOnNoSource);
    else if (!findMapping(src, attr.m_source, attr.m_sink))
        trace.warning(msgSurroundOnNoMapping);
    trace.info(msgSurroundOn, sourceName(attr.m_source), sinkName(attr.m_sink), value);
    sendSurroundOn(attr);
}

void CPAudioManagementDevCtrl::setAttributeSoundSet(const int &src, const short &value)
{
    CHBTrace trace(&traceDevCtrl);
    CAudioAttributeSoundSet attr;
    attr.m_source = -2;
    attr.m_sink = -2;
    attr.m_value = value;
    if (src == -1)
        trace.warning(msgSoundSetNoSource);
    else if (!findMapping(src, attr.m_source, attr.m_sink))
        trace.warning(msgSoundSetNoMapping);
    trace.info(msgSoundSet, sourceName(attr.m_source), sinkName(attr.m_sink), value);
    sendSoundSet(attr);
}

void CPAudioManagementDevCtrl::setSpecificSetting(const int &src, const int &setting, const signed char &value)
{
    CHBTrace trace(&traceDevCtrl);
    CAudioAttributeSetting attr;
    attr.m_source = -2;
    attr.m_sink = -2;
    attr.m_setting = setting;
    attr.m_value = value;
    if (src == -1)
        trace.warning(msgSpecificSettingNoSource);
    else if (!findMapping(src, attr.m_source, attr.m_sink))
        trace.warning(msgSpecificSettingNoMapping);
    trace.info(msgSpecificSetting, sourceName(attr.m_source), sinkName(attr.m_sink), setting, value);
    sendSpecificSetting(attr);
}
