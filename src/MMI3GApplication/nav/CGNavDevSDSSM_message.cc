/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN16CGNavDevTextListC1Ev=0x080642b0 _ZN16CGNavDevTextListD1Ev=0x0804d4b0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"
#include "CGNavDevSDSSM.h"

extern const char s_element[] __asm__("s_098496d4");
extern const char s_receivedSDSPrepareListFilename[] __asm__("s_098496e8");
extern const char s_receivedSDSReleaseList[] __asm__("s_09849710");
extern const char s_eventNotProcessedWithFuncIDCurrentState[] __asm__("s_0984972c");
extern const char s_format[] __asm__("s_09849650");
extern const char s_errorNotProcessedWithFuncIDCurrentState[] __asm__("s_09849680");
extern const CHBTraceInfo traceNavigationTopicSDS __asm__("d_09d0f7e8");

void CGNavDevSDSSM::processMessage(const CGNavDevMessage &message)
{
    CHBTrace trace(&traceNavigationTopicSDS);
    if (message.functionId() == 0xf22) {
        setState(state() & ~(1 << STATE_GETTING_LIST_INFO));
        CGNavDevTextList received;
        controller()->device().lists().listInfo(received);
        CGNavDevTextList texts;
        for (int i = 0; i < received.size(); i++) {
            if (trace.isEnabled(64))
                trace.debug(s_element, i, received.size(), received.at(i).c_str());
            texts.append(received.at(i));
        }
        controller()->responseSDS_GetListInfoResult(0, texts);
        return;
    }
    if (message.functionId() == 0xf20) {
        const CHBString &fileName = controller()->device().functions()->listFile()->fileName().get();
        if (trace.isEnabled(64))
            trace.debug(s_receivedSDSPrepareListFilename, fileName.c_str());
        setState(state() & ~(1 << STATE_PREPARING_LIST_FILE));
        controller()->responseSDS_PrepareListFileResult(0, fileName);
        return;
    }
    if (message.functionId() == 0xf21) {
        if (trace.isEnabled(64))
            trace.debug(s_receivedSDSReleaseList);
        setState(state() & ~(1 << STATE_RELEASING_LIST_FILE));
        controller()->responseSDS_ReleaseListFileResult(0);
        return;
    }
    if (message.functionId() == 0xf23) {
        setState(state() & ~(1 << STATE_TRANSLATING_LIST));
        CGNavDevTextList received;
        controller()->device().lists().translatedList(received);
        CGNavDevTextList texts;
        for (int i = 0; i < received.size(); i++) {
            if (trace.isEnabled(64))
                trace.debug(s_element, i, received.size(), received.at(i).c_str());
            texts.append(received.at(i));
        }
        controller()->responseSDS_TranslateListResult(0, texts);
        return;
    }
    trace.warning(s_eventNotProcessedWithFuncIDCurrentState, mostFunctionName(message.functionId()), message.functionId(), stateText().c_str());
}

void CGNavDevSDSSM::processError(const CGNavDevMessage &message)
{
    CHBTrace trace(&traceNavigationTopicSDS);
    if (message.functionId() == 0xf22) {
        setState(state() & ~(1 << STATE_GETTING_LIST_INFO));
        controller()->responseSDS_GetListInfoResult(2, CGNavDevTextList());
        return;
    }
    if (message.functionId() == 0xf20) {
        setState(state() & ~(1 << STATE_PREPARING_LIST_FILE));
        controller()->responseSDS_PrepareListFileResult(2, s_format);
        return;
    }
    if (message.functionId() == 0xf21) {
        setState(state() & ~(1 << STATE_RELEASING_LIST_FILE));
        controller()->responseSDS_ReleaseListFileResult(2);
        return;
    }
    if (message.functionId() == 0xf23) {
        setState(state() & ~(1 << STATE_TRANSLATING_LIST));
        controller()->responseSDS_TranslateListResult(2, CGNavDevTextList());
        return;
    }
    trace.warning(s_errorNotProcessedWithFuncIDCurrentState, mostFunctionName(message.functionId()), message.functionId(), stateText().c_str());
}
