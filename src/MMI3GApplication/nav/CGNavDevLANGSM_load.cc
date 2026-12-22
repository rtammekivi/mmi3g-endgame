/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c memcpy=0x08049910 */
#include "CGNavDevCtrl.h"
#include "CGNavDevLANGSM.h"

extern const char s_loadLanguageCalledWithLanguage0x0x0x[] __asm__("s_09840e24");
extern const char s_andSpeakertypeId[] __asm__("s_09840e64");
extern const char s_loadingOfPendingLanguage0x0x0x[] __asm__("s_09840e80");
extern const char s_requestSpeakerFromNavi[] __asm__("s_09840eb8");
extern const char s_demandedLanguageSpeakerNotAvailInDatabase[] __asm__("s_09840ed8");
extern const char s_retryLoadingLanguage0x0x0x[] __asm__("s_09840f08");
extern const char s_requestedSpeakerCouldNotBeLoadAfter5Trys[] __asm__("s_09840f3c");
extern const CHBTraceInfo traceNavigationTopicLANG __asm__("d_09d0f578");

void CGNavDevLANGSM::loadLanguage(const int &language, const int &speakerType, const unsigned char &speakerId)
{
    CHBTrace trace(&traceNavigationTopicLANG);
    if (trace.isEnabled(64))
        trace.debug(s_loadLanguageCalledWithLanguage0x0x0x, language, (unsigned char)navDevLanguageCodes[language].m_first, (unsigned char)navDevLanguageCodes[language].m_second, navDevLanguageCodes[language].m_first, navDevLanguageCodes[language].m_second, navDevLanguageCodes[language].m_variant);
    if (trace.isEnabled(64))
        trace.debug(s_andSpeakertypeId, speakerType, speakerId);
    controller()->setLANG_LoadStatus(LOAD_STARTED);
    m_pendingLanguage = language;
    m_pendingCode = navDevLanguageCodes[language];
    m_pendingSpeakerId = speakerId;
    m_pendingSpeakerType = speakerType;
    loadPending();
}

int CGNavDevLANGSM::loadPending()
{
    CHBTrace trace(&traceNavigationTopicLANG);
    if (state() != STATE_OPERABLE || m_loadProgress <= 254)
        return 0;
    if (m_pendingLanguage != 0 || m_pendingSpeakerType == SPEAKER_BY_ID) {
        m_loadingLanguage = m_pendingLanguage;
        m_loadingCode = m_pendingCode;
        m_loadingSpeakerId = m_pendingSpeakerId;
        m_pendingLanguage = 0;
        m_loadingSpeakerType = m_pendingSpeakerType;
        m_pendingSpeakerType = 0;
        if (trace.isEnabled(64))
            trace.debug(s_loadingOfPendingLanguage0x0x0x, m_pendingLanguage, (unsigned char)m_pendingCode.m_first, (unsigned char)m_pendingCode.m_second, m_pendingCode.m_first, m_pendingCode.m_second, m_pendingCode.m_variant);
        unsigned char &requestedSpeaker = m_requestedSpeaker;
        int speaker = findSpeaker(m_loadingCode, m_loadingSpeakerType, m_loadingSpeakerId);
        requestedSpeaker = speaker;
        if (speaker != 0) {
            controller()->device().functions()->speechSpeaker()->setSpeaker(m_requestedSpeaker);
            controller()->device().functions()->speechSpeaker()->prepare();
            controller()->device().functions()->speechSpeaker()->sendWithMode(0);
            setState(STATE_LOADING_SPEAKER);
            if (trace.isEnabled(64))
                trace.debug(s_requestSpeakerFromNavi, m_requestedSpeaker);
            m_retries = 0;
            m_isLoadStarted = 0;
            return 1;
        }
        trace.warning(s_demandedLanguageSpeakerNotAvailInDatabase);
        controller()->setLANG_LoadStatus(LOAD_FAILED);
        setState(STATE_OPERABLE);
    }
    return 0;
}

void CGNavDevLANGSM::retry()
{
    CHBTrace trace(&traceNavigationTopicLANG);
    if (state() != STATE_LOADING_SPEAKER || m_loadProgress <= 254)
        return;
    if (trace.isEnabled(64))
        trace.debug(s_retryLoadingLanguage0x0x0x, m_loadingLanguage, (unsigned char)m_loadingCode.m_first, (unsigned char)m_loadingCode.m_second, m_loadingCode.m_first, m_loadingCode.m_second, m_loadingCode.m_variant);
    if (m_retries <= 3) {
        m_retries++;
        controller()->device().functions()->speechSpeaker()->setSpeaker(m_requestedSpeaker);
        controller()->device().functions()->speechSpeaker()->prepare();
        controller()->device().functions()->speechSpeaker()->sendWithMode(0);
        setState(STATE_LOADING_SPEAKER);
        if (trace.isEnabled(64))
            trace.debug(s_requestSpeakerFromNavi, m_requestedSpeaker);
        m_isLoadStarted = 0;
    } else {
        trace.warning(s_requestedSpeakerCouldNotBeLoadAfter5Trys);
        controller()->setLANG_LoadStatus(LOAD_FAILED);
        setState(STATE_OPERABLE);
    }
}
