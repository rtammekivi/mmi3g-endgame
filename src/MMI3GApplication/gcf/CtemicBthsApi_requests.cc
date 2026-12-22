/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZN12CtemicGcfRefC1EP9GCFStruct=0x08fd14c4 */
#include "CtemicBthsApi.h"

extern const CHBTraceInfo traceOnReadOperatorList __asm__("d_09d787f8");
extern const CHBTraceInfo traceOnSetSimState __asm__("d_09d78828");
extern const CHBTraceInfo traceOnSelectNetworkOperator __asm__("d_09d78870");
extern const CHBTraceInfo traceOnMicMuteOnOff __asm__("d_09d78924");
extern const CHBTraceInfo traceOnSetCradleState __asm__("d_09d78c78");
extern const CHBTraceInfo traceOnMemoryDial __asm__("d_09d78cd8");
extern const CHBTraceInfo traceOnSendDTMF __asm__("d_09d78cf0");
extern const CHBTraceInfo traceOnHandsFreeOnOff __asm__("d_09d78cfc");
extern const CHBTraceInfo traceOnHangupCall __asm__("d_09d78d14");
extern const CHBTraceInfo traceOnEmergency __asm__("d_09d78d2c");
extern const CHBTraceInfo traceOnDialNumber __asm__("d_09d78d44");

extern const char sSelectNetworkAuto[] __asm__("s_099611f0");
extern const char sSelectNetworkManu[] __asm__("s_09961204");
extern const char sOnSelectNetworkOperatorGcfStructIsNull[] __asm__("s_099637ac");
extern const char sMode[] __asm__("s_099637ec");
extern const char sOnSelectNetworkOperatorNotAbleToParseMode[] __asm__("s_099637f4");
extern const char sCode[] __asm__("s_09963838");
extern const char sOnSelectNetworkOperatorNotAbleToParseCode[] __asm__("s_09963840");
extern const char sOnSelectNetworkOperatorUnknownMode[] __asm__("s_09963884");
extern const char sOnSelectNetworkOperatorCallbackDoesNotWorkedCorrect[] __asm__("s_099638c0");
extern const char sOnReadOperatorListGcfStructIsNull[] __asm__("s_0996390c");
extern const char sMaxCount[] __asm__("s_09963944");
extern const char sOnReadOperatorListNotAbleToParseMessage[] __asm__("s_09963950");
extern const char sOnReadOperatorListCallbackDoesNotWorkedCorrect[] __asm__("s_09963990");
extern const char sOnDialNumberGcfStructIsNull[] __asm__("s_09963b2c");
extern const char sNumber[] __asm__("s_09963b60");
extern const char sOnDialNumberNotAbleToParseMessage[] __asm__("s_09963b68");
extern const char sName[] __asm__("s_09963ba4");
extern const char sOnDialNumberCallbackDoesNotWorkedCorrect[] __asm__("s_09963bac");
extern const char sOnEmergencyGcfStructIsNull[] __asm__("s_09963c24");
extern const char sOnEmergencyCallbackDoesNotWorkedCorrect[] __asm__("s_09963c58");
extern const char sOnSetCradleStateGcfStructIsNull[] __asm__("s_09963cd0");
extern const char sCradleState[] __asm__("s_09963d08");
extern const char sOnSetCradleStateNotAbleToParseMessage[] __asm__("s_09963d18");
extern const char sCradlestateUndefined[] __asm__("s_09963d58");
extern const char sCradlestateNotConnected[] __asm__("s_09963d70");
extern const char sCradlestateConnected[] __asm__("s_09963d8c");
extern const char sCradlestateAttached[] __asm__("s_09963da4");
extern const char sOnSetCradleStateUnknownHandsfreeMode[] __asm__("s_09963dbc");
extern const char sOnSetCradleStateCallbackDoesNotWorkedCorrect[] __asm__("s_09963dfc");
extern const char sOnHandsFreeOnOffGcfStructIsNull[] __asm__("s_09963e40");
extern const char sOnHandsFreeOnOffNotAbleToParseMessage[] __asm__("s_09963e78");
extern const char sHandsfreeOn[] __asm__("s_09963eb8");
extern const char sHandsfreeOff[] __asm__("s_09963ec8");
extern const char sHandsfreeOffOther[] __asm__("s_09963ed8");
extern const char sOnHandsFreeOnOffUnknownHandsfreeMode[] __asm__("s_09963eec");
extern const char sOnHandsFreeOnOffCallbackDoesNotWorkedCorrect[] __asm__("s_09963f2c");
extern const char sOnMicMuteOnOffGcfStructIsNull[] __asm__("s_09963f70");
extern const char sOnMicMuteOnOffNotAbleToParseMessage[] __asm__("s_09963fa4");
extern const char sMicMuteOn[] __asm__("s_09963fe0");
extern const char sMicMuteOff[] __asm__("s_09963fec");
extern const char sOnMicMuteOnOffUnknownMicMuteMode[] __asm__("s_09963ffc");
extern const char sOnMicMuteOnOffCallbackDoesNotWorkedCorrect[] __asm__("s_09964038");
extern const char sOnHangupCallGcfStructIsNull[] __asm__("s_0996407c");
extern const char sOnHangupCallNotAbleToParseMessage[] __asm__("s_099640b0");
extern const char sOnHangupCallCallbackDoesNotWorkedCorrect[] __asm__("s_099640ec");
extern const char sOnSendDTMFGcfStructIsNull[] __asm__("s_099641f4");
extern const char sSequence[] __asm__("s_09964224");
extern const char sOnSendDTMFNotAbleToParseMessage[] __asm__("s_09964230");
extern const char sOnSendDTMFCallbackDoesNotWorkedCorrect[] __asm__("s_09964268");
extern const char sOnMemoryDialGcfStructIsNull[] __asm__("s_099646b0");
extern const char sIndex[] __asm__("s_099646e4");
extern const char sOnMemoryDialNotAbleToParseMessage[] __asm__("s_099646ec");
extern const char sOnMemoryDialCallbackDoesNotWorkedCorrect[] __asm__("s_09964728");
extern const char sOnSetSimStateGcfStructIsNull[] __asm__("s_09964968");
extern const char sSimState[] __asm__("s_0996499c");
extern const char sOnSetSimStateNotAbleToParseMessage[] __asm__("s_099649a8");
extern const char sSimstateNoSim[] __asm__("s_099649e4");
extern const char sSimstateInserted[] __asm__("s_099649f4");
extern const char sOnSetSimStateUnknownState[] __asm__("s_09964a08");
extern const char sOnSetSimStateCallbackDoesNotWorkedCorrect[] __asm__("s_09964a3c");

