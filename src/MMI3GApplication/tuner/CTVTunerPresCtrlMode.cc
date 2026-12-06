/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceTVTunerEpg __asm__("d_09d087cc");
extern const CHBTraceInfo traceTVTunerKeyPanel __asm__("d_09d087fc");
extern const CHBTraceInfo traceTVTunerPresetKeyPanel __asm__("d_09d0879c");
extern const char msgEpgModeInvalid[] __asm__("s_09718710");
extern const char msgKeyPanelOn[] __asm__("s_09718454");
extern const char msgKeyPanelOff[] __asm__("s_097184b8");
extern const char msgPresetKeyPanelRequest[] __asm__("s_097188d8");
extern const char msgPresetKeyPanelOn[] __asm__("s_09718904");
extern const char msgPresetKeyPanelOff[] __asm__("s_09718974");


struct CTVTunerOutput {
    void setMode(int mode) __asm__("FUN_0847833c");
    void setKeyPanel(const int *mode) __asm__("FUN_08478304");
    void setPresetKeyPanel(const int *mode) __asm__("FUN_084783f4");
};

class CTVTunerPresCtrl {
public:
    void requestSetEPGMode(const int &mode) __asm__("FUN_089b6d28");
    void requestEnableKeyPanel(const int &enable) __asm__("FUN_089b6ad8");
    void requestEnablePresetKeyPanel(const int &enable) __asm__("FUN_089b6fbc");

private:
    char m_0[0x36c];
    CTVTunerOutput *m_output;
};

void CTVTunerPresCtrl::requestSetEPGMode(const int &mode)
{
    CHBTrace trace(&traceTVTunerEpg);
    switch (mode) {
    case 2:
        m_output->setMode(1);
        break;
    case 1:
        m_output->setMode(0);
        break;
    default:
        trace.info(msgEpgModeInvalid);
        break;
    }
}

void CTVTunerPresCtrl::requestEnableKeyPanel(const int &enable)
{
    CHBTrace trace(&traceTVTunerKeyPanel);
    int mode = 0xff;
    if (enable) {
        trace.info(msgKeyPanelOn);
        mode = 0;
    } else {
        trace.info(msgKeyPanelOff);
        mode = 1;
    }
    if (mode != 0xff)
        m_output->setKeyPanel(&mode);
}

void CTVTunerPresCtrl::requestEnablePresetKeyPanel(const int &enable)
{
    CHBTrace trace(&traceTVTunerPresetKeyPanel);
    trace.info(msgPresetKeyPanelRequest, enable);
    int mode = 0xff;
    if (enable) {
        trace.info(msgPresetKeyPanelOn);
        mode = 0;
    } else {
        trace.info(msgPresetKeyPanelOff);
        mode = 1;
    }
    if (mode != 0xff)
        m_output->setPresetKeyPanel(&mode);
}
