/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/telephony */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CTTSPresCtrl.h"

extern const CHBTraceInfo d_09d07d34 __asm__("d_09d07d34");
extern const CHBTraceInfo d_09d07d28 __asm__("d_09d07d28");
extern const CHBTraceInfo d_09d07d1c __asm__("d_09d07d1c");
extern const CHBTraceInfo d_09d07d40 __asm__("d_09d07d40");
extern const char s_0971022c[] __asm__("s_0971022c");
extern const char s_09710268[] __asm__("s_09710268");
extern const char s_09710290[] __asm__("s_09710290");
extern const char s_097102c4[] __asm__("s_097102c4");
extern const char s_09710304[] __asm__("s_09710304");
extern const char s_0971033c[] __asm__("s_0971033c");
extern const char s_097103b8[] __asm__("s_097103b8");
extern const char s_097103f4[] __asm__("s_097103f4");
extern const char s_09710418[] __asm__("s_09710418");
extern const char s_09710448[] __asm__("s_09710448");

int CTTSPresCtrl::checkTTSRequest(int id)
{
    CHBTrace trace(&d_09d07d34);
    if (id == UPD_ID_requestAudioTrigger && m_requestId == UPD_ID_requestAudioTrigger
        && m_consumer.getDevice()->m_callState == TTS_CALLSTATE_VALID) {
        trace.info(s_0971022c);
        trace.info(s_09710268);
        return 1;
    }
    if (m_requestId != UPD_ID_NOP) {
        trace.error(s_09710290, m_requestId);
        sendResponse(id, TTSRES_ERROR);
        return 0;
    }
    if (m_consumer.getDevice()->m_callState != TTS_CALLSTATE_VALID) {
        trace.error(s_097102c4);
        sendResponse(id, TTSRES_ERROR);
        return 0;
    }
    if (m_consumer.getDevice()->getBusyState() == TTS_BUSY)
        trace.info(s_09710304);
    if (m_currentParameter != TTSPAR_NONE) {
        if (m_currentParameter != sParameterNames[m_currentParameter].m_id)
            hbFatal(1507, ttsPresCtrlFile, parameterNamesInconsistent);
        trace.warning(s_0971033c, m_currentParameter, sParameterNames[m_currentParameter].m_name, id, m_domain.c_str());
        sendResponse(id, TTSRES_ERROR);
        return 0;
    }
    return 1;
}

int CTTSPresCtrl::initTTSRequest(int id)
{
    CHBTrace trace(&d_09d07d28);
    if (!checkTTSRequest(id))
        return 0;
    m_requestId = id;
    return 1;
}

int CTTSPresCtrl::initTTSStopRequest(int id)
{
    CHBTrace trace(&d_09d07d1c);
    if (m_requestedSource != m_activeSource) {
        trace.error(s_097103b8, m_requestedSource, m_activeSource);
        sendResponse(id, TTSRES_ERROR);
        return 0;
    }
    if (!initTTSRequest(id))
        return 0;
    return 1;
}

int CTTSPresCtrl::checkTTSReady(int id)
{
    CHBTrace trace(&d_09d07d40);
    if (!m_roleSet) {
        trace.warning(s_097103f4);
        sendResponse(id, TTSRES_NO_ROLE);
        return 0;
    }
    if (m_consumer.getDevice()->m_connectionValidity != TTS_DATA_VALID
        || m_consumer.getDevice()->getConnectionState() != TTS_CONNECTED) {
        trace.warning(s_09710418);
        sendResponse(id, TTSRES_ERROR);
        return 0;
    }
    if (!m_hddAttached) {
        trace.warning(s_09710448);
        sendResponse(id, TTSRES_ERROR);
        return 0;
    }
    return 1;
}
