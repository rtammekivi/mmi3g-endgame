/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CTelCallInfoC1Ev=0x08f7de78 _ZN12CTelCallInfoC1ERKS_=0x08f7df10 _ZN12CTelCallInfoD1Ev=0x08f7dea8 _ZN19CNameResolveRequestC1Ev=0x08f7e2e8 _ZN19CNameResolveRequestD1Ev=0x08f7e2a8 */
#include "CGTelCallHandler.h"

extern const char msgCallListEmpty[] __asm__("s_0950a71c");
extern const char msgHandleHangUpCall[] __asm__("s_0950a760");
extern const char msgNoEstablishingCallId[] __asm__("s_0950a78c");
extern const char msgHangUpEstablishingCall[] __asm__("s_0950a7e8");
extern const char msgHangUpNotSent[] __asm__("s_0950a82c");
extern const char msgNoCallToHangUp[] __asm__("s_0950a84c");
extern const char msgHangUpHeldCalls[] __asm__("s_0950a8a8");
extern const char msgMPRejectNotSent[] __asm__("s_0950a8d8");
extern const char msgHangUpAllCalls[] __asm__("s_0950a8f8");
extern const char msgUnhandledCallToHangUp[] __asm__("s_0950a934");
extern const char msgCallToHangUp[] __asm__("s_0950add8");

void CGTelCallHandler::hangUpCalls(const CTelByteList &callIds)
{
    CHBTrace trace(&traceTelCallHandler);
    int count = callIds.count();
    if (count == 0) {
        trace.error(msgCallListEmpty);
        m_stub->responseHangUpCall(6);
    } else {
        for (int i = 0; i < count; i++)
            m_callsToHangUp.append(const_cast<CTelByteList &>(callIds)[i]);
        hangUpNextCall(0);
    }
}

void CGTelCallHandler::hangUpCall(const int &callToHangUp)
{
    CHBTrace trace(&traceTelCallHandler);
    trace.info(msgHandleHangUpCall, callToHangUp);
    switch (callToHangUp) {
    case 0:
        hangUpCalls(m_ringingCallIds);
        break;
    case 1:
        if (m_dialingCalls->count() > 0) {
            hangUpCalls(m_dialingCallIds);
        } else if (m_establishingCalls->count() > 0) {
            if (invalidCallId == (*m_establishingCalls)[0].m_callId) {
                trace.info(msgNoEstablishingCallId);
                m_hangUpPending = 1;
            } else {
                trace.info(msgHangUpEstablishingCall, (*m_establishingCalls)[0].m_callId);
                bool prepared = m_phone->hangUpCall()->setCallId((*m_establishingCalls)[0].m_callId) && true;
                bool startable = prepared && m_phone->hangUpCall()->canCreateStartResult();
                bool sent = startable && m_phone->hangUpCall()->sendStartResult();
                if (!sent) {
                    trace.error(msgHangUpNotSent);
                    m_stub->sendError(10);
                }
            }
        } else {
            trace.error(msgNoCallToHangUp);
            m_stub->responseHangUpCall(6);
        }
        break;
    case 2:
        hangUpCalls(m_activeCallIds);
        break;
    case 3: {
        trace.info(msgHangUpHeldCalls);
        bool startable = m_phone->mpReject()->canCreateStartResult() && true;
        bool sent = startable && m_phone->mpReject()->sendStartResult();
        if (!sent) {
            trace.error(msgMPRejectNotSent);
            m_stub->sendError(10);
        }
        break;
    }
    case 4:
        hangUpCalls(m_multipartyCallIds);
        break;
    case 5: {
        trace.info(msgHangUpAllCalls, 255);
        bool prepared = m_phone->hangUpCall()->setCallId(255) && true;
        bool startable = prepared && m_phone->hangUpCall()->canCreateStartResult();
        bool sent = startable && m_phone->hangUpCall()->sendStartResult();
        if (!sent) {
            trace.error(msgHangUpNotSent);
            m_stub->sendError(10);
        }
        break;
    }
    default:
        hbCheckFailed(2565, sourceFileTelCallHandler, msgUnhandledCallToHangUp);
        m_stub->responseHangUpCall(6);
        break;
    }
}

void CGTelCallHandler::hangUpNextCall(const int &result)
{
    CHBTrace trace(&traceTelCallHandler);
    int count = m_callsToHangUp.count();
    for (int i = 0; i < count; i++)
        trace.info(msgCallToHangUp, m_callsToHangUp[i]);
    if (count > 0) {
        unsigned char callId = m_callsToHangUp[0];
        bool prepared = m_phone->hangUpCall()->setCallId(callId) && true;
        bool startable = prepared && m_phone->hangUpCall()->canCreateStartResult();
        bool sent = startable && m_phone->hangUpCall()->sendStartResult();
        m_callsToHangUp.removeAt(0);
        if (!sent) {
            trace.error(msgHangUpNotSent);
            m_stub->sendError(10);
            m_callsToHangUp.resize(0);
        }
    } else {
        m_stub->responseHangUpCall(result);
    }
}
