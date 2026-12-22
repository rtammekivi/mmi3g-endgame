/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c getpid=0x0804968c itoa=0x08049e18 strcat=0x0804a8ec __get_errno_ptr=0x0804acc0 */
#include "CMixerControl.h"

extern "C" int getpid();
extern "C" char *itoa(int value, char *buffer, int radix);
extern "C" char *strcat(char *target, const char *source);
extern "C" int *__get_errno_ptr();
int createGraph(const char *device, const char *name, int flags) __asm__("FUN_089f5720");
int setGraphInput(int handle, int channel) __asm__("FUN_089f60c0");

extern const int inputChannels[] __asm__("d_09a3ba28");
extern const CHBTraceInfo traceGraphOpen __asm__("d_09cfb3b4");
extern const CHBTraceInfo traceGraphSetInput __asm__("d_09cfb384");
extern const char sSeparator[] __asm__("d_096384c4");
extern const char sFilename[] __asm__("s_096384c8");
extern const char sErrorCreatingGraph[] __asm__("s_096384d8");
extern const char sNoValidGraph[] __asm__("s_096384fc");
extern const char sErrorSettingInput[] __asm__("s_0963850c");
extern const char sMixer[] __asm__("s_09638904");

int CMixerGraph::open(int index)
{
    CHBTrace trace(&traceGraphOpen);
    char name[20];
    char number[8];
    itoa(getpid(), name, 10);
    strcat(name, sSeparator);
    itoa(index, number, 10);
    strcat(name, number);
    trace.info(sFilename, name);
    m_handle = createGraph(sMixer, name, 0);
    if (m_handle >= 0)
        return 1;
    trace.warning(sErrorCreatingGraph, *__get_errno_ptr());
    return 0;
}

int CMixerGraph::setInput(const CMixerInput &input)
{
    CHBTrace trace(&traceGraphSetInput);
    if (m_handle >= 0) {
        int result = setGraphInput(m_handle, inputChannels[input.m_pin]);
        if (result >= 0) {
            m_8 = input.m_id;
            m_10 = input.m_pin;
            m_c = m_handle;
            return 1;
        }
        trace.warning(sErrorSettingInput, input.m_pin, result, *__get_errno_ptr());
    } else
        trace.warning(sNoValidGraph);
    return 0;
}
