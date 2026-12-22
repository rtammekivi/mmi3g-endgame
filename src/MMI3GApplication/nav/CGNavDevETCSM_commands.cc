/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"
#include "CGNavDevETCSM.h"

extern const char s_setMetricSystemTo[] __asm__("s_0984b5ec");
extern const char s_triggerCommandCalled[] __asm__("s_0984b604");
extern const char s_acline[] __asm__("s_0984b6b8");
extern const char s_setACLineCommandCalled[] __asm__("s_0984b6c0");
extern const char s_setDemoModeToUseSODemo[] __asm__("s_0984b6e0");
extern const char s_sSD1[] __asm__("s_0984b704");
extern const char s_mDM1[] __asm__("s_0984b70c");
extern const char s_sSD0[] __asm__("s_0984b714");
extern const char s_mDM0[] __asm__("s_0984b71c");
extern const char s_canTSetDemoModePreviousSetStillPending[] __asm__("s_0984b724");
extern const CHBTraceInfo traceNavigationTopicETC __asm__("d_09d0f83c");

void CGNavDevETCSM::setMetricSystem(const int &metricSystem)
{
    CHBTrace trace(&traceNavigationTopicETC);
    if (trace.isEnabled(64))
        trace.debug(s_setMetricSystemTo, metricSystem);
    controller()->notifications().setMetricSystem(metricSystem);
}

void CGNavDevETCSM::triggerCommand(const unsigned short &command, const unsigned short &parameter, const CHBString &text)
{
    CHBTrace trace(&traceNavigationTopicETC);
    if (trace.isEnabled(64))
        trace.debug(s_triggerCommandCalled, command, parameter, text.c_str());
    controller()->device().functions()->triggerCommand()->setCommand(command);
    controller()->device().functions()->triggerCommand()->setParameter(parameter);
    controller()->device().functions()->triggerCommand()->setText(text);
    controller()->device().functions()->triggerCommand()->prepare();
    controller()->device().functions()->triggerCommand()->send();
}

unsigned short CGNavDevETCSM::sendACLineCommand(const CHBString &command)
{
    CHBTrace trace(&traceNavigationTopicETC);
    CHBString text(CHBString(s_acline) += command);
    unsigned short handle = 0;
    controller()->notifications().sendCommand(handle, text);
    m_command = command;
    return handle;
}

void CGNavDevETCSM::setACLineCommand(const CHBString &command)
{
    CHBTrace trace(&traceNavigationTopicETC);
    if (trace.isEnabled(64))
        trace.debug(s_setACLineCommandCalled, command.c_str());
    m_commandHandle = sendACLineCommand(command);
}

void CGNavDevETCSM::setDemoMode(int isOn, int useSpeechOutput)
{
    CHBTrace trace(&traceNavigationTopicETC);
    if (!(((unsigned)state() >> STATE_SETTING_DEMO_MODE) & 1)) {
        if (trace.isEnabled(64))
            trace.debug(s_setDemoModeToUseSODemo, isOn, useSpeechOutput);
        if (isOn) {
            if (useSpeechOutput)
                m_demoModeHandle = sendACLineCommand(CHBString(s_sSD1));
            else
            m_demoModeHandle = sendACLineCommand(CHBString(s_mDM1));
        } else {
            if (useSpeechOutput)
                m_demoModeHandle = sendACLineCommand(CHBString(s_sSD0));
            else
            m_demoModeHandle = sendACLineCommand(CHBString(s_mDM0));
        }
        setState(state() | (1 << STATE_SETTING_DEMO_MODE));
        m_isDemoModeOn = isOn;
    } else {
        trace.warning(s_canTSetDemoModePreviousSetStillPending);
    }
}
