/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"
#include "CGNavDevLANGSM.h"

extern const char s_stateWaitForLang[] __asm__("s_09840904");
extern const char s_format[] __asm__("s_09840f74");
extern const char s_sDisconnected[] __asm__("s_09840f78");
extern const char s_sIdle[] __asm__("s_09840f88");
extern const char s_sLoadAvailLanguages[] __asm__("s_09840f90");
extern const char s_sLoadAvailSpeaker[] __asm__("s_09840fa4");
extern const char s_sOperable[] __asm__("s_09840fb8");
extern const char s_sLoadSpeaker[] __asm__("s_09840fc4");

void CGNavDevLANGDBSM::connect()
{
    m_language = 0;
    m_speakerId = 0;
    m_loadingLanguage = 0;
    m_loadingSpeakerId = 0;
    m_pendingLanguage = 0;
    m_pendingSpeakerId = 0;
    m_loadProgress = 0;
    m_speakers.clear();
    m_speakerIndex = 0;
    m_speakerType = 0;
    m_loadingSpeakerType = 0;
    m_pendingSpeakerType = 0;
    m_isWaitingForLanguage = 0;
    m_isLoadStarted = 0;
    m_retries = 0;
    controller()->setLANG_CurrentLanguage(0);
    controller()->setLANG_CurrentSpeaker(0);
    observe(0x433, 0);
    observe(0x432, 0);
    observe(0x23c, 0);
}

void CGNavDevLANGSM::connect()
{
    m_language = 0;
    m_speakerId = 0;
    m_loadingLanguage = 0;
    m_loadingSpeakerId = 0;
    m_pendingLanguage = 0;
    m_pendingSpeakerId = 0;
    m_loadProgress = 0;
    m_speakers.clear();
    m_speakerIndex = 0;
    m_pendingSpeakerType = 0;
    m_speakerType = 0;
    m_isLoadStarted = 0;
    m_loadingSpeakerType = 0;
    m_retries = 0;
    controller()->setLANG_CurrentLanguage(0);
    controller()->setLANG_CurrentSpeaker(0);
    observe(0x44b, 0);
    observe(0x44a, 0);
    observe(0x449, 0);
    observe(0x448, 0);
    observe(0x23c, 0);
}

CHBString CGNavDevLANGDBSM::stateText() const
{
    CHBString text;
    text.format(s_stateWaitForLang, name().c_str(), stateName(), state(), m_isWaitingForLanguage);
    return text;
}

const char *CGNavDevLANGSM::stateName() const
{
    const char *name;
    switch (state()) {
    default:
        name = s_format;
        break;
    case STATE_DISCONNECTED:
        name = s_sDisconnected;
        break;
    case STATE_IDLE:
        name = s_sIdle;
        break;
    case STATE_LOADING_AVAILABLE_LANGUAGES:
        name = s_sLoadAvailLanguages;
        break;
    case STATE_LOADING_AVAILABLE_SPEAKERS:
        name = s_sLoadAvailSpeaker;
        break;
    case STATE_OPERABLE:
        name = s_sOperable;
        break;
    case STATE_LOADING_SPEAKER:
        name = s_sLoadSpeaker;
        break;
    }
    return name;
}
