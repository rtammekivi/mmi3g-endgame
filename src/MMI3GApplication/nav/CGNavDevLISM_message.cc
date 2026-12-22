/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c _ZN13CNavTripStartC1ERKS_=0x08e3abd4 _ZN13CNavTripStartC1Ev=0x08e3a9fc _ZN13CNavTripStartD1Ev=0x08e3aab0 _ZN14CNavTripStartsC1Ev=0x08e3a194 _ZN14CNavTripStartsD1Ev=0x08e3a204 _ZN16CGNavDevByteListC1Ev=0x08085636 _ZN16CGNavDevByteListD1Ev=0x0808588c _ZN16CGNavDevTextListD1Ev=0x0804d4b0 _ZN17CGNavDevLocationsD1Ev=0x08106e98 _ZN19CGNavDevBestMatchesC1Ev=0x083357c0 _ZN23CGNavDevValueListStatusC1Ev=0x0833535c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"
#include "CGNavDevLISM.h"

extern const char s_receivedLITryBestMatchIDLOCSizeOfSTATE[] __asm__("s_0984b418");
extern const char s_receivedLITryBestMatchPlusShanMhanSIdxEIdxTCntROptLsize[] __asm__("s_0984b450");
extern const char s_0[] __asm__("s_0984b4a8");
extern const char s_format[] __asm__("s_0984b4b4");
extern const char s_eventNotProcessedWithFuncIDCurrentState[] __asm__("s_0984b4c0");
extern const char s_receivedErrorOnLITryBestMatch0x[] __asm__("s_0984afcc");
extern const char s_receivedErrorOnLITryBestMatchPlus0x[] __asm__("s_0984aff8");
extern const char s_receivedLIValueListGetStatusHandleStatusAvailDist[] __asm__("s_0984b068");
extern const char s_infolist[] __asm__("s_0984b0b0");
extern const CHBTraceInfo traceNavigationTopicLI __asm__("d_09d0f830");


extern const char s_errorNotProcessed[] __asm__("s_0984b028");
void CGNavDevLISM::processMessage(const CGNavDevMessage &message)
{
    CHBTrace trace(&traceNavigationTopicLI);
    if (message.functionId() == 0xdf2) {
        unsigned char id = 0;
        CNavTripStart start;
        CGNavDevByteList states;
        controller()->device().lists().bestMatch(m_bestMatchHandle, id, start, states, 1);
        CNavLocation location;
        location = navLocation(location, start);
        if (trace.isEnabled(64))
            trace.debug(s_receivedLITryBestMatchIDLOCSizeOfSTATE, id, location.toString().c_str(), states.count());
        controller()->responseLI_TryBestMatchResult(0, id, location, states);
        return;
    }
    if (message.functionId() == 0xdf3) {
        CGNavDevBestMatches matches;
        CNavTripStarts starts;
        controller()->device().lists().bestMatches(matches.m_senderHandle, matches.m_maximumHits, matches.m_startIndex, matches.m_endIndex, matches.m_totalCount, matches.m_resultOptions, starts, 1);
        if (trace.isEnabled(64))
            trace.debug(s_receivedLITryBestMatchPlusShanMhanSIdxEIdxTCntROptLsize, matches.m_senderHandle, matches.m_maximumHits, matches.m_startIndex, matches.m_endIndex, matches.m_totalCount, matches.m_resultOptions, starts.count());
        CNavTripStart start(starts.first());
        CNavLocation location;
        location = navLocation(location, start);
        matches.locations().append(location);
        if (trace.isEnabled(64))
            trace.debug(s_0, location.toString().c_str());
        for (int i = 1; i < starts.count(); i++) {
            start = starts.next();
            location = navLocation(location, start);
            if (trace.isEnabled(64))
                trace.debug(s_format, i, location.toString().c_str());
            matches.locations().append(location);
        }
        controller()->responseLI_TryBestMatchPlusResult(0, matches);
        return;
    }
    if (message.functionId() == 0xf56) {
        processValueListStatus();
        return;
    }
    trace.warning(s_eventNotProcessedWithFuncIDCurrentState, mostFunctionName(message.functionId()), message.functionId(), stateText().c_str());
}

void CGNavDevLISM::processError(const CGNavDevMessage &message)
{
    CHBTrace trace(&traceNavigationTopicLI);
    const CGNavDevMessageData *data = message.data();
    if (message.functionId() == 0xdf2) {
        const unsigned char error = controller()->device().functions()->bestMatch()->errorCode();
        if (trace.isEnabled(64))
            trace.debug(s_receivedErrorOnLITryBestMatch0x, error);
        CNavLocation location;
        controller()->responseLI_TryBestMatchResult(2, 0, location, CGNavDevByteList());
        return;
    }
    if (message.functionId() == 0xdf3) {
        const unsigned char error = controller()->device().functions()->bestMatchPlus()->errorCode();
        if (trace.isEnabled(64))
            trace.debug(s_receivedErrorOnLITryBestMatchPlus0x, error);
        controller()->device().functions()->bestMatchPlus()->removeSession(data->m_senderHandle);
        CGNavDevBestMatches matches;
        controller()->responseLI_TryBestMatchPlusResult(2, matches);
        return;
    }
    trace.warning(s_errorNotProcessed, mostFunctionName(message.functionId()), message.functionId(), stateText().c_str());
}

void CGNavDevLISM::processValueListStatus()
{
    CHBTrace trace(&traceNavigationTopicLI);
    CGNavDevValueListStatus status;
    controller()->device().lists().valueListStatus(status.m_requestHandle, status.m_status, status.m_available, status.m_distance, status.m_infos);
    if (trace.isEnabled(64))
        trace.debug(s_receivedLIValueListGetStatusHandleStatusAvailDist, status.m_requestHandle, status.m_status, status.m_available, status.m_distance);
    for (int i = 0; i < status.m_infos.count(); i++) {
        if (trace.isEnabled(64))
            trace.debug(s_infolist, i, status.m_infos.size(), status.m_infos.at(i).c_str());
    }
    controller()->setLI_GetValueListStatus(status);
}