void CtemicBthsApi::onSelectNetworkOperator(BTHSAPI_CB_IF *callback, GCFStruct *gcf)
{
    int manual = 0;
    char *code = 0;
    char *mode = 0;
    CHBTrace trace(&traceOnSelectNetworkOperator);
    if (callback) {
        if (!gcf)
            trace.error(sOnSelectNetworkOperatorGcfStructIsNull);
        else if (GCFStruct_GetString(gcf, sMode, &mode))
            trace.error(sOnSelectNetworkOperatorNotAbleToParseMode);
        else if (GCFStruct_GetString(gcf, sCode, &code))
            trace.error(sOnSelectNetworkOperatorNotAbleToParseCode);
        else {
            if (StarRec_PAL_strcmp(mode, sSelectNetworkAuto)) {
                if (!StarRec_PAL_strcmp(mode, sSelectNetworkManu))
                    manual = 1;
                else
                    trace.info(sOnSelectNetworkOperatorUnknownMode, mode);
            }
            int failed = callback->onSelectNetworkOperator(manual, code, new CtemicGcfRef(gcf)) ^ 1;
            if (failed)
                trace.error(sOnSelectNetworkOperatorCallbackDoesNotWorkedCorrect);
        }
    }
}

void CtemicBthsApi::onReadOperatorList(BTHSAPI_CB_IF *callback, GCFStruct *gcf)
{
    CHBTrace trace(&traceOnReadOperatorList);
    int *maxCount = 0;
    if (callback) {
        if (!gcf)
            trace.error(sOnReadOperatorListGcfStructIsNull);
        else if (GCFStruct_GetInteger(gcf, sMaxCount, &maxCount))
            trace.error(sOnReadOperatorListNotAbleToParseMessage);
        else if (callback->onReadOperatorList(*maxCount, new CtemicGcfRef(gcf)) != 1)
            trace.error(sOnReadOperatorListCallbackDoesNotWorkedCorrect);
    }
}

