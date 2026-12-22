/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CMixerOutputC1Ev=0x087ed6bc _ZN11CMixerInputC1Eii=0x087f3828 _ZN11CMixerInputD1Ev=0x087f3818 _ZN11CMixerGraphC1Ev=0x087f3850 _ZTV13CMixerControl=0x09634808 _ZN13CMixerControlC1Ev=0x087ed6d4 */
#include "CMixerControl.h"

struct CConsoleCommand;
struct CConsoleArg;
void getArgInt(const CConsoleCommand *command, const CConsoleArg *argument, int *value) __asm__("FUN_0807c07c");
int testConnectMixer() __asm__("FUN_087edb68");

extern CMixerControl *mixerControl __asm__("d_09a39d48");
extern const char *const outputNames[] __asm__("d_09a39d4c");
extern const char *const inputNames[] __asm__("d_09a39d68");
extern const CConsoleCommand commandTestConnect __asm__("d_09cfb26c");
extern const CConsoleArg argumentInput __asm__("d_09cfb25c");
extern const CConsoleArg argumentOutput __asm__("d_09cfb24c");
extern const CHBTraceInfo traceMixerControlCtor __asm__("d_09cfb2dc");
extern const CHBTraceInfo traceMixerControlSetDelay __asm__("d_09cfb2b8");
extern const CHBTraceInfo traceMixerControlTestConnect __asm__("d_09cfb2a0");
extern const char sUsingGraphWithInputSettingDelay[] __asm__("s_09634990");
extern const char sErrorSettingDelay[] __asm__("s_096349c0");
extern const char sConnectingInputWithOutput[] __asm__("s_096349d4");
extern const char sInvalidInputOrOutputSpecification[] __asm__("s_096349f8");
extern const char sMixerControlNotAvailable[] __asm__("s_09634a20");

CMixerControl::CMixerControl()
{
    CHBTrace trace(&traceMixerControlCtor);
    for (int i = 0; i <= 4; i++)
        m_graphs[i].open(i);
    m_graphs[0].setInput(CMixerInput(4, 0));
    m_graphs[1].setInput(CMixerInput(4, 1));
    m_graphs[2].setInput(CMixerInput(5, 2));
    m_graphs[3].setInput(CMixerInput(5, 3));
    m_graphs[4].setInput(CMixerInput(6, 4));
    if (mixerControl == 0)
        mixerControl = this;
}

int CMixerControl::setDelay(const unsigned input, const int delay)
{
    CHBTrace trace(&traceMixerControlSetDelay);
    if (input <= 4) {
        CMixerGraph *graph = &m_graphs[input];
        trace.info(sUsingGraphWithInputSettingDelay, inputNames[input], delay);
        if (graph->setDelay(delay) != 1) {
            trace.warning(sErrorSettingDelay);
            return 1;
        }
        return 0;
    }
    return 0;
}

int testConnectMixer()
{
    CHBTrace trace(&traceMixerControlTestConnect);
    int input = 0;
    int output = 0;
    getArgInt(&commandTestConnect, &argumentInput, &input);
    getArgInt(&commandTestConnect, &argumentOutput, &output);
    if (mixerControl != 0) {
        if (unsigned(input) <= 4 && output >= 0 && output <= 6) {
            trace.info(sConnectingInputWithOutput, inputNames[input], outputNames[output]);
            mixerControl->connect(input, output, 0, 0);
        } else {
            trace.info(sInvalidInputOrOutputSpecification);
        }
    } else {
        trace.info(sMixerControlNotAvailable);
    }
    return 0;
}
