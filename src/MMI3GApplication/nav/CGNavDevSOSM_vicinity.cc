/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c _ZN16CGNavDevSignpostC1Ev=0x08340e70 _ZN16CGNavDevSignpostD1Ev=0x08052a70 _ZN30CGNavDevVicinityDescriptionGetC1EP24CGNavDevVicinityListener=0x08da2b4c _ZN30CGNavDevVicinityDescriptionGetD1Ev=0x08da2a84 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"
#include "CGNavDevSOSM.h"

extern const char s_receivedVincinityDescriptionHandleSeeNextLines[] __asm__("s_098491ec");
extern const char s_cLd[] __asm__("s_0984922c");
extern const char s_cSp[] __asm__("s_09849238");
extern const char s_pLd[] __asm__("s_09849244");
extern const char s_pSp[] __asm__("s_09849250");
extern const char s_nLd[] __asm__("s_0984925c");
extern const char s_nSp[] __asm__("s_09849268");
extern const char s_receivedVincinityDescriptionErrorHandle[] __asm__("s_09849388");
extern const char s_vincinityDescriptionCmdRelease[] __asm__("s_098493b8");
extern const char s_callQueued[] __asm__("s_098493dc");
extern const char s_noRequestsToHandleInVicinityQ[] __asm__("s_098493ec");
extern const char s_receivedGetVicinityDescriptionLdSignpostOpt0x[] __asm__("s_09849424");
extern const char s_queued[] __asm__("s_09849464");
extern const char s_call[] __asm__("s_09849470");
extern const CHBTraceInfo traceNavigationTopicSO __asm__("d_09d0f7dc");

void CGNavDevSOSM::processVicinityDescription(CGNavDevVicinityDescriptionGet *command)
{
    CHBTrace trace(&traceNavigationTopicSO);
    CGNavDevVicinityDescription *result = command->result();
    if (trace.isEnabled(64))
        trace.debug(s_receivedVincinityDescriptionHandleSeeNextLines, command->requestHandle());
    if (trace.isEnabled(64))
        trace.debug(s_cLd, result->m_current.toString().c_str());
    if (trace.isEnabled(64))
        trace.debug(s_cSp, result->m_currentSignpost.toString().c_str());
    if (trace.isEnabled(64))
        trace.debug(s_pLd, result->m_previous.toString().c_str());
    if (trace.isEnabled(64))
        trace.debug(s_pSp, result->m_previousSignpost.toString().c_str());
    if (trace.isEnabled(64))
        trace.debug(s_nLd, result->m_next.toString().c_str());
    if (trace.isEnabled(64))
        trace.debug(s_nSp, result->m_nextSignpost.toString().c_str());
    controller()->responseSO_GetVicinityDescriptionResult(0, result->m_current, result->m_currentSignpost, result->m_next, result->m_nextSignpost, result->m_previous, result->m_previousSignpost, command->requestHandle());
}

void CGNavDevSOSM::processVicinityDescriptionError(CGNavDevVicinityDescriptionGet *command)
{
    CHBTrace trace(&traceNavigationTopicSO);
    if (trace.isEnabled(64))
        trace.debug(s_receivedVincinityDescriptionErrorHandle, command->requestHandle());
    CNavLocation current;
    CGNavDevSignpost currentSignpost;
    CNavLocation next;
    CGNavDevSignpost nextSignpost;
    CNavLocation previous;
    CGNavDevSignpost previousSignpost;
    controller()->responseSO_GetVicinityDescriptionResult(2, current, currentSignpost, next, nextSignpost, previous, previousSignpost, command->requestHandle());
}

void CGNavDevSOSM::processVicinityDescriptionRelease()
{
    CHBTrace trace(&traceNavigationTopicSO);
    if (trace.isEnabled(64))
        trace.debug(s_vincinityDescriptionCmdRelease);
    if (m_requests.count() > 0) {
        if (!m_vicinityDescriptionGet.m_isActive) {
            m_vicinityDescriptionGet = m_requests[0];
            if (trace.isEnabled(64))
                trace.debug(s_callQueued, m_vicinityDescriptionGet.toString().c_str());
            m_requests.remove(0, 0);
            controller()->enqueueCommand(m_vicinityDescriptionGet, 3);
        }
    } else {
        if (trace.isEnabled(64))
            trace.debug(s_noRequestsToHandleInVicinityQ);
    }
}

void CGNavDevSOSM::getVicinityDescription(const CNavLocation &location, const int &useSignpost, const int &options, int requestHandle)
{
    CHBTrace trace(&traceNavigationTopicSO);
    if (trace.isEnabled(64))
        trace.debug(s_receivedGetVicinityDescriptionLdSignpostOpt0x, location.toString().c_str(), useSignpost, options);
    unsigned short flags = options;
    if (useSignpost == 1)
        flags |= 0x1000;
    CGNavDevSOSM *machine = this;
    CGNavDevVicinityListener *listener = machine;
    CGNavDevVicinityDescriptionGet command(listener);
    command.setLocation(location);
    command.setOptions(flags);
    command.setRequestHandle(requestHandle);
    if (m_vicinityDescriptionGet.m_isActive) {
        if (trace.isEnabled(64))
            trace.debug(s_queued, command.toString().c_str());
        m_requests.append(command);
    } else {
        m_vicinityDescriptionGet = command;
        if (trace.isEnabled(64))
            trace.debug(s_call, m_vicinityDescriptionGet.toString().c_str());
        controller()->enqueueCommand(m_vicinityDescriptionGet, 3);
    }
}