void CtemicBthsApi::onDialNumber(BTHSAPI_CB_IF *callback, GCFStruct *gcf)
{
    char *number = 0;
    char *name = 0;
    CHBTrace trace(&traceOnDialNumber);
    if (callback) {
        if (!gcf)
            trace.error(sOnDialNumberGcfStructIsNull);
        else if (GCFStruct_GetString(gcf, sNumber, &number))
            trace.error(sOnDialNumberNotAbleToParseMessage);
        else if (GCFStruct_GetString(gcf, sName, &name)) {
            int failed = callback->onDialNumber(number, new CtemicGcfRef(gcf)) ^ 1;
            if (failed)
                trace.error(sOnDialNumberCallbackDoesNotWorkedCorrect);
        } else {
            int failed = callback->onDialNumber(number, name, new CtemicGcfRef(gcf)) ^ 1;
            if (failed)
                trace.error(sOnDialNumberCallbackDoesNotWorkedCorrect);
        }
    }
}

void CtemicBthsApi::onEmergency(BTHSAPI_CB_IF *callback, GCFStruct *gcf)
{
    CHBTrace trace(&traceOnEmergency);
    if (callback) {
        if (!gcf)
            trace.error(sOnEmergencyGcfStructIsNull);
        else if (callback->onEmergency(new CtemicGcfRef(gcf)) != 1)
            trace.error(sOnEmergencyCallbackDoesNotWorkedCorrect);
    }
}

void CtemicBthsApi::onSetCradleState(BTHSAPI_CB_IF *callback, GCFStruct *gcf)
{
    CHBTrace trace(&traceOnSetCradleState);
    if (callback) {
        if (!gcf)
            trace.error(sOnSetCradleStateGcfStructIsNull);
        else {
            char *text = 0;
            int state = 0;
            if (GCFStruct_GetIdentifier(gcf, sCradleState, &text))
                trace.error(sOnSetCradleStateNotAbleToParseMessage);
            else {
                if (!StarRec_PAL_strcmp(text, sCradlestateUndefined))
                    state = 0;
                else if (!StarRec_PAL_strcmp(text, sCradlestateNotConnected))
                    state = 0;
                else if (!StarRec_PAL_strcmp(text, sCradlestateConnected))
                    state = 2;
                else if (!StarRec_PAL_strcmp(text, sCradlestateAttached))
                    state = 3;
                else
                    trace.info(sOnSetCradleStateUnknownHandsfreeMode, text);
                if (callback->onSetCradleState(state, new CtemicGcfRef(gcf)) != 1)
                    trace.error(sOnSetCradleStateCallbackDoesNotWorkedCorrect);
            }
        }
    }
}

void CtemicBthsApi::onHandsFreeOnOff(BTHSAPI_CB_IF *callback, GCFStruct *gcf)
{
    CHBTrace trace(&traceOnHandsFreeOnOff);
    if (callback) {
        if (!gcf)
            trace.error(sOnHandsFreeOnOffGcfStructIsNull);
        else {
            int mode = 3;
            char *text = 0;
            if (GCFStruct_GetIdentifier(gcf, sMode, &text))
                trace.error(sOnHandsFreeOnOffNotAbleToParseMessage);
            else {
                if (!StarRec_PAL_strcmp(text, sHandsfreeOn))
                    mode = 0;
                else if (!StarRec_PAL_strcmp(text, sHandsfreeOff))
                    mode = 1;
                else if (!StarRec_PAL_strcmp(text, sHandsfreeOffOther))
                    mode = 2;
                else
                    trace.info(sOnHandsFreeOnOffUnknownHandsfreeMode, text);
                if (callback->onHandsFreeOnOff(mode, new CtemicGcfRef(gcf)) != 1)
                    trace.error(sOnHandsFreeOnOffCallbackDoesNotWorkedCorrect);
            }
        }
    }
}

