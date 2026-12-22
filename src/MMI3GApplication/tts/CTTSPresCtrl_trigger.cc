/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/telephony */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CTTSPresCtrl.h"

extern const CHBTraceInfo d_09d07e24 __asm__("d_09d07e24");
extern const CHBTraceInfo d_09d07e30 __asm__("d_09d07e30");
extern const CHBTraceInfo d_09d07e3c __asm__("d_09d07e3c");
extern const char s_09710b60[] __asm__("s_09710b60");
extern const char s_09710ba4[] __asm__("s_09710ba4");
extern const char s_09710bd4[] __asm__("s_09710bd4");
extern const char s_09710c00[] __asm__("s_09710c00");
extern const char s_09710c34[] __asm__("s_09710c34");
extern const char s_09710c68[] __asm__("s_09710c68");
extern const char s_09710c94[] __asm__("s_09710c94");
extern const char s_09710cc0[] __asm__("s_09710cc0");
extern const char s_09710ce8[] __asm__("s_09710ce8");
extern const char s_09710d1c[] __asm__("s_09710d1c");
extern const char s_09710d44[] __asm__("s_09710d44");
extern const char s_09710d78[] __asm__("s_09710d78");
extern const char s_09710da8[] __asm__("s_09710da8");
extern const char s_09710e88[] __asm__("s_09710e88");
extern const char s_09710ea8[] __asm__("s_09710ea8");
extern const char s_09710ee0[] __asm__("s_09710ee0");
extern const char s_09710f20[] __asm__("s_09710f20");
extern const char s_09710f44[] __asm__("s_09710f44");
extern const char s_09710f48[] __asm__("s_09710f48");
extern const char s_0970f92c[] __asm__("s_0970f92c");
extern const char s_09710f6c[] __asm__("s_09710f6c");
extern const char s_09710f90[] __asm__("s_09710f90");
extern const char s_09710f98[] __asm__("s_09710f98");
extern const char s_09710fc0[] __asm__("s_09710fc0");

void CTTSPresCtrl::playText(const int &inputMode, const CHBString &text, const unsigned char &position)
{
    CHBTrace trace(&d_09d07e24);
    if (trace.isEnabled(64))
        trace.debug(s_09710b60, text.c_str(), inputMode, position, m_domain.c_str());
    if (!initTTSRequest(UPD_ID_requestAudioTrigger))
        return;
    switch (inputMode) {
    case INPUTMODE_TEXT:
        m_consumer.getDevice()->playText(&m_consumer, m_domain, text);
        break;
    case INPUTMODE_SMS: {
        CTTSDevice *device = m_consumer.getDevice();
        device->playSMS(&m_consumer, m_domain, text, 0);
        break;
    }
    default:
        trace.error(s_09710ba4, inputMode);
        hbFatal(603, ttsPresCtrlFile, s_09710bd4);
        sendResponse(TTSRES_ERROR);
        return;
    }
    m_state = TTSSTATE_RUNNING;
    m_activeSource = m_requestedSource;
}

void CTTSPresCtrl::requestAudioTrigger(const unsigned char &source, const int &mode, const int &inputMode, const CHBString &text,
    const unsigned char &position)
{
    CHBTrace trace(&d_09d07e30);
    m_requestedSource = source;
    if (!checkTTSReady(UPD_ID_requestAudioTrigger))
        return;
    switch (mode) {
    case AUDIOMODE_REPEAT:
        trace.info(s_09710c00);
        m_repeat = 1;
    case AUDIOMODE_START:
        trace.info(s_09710c34);
        switch (m_state) {
        case TTSSTATE_RUNNING:
            trace.error(s_09710c68);
            sendResponse(UPD_ID_requestAudioTrigger, TTSRES_ALREADY_RUNNING);
            break;
        case TTSSTATE_IDLE:
            playText(inputMode, text, position);
            break;
        default:
            trace.error(s_09710c94, m_state);
            hbFatal(532, ttsPresCtrlFile, s_09710cc0);
            sendResponse(UPD_ID_requestAudioTrigger, TTSRES_ERROR);
            break;
        }
        break;
    case AUDIOMODE_ABORT:
        trace.info(s_09710ce8);
        switch (m_state) {
        case TTSSTATE_RUNNING:
        case TTSSTATE_STOPPING:
            if (initTTSStopRequest(UPD_ID_requestAudioTrigger))
                abort();
            break;
        case TTSSTATE_IDLE:
            trace.error(s_09710d1c);
            sendResponse(UPD_ID_requestAudioTrigger, TTSRES_NOT_RUNNING);
            break;
        default:
            trace.error(s_09710c94, m_state);
            hbFatal(558, ttsPresCtrlFile, s_09710cc0);
            sendResponse(UPD_ID_requestAudioTrigger, TTSRES_ERROR);
            break;
        }
        break;
    case AUDIOMODE_PAUSE:
        trace.info(s_09710d44);
    default:
        trace.error(s_09710d78, mode);
        hbFatal(569, ttsPresCtrlFile, s_09710da8);
        sendResponse(UPD_ID_requestAudioTrigger, TTSRES_ERROR);
        break;
    }
}

void CTTSPresCtrl::requestSetRole(const int &role)
{
    CHBTrace trace(&d_09d07e3c);
    trace.info(s_09710e88, role);
    if (m_roleSet && (m_role == role
        || (isNaviRole(role) && isNaviRole(m_role)))) {
        trace.info(s_09710ea8, m_role, role);
        responseSetRole(TTSRES_OK);
    } else if (m_roleSet) {
        trace.error(s_09710ee0, m_role, role);
        responseSetRole(TTSRES_ROLE_ALREADY_SET);
    } else {
        m_role = role;
        m_roleSet = 1;
        switch (role) {
        case ROLENAME_TMC_SDS_SMS:
            trace.info(s_09710f20);
            m_domain = s_09710f44;
            break;
        case ROLENAME_TTS1:
            trace.info(s_09710f48);
            m_domain = s_0970f92c;
            break;
        case ROLENAME_TTS2:
            trace.info(s_09710f6c);
            m_domain = s_09710f90;
            break;
        case ROLENAME_NAVI_TMC_ONRoute:
            trace.info(s_09710f98);
            m_domain = s_09710f90;
            break;
        default:
            hbFatal(480, ttsPresCtrlFile, s_09710fc0);
            break;
        }
        responseSetRole(TTSRES_OK);
        initTTS();
    }
}
