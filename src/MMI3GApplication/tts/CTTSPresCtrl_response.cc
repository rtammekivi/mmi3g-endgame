/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/telephony */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CTTSPresCtrl.h"

extern const CHBTraceInfo d_09d07d04 __asm__("d_09d07d04");
extern const char s_09710018[] __asm__("s_09710018");
extern const char s_09710038[] __asm__("s_09710038");
extern const char s_0971005c[] __asm__("s_0971005c");
extern const char s_09710090[] __asm__("s_09710090");
extern const char s_097100c4[] __asm__("s_097100c4");
extern const char s_097100f4[] __asm__("s_097100f4");
extern const char s_09710124[] __asm__("s_09710124");
extern const char s_09710154[] __asm__("s_09710154");
extern const char s_09710184[] __asm__("s_09710184");
extern const char s_097101ac[] __asm__("s_097101ac");
extern const char s_097101d8[] __asm__("s_097101d8");
extern const char s_09710200[] __asm__("s_09710200");
extern const char s_09710a7c[] __asm__("s_09710a7c");
extern const char s_09710abc[] __asm__("s_09710abc");

void CTTSPresCtrl::sendResponse(unsigned id, const int &result)
{
    CHBTrace trace(&d_09d07d04);
    unsigned request = id;
    trace.info(s_09710018, request, result);
    switch (request) {
    case UPD_ID_NOP:
        trace.info(s_09710038);
        break;
    case UPD_ID_requestAudioTrigger:
        trace.info(s_0971005c);
        responseAudioTrigger(m_requestedSource, result);
        break;
    case UPD_ID_requestSetLanguage:
        trace.info(s_09710090);
        responseSetLanguage(result);
        break;
    case UPD_ID_requestSetVoice:
        trace.info(s_097100c4);
        responseSetVoice(result);
        break;
    case UPD_ID_requestSetVolume:
        trace.info(s_097100f4);
        responseSetVolume(result);
        break;
    case UPD_ID_requestSetSpeed:
        trace.info(s_09710124);
        responseSetSpeed(result);
        break;
    case UPD_ID_requestSetPitch:
        trace.info(s_09710154);
        responseSetPitch(result);
        break;
    default:
        trace.error(s_09710184, request);
        hbFatal(1644, ttsPresCtrlFile, s_097101ac);
        break;
    }
    if (funcJobGet(id) == TTSJOB_SET) {
        trace.info(s_097101d8);
        funcJobRemove(id);
    } else {
        trace.info(s_09710200);
    }
}

void CTTSPresCtrl::sendResponse(const int &result)
{
    CHBTrace trace(&d_09d07d04);
    unsigned parameter = 255;
    if (m_requestId == UPD_ID_NOP) {
        trace.warning(s_09710a7c, m_domain.c_str());
        if (funcJobGet(parameter) == TTSJOB_SET) {
            trace.info(s_09710abc);
            funcJobRemove(parameter);
        }
        return;
    }
    sendResponse(m_requestId, result);
    m_requestId = UPD_ID_NOP;
    checkSISLanguage();
}
