/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c memcpy=0x08049910 */
#include "CGNavDevCtrl.h"
#include "CGNavDevLANGSM.h"

extern const char s_loadLanguageCalledWithLanguage0x0x0x[] __asm__("s_09840924");
extern const char s_andSpeakertypeId[] __asm__("s_09840964");
extern const char s_retryLoadingLanguage0x0x0x[] __asm__("s_09840980");
extern const char s_requestedLanguageCouldNotBeLoadAfter5Trys[] __asm__("s_098409b4");
extern const char s_languageFoundInTableId[] __asm__("s_098409e8");
extern const char s_speakerFoundForLanguage0x0x0x[] __asm__("s_09840a08");
extern const char s_noSpeakerFoundForLanguage0x0x0x[] __asm__("s_09840a3c");
extern const char s_loadingOfPendingLanguage0x0x0x[] __asm__("s_09840a70");
extern const char s_languageDefinedBySpeaker0x0x0x[] __asm__("s_09840aa8");
extern const char s_demandedLanguageSpeakerNotAvailInDatabase[] __asm__("s_09840ae0");
extern const CHBTraceInfo traceTopicLANGDB __asm__("d_09d0f51c");

void CGNavDevLANGDBSM::loadLanguage(const int &language, const int &speakerType, const unsigned char &speakerId)
{
    CHBTrace trace(&traceTopicLANGDB);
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

void CGNavDevLANGDBSM::retry()
{
    CHBTrace trace(&traceTopicLANGDB);
    if (state() != STATE_LOADING_SPEAKER || m_loadProgress <= 254)
        return;
    if (trace.isEnabled(64))
        trace.debug(s_retryLoadingLanguage0x0x0x, m_loadingLanguage, (unsigned char)m_loadingCode.m_first, (unsigned char)m_loadingCode.m_second, m_loadingCode.m_first, m_loadingCode.m_second, m_loadingCode.m_variant);
    if (m_retries <= 3) {
        m_retries++;
        controller()->device().functions()->databaseLanguage()->setFirst(m_loadingCode.m_first);
        controller()->device().functions()->databaseLanguage()->setSecond(m_loadingCode.m_second);
        controller()->device().functions()->databaseLanguage()->setVariant(m_loadingCode.m_variant);
        controller()->device().functions()->databaseLanguage()->send();
        m_isLoadStarted = 0;
    } else {
        trace.warning(s_requestedLanguageCouldNotBeLoadAfter5Trys);
        controller()->setLANG_LoadStatus(LOAD_FAILED);
        setState(STATE_OPERABLE);
    }
}

int CGNavDevLANGDBSM::findLanguage(CGNavDevLanguageCode code, int &language)
{
    CHBTrace trace(&traceTopicLANGDB);
    for (int i = 0; navDevLanguageCodes[i].m_second != 'X' && navDevLanguageCodes[i].m_first != 'X'; i++) {
        if (navDevLanguageCodes[i] == code) {
            language = i;
            if (trace.isEnabled(64))
                trace.debug(s_languageFoundInTableId, language);
            return 1;
        }
    }
    return 0;
}

int CGNavDevLANGDBSM::findSpeakerId(CGNavDevLanguageCode code, unsigned char &speakerId)
{
    CHBTrace trace(&traceTopicLANGDB);
    for (int i = 0; i < m_speakers.count(); i++) {
        if (m_speakers.at(i).code() == code) {
            speakerId = i + 1;
            if (trace.isEnabled(64))
                trace.debug(s_speakerFoundForLanguage0x0x0x, speakerId, (unsigned char)code.m_first, (unsigned char)code.m_second, code.m_first, code.m_second, code.m_variant);
            return 1;
        }
    }
    if (trace.isEnabled(64))
        trace.debug(s_noSpeakerFoundForLanguage0x0x0x, (unsigned char)code.m_first, (unsigned char)code.m_second, code.m_first, code.m_second, code.m_variant);
    return 0;
}

int CGNavDevLANGDBSM::loadPending()
{
    CHBTrace trace(&traceTopicLANGDB);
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
            trace.debug(s_loadingOfPendingLanguage0x0x0x, m_loadingLanguage, (unsigned char)m_loadingCode.m_first, (unsigned char)m_loadingCode.m_second, m_loadingCode.m_first, m_loadingCode.m_second, m_loadingCode.m_variant);
        if (m_loadingSpeakerId != 0 && m_loadingSpeakerId <= m_speakers.count()) {
            m_loadingCode = m_speakers.at(m_loadingSpeakerId - 1).code();
            if (trace.isEnabled(64))
                trace.debug(s_languageDefinedBySpeaker0x0x0x, m_loadingSpeakerId, (unsigned char)m_loadingCode.m_first, (unsigned char)m_loadingCode.m_second, m_loadingCode.m_first, m_loadingCode.m_second, m_loadingCode.m_variant);
        } else {
            unsigned char speakerId;
            if (findSpeakerId(m_loadingCode, speakerId) != 1) {
                trace.warning(s_demandedLanguageSpeakerNotAvailInDatabase);
                controller()->setLANG_LoadStatus(LOAD_FAILED);
                setState(STATE_OPERABLE);
                return 0;
            }
        }
        controller()->device().functions()->databaseLanguage()->setFirst(m_loadingCode.m_first);
        controller()->device().functions()->databaseLanguage()->setSecond(m_loadingCode.m_second);
        controller()->device().functions()->databaseLanguage()->setVariant(m_loadingCode.m_variant);
        controller()->device().functions()->databaseLanguage()->send();
        setState(STATE_LOADING_LANGUAGE);
        return 1;
    }
    return 0;
}