void CtemicBthsApi::onMicMuteOnOff(BTHSAPI_CB_IF *callback, GCFStruct *gcf)
{
    CHBTrace trace(&traceOnMicMuteOnOff);
    if (callback) {
        if (!gcf)
            trace.error(sOnMicMuteOnOffGcfStructIsNull);
        else {
            int mode = 2;
            char *text = 0;
            if (GCFStruct_GetIdentifier(gcf, sMode, &text))
                trace.error(sOnMicMuteOnOffNotAbleToParseMessage);
            else {
                if (!StarRec_PAL_strcmp(text, sMicMuteOn))
                    mode = 0;
                else if (!StarRec_PAL_strcmp(text, sMicMuteOff))
                    mode = 1;
                else
                    trace.info(sOnMicMuteOnOffUnknownMicMuteMode, text);
                if (callback->onMicMuteOnOff(mode, new CtemicGcfRef(gcf)) != 1)
                    trace.error(sOnMicMuteOnOffCallbackDoesNotWorkedCorrect);
            }
        }
    }
}

void CtemicBthsApi::onHangupCall(BTHSAPI_CB_IF *callback, GCFStruct *gcf)
{
    int callId = 0;
    CHBTrace trace(&traceOnHangupCall);
    if (callback) {
        if (!gcf)
            trace.error(sOnHangupCallGcfStructIsNull);
        else if (!getCallid(&callId, gcf))
            trace.error(sOnHangupCallNotAbleToParseMessage);
        else if (callback->onHangupCall(callId, new CtemicGcfRef(gcf)) != 1)
            trace.error(sOnHangupCallCallbackDoesNotWorkedCorrect);
    }
}

void CtemicBthsApi::onSendDTMF(BTHSAPI_CB_IF *callback, GCFStruct *gcf)
{
    char *sequence = 0;
    CHBTrace trace(&traceOnSendDTMF);
    if (callback) {
        if (!gcf)
            trace.error(sOnSendDTMFGcfStructIsNull);
        else if (GCFStruct_GetString(gcf, sSequence, &sequence))
            trace.error(sOnSendDTMFNotAbleToParseMessage);
        else {
            int failed = callback->onSendDTMF(sequence, new CtemicGcfRef(gcf)) ^ 1;
            if (failed)
                trace.error(sOnSendDTMFCallbackDoesNotWorkedCorrect);
        }
    }
}

void CtemicBthsApi::onMemoryDial(BTHSAPI_CB_IF *callback, GCFStruct *gcf)
{
    CHBTrace trace(&traceOnMemoryDial);
    if (callback) {
        int index;
        if (!gcf)
            trace.error(sOnMemoryDialGcfStructIsNull);
        else if (getIntValue(gcf, sIndex, &index))
            trace.error(sOnMemoryDialNotAbleToParseMessage);
        else if (callback->onMemoryDial(index, new CtemicGcfRef(gcf)) != 1)
            trace.error(sOnMemoryDialCallbackDoesNotWorkedCorrect);
    }
}

void CtemicBthsApi::onSetSimState(BTHSAPI_CB_IF *callback, GCFStruct *gcf)
{
    CHBTrace trace(&traceOnSetSimState);
    if (callback) {
        if (!gcf)
            trace.error(sOnSetSimStateGcfStructIsNull);
        else {
            int state = 1;
            char *text = 0;
            if (GCFStruct_GetIdentifier(gcf, sSimState, &text))
                trace.error(sOnSetSimStateNotAbleToParseMessage);
            else {
                if (!StarRec_PAL_strcmp(text, sSimstateNoSim))
                    state = 1;
                else if (!StarRec_PAL_strcmp(text, sSimstateInserted))
                    state = 0;
                else
                    trace.info(sOnSetSimStateUnknownState, text);
                if (callback->onSetSimState(state, new CtemicGcfRef(gcf)) != 1)
                    trace.error(sOnSetSimStateCallbackDoesNotWorkedCorrect);
            }
        }
    }
}
