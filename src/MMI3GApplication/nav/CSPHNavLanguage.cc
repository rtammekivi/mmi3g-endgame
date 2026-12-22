/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN11CNavSpeakerC1Ev=0x0833a87c _ZN11CNavSpeakerD1Ev=0x08100d5c */
#include "CSPHNavLanguage.h"

extern const CHBTraceInfo traceSpeaker __asm__("d_09ce0b50");
extern const CHBTraceInfo traceLanguage __asm__("d_09ce0b5c");
extern const CHBTraceInfo traceResponse __asm__("d_09ce0b68");
extern const char noLanguage[] __asm__("d_0956c78c");
extern const char sCSPHNavLanguageResponseSetLanguageResultD[] __asm__("s_0956c4e0");
extern const char sCSPHNavLanguageResponseSetLanguageFailedStartRetry[] __asm__("s_0956c510");
extern const char sCSPHNavLanguageResponseSetLanguageFailedNoRetryPossible[] __asm__("s_0956c54c");
extern const char sCSPHNavLanguageRequestAFATriggerVoiceOutputExFailedResultD[] __asm__("s_0956c58c");
extern const char sCSPHNavLanguageRequestSetLanguageFailedResDStartRetry[] __asm__("s_0956c628");
extern const char sCCCC[] __asm__("s_0956c668");
extern const char sCC[] __asm__("s_0956c674");
extern const char sGR4S[] __asm__("s_0956c67c");
extern const char sCSPHNavLanguageCheckLanguagesSetNLGLanguageToS[] __asm__("s_0956c684");
extern const char sCSPHNavLanguageGetBestMatchingTTSLanguageFoundS[] __asm__("s_0956c6d8");
extern const char sCSPHNavLanguageGetTTSLanguageFromSpeakerIdIdDFound[] __asm__("s_0956c710");
extern const char sCSPHNavLanguageGetTTSLanguageFromSpeakerIdIdDNotFound[] __asm__("s_0956c74c");
extern const char sCSPHNavLanguageGetBestMatchingNavSpeakerFoundS[] __asm__("s_0956c790");
extern const char sCSPHNavLanguageGetSpeakerIdFromTTSLanguageIdDFound[] __asm__("s_0956c7c8");
extern const char sCSPHNavLanguageGetSpeakerIdFromTTSLanguageNoSpeakerIdAvailable[] __asm__("s_0956c804");
extern const char sCSPHNavLanguageCheckLanguagesWaitForAvailableSpeakers[] __asm__("s_0956c84c");
extern const char sCSPHNavLanguageCheckLanguagesWaitForAvailableTtsLanguages[] __asm__("s_0956c888");
extern const char sCSPHNavLanguageCheckLanguagesWaitForValidNavSpeaker0[] __asm__("s_0956c8cc");
extern const char sCSPHNavLanguageCheckLanguagesWaitForValidLanguageToSet[] __asm__("s_0956c90c");
extern const char sCSPHNavLanguageCheckLanguagesCurrentTTSLanguageS[] __asm__("s_0956c94c");
extern const char sCSPHNavLanguageCheckLanguagesLanguageSNotFoundAsTTSLanguage[] __asm__("s_0956c98c");
extern const char sCSPHNavLanguageCheckLanguagesRestartTheRouteGuidanceAfterChangingThe[] __asm__("s_0956c9d8");
extern const char sCSPHNavLanguageCheckLanguagesWaitingForTTSLanguage[] __asm__("s_0956ca30");
extern const char sCSPHNavLanguageCheckLanguagesDoNotChangeLanguage[] __asm__("s_0956ca6c");
extern const char sCSPHNavLanguageCheckLanguagesLangSNotFoundSwitchToEn[] __asm__("s_0956caa4");
extern const char sEnGb[] __asm__("s_0956caec");
extern const char sCSPHNavLanguageCheckLanguagesStopTheRouteGuidance[] __asm__("s_0956caf4");
extern const char sCSPHNavLanguageCheckLanguagesWaitForRouteGuidanceToStop[] __asm__("s_0956cb2c");
extern const char sCSPHNavLanguageCheckLanguagesWaitForNaviToStopSpeaking[] __asm__("s_0956cb6c");
extern const char sCSPHNavLanguageCheckLanguagesSetDbLangSIdD[] __asm__("s_0956cbac");
extern const char sCSPHNavLanguageCheckLanguagesUnchangedDbLangSIdD[] __asm__("s_0956cbe8");
extern const char sCSPHNavLanguageCheckLanguagesSetTTSLanguageToS[] __asm__("s_0956cc2c");
extern const char sCSPHNavLanguageCheckLanguagesTtsLanguageUnchangedSendEmptyLanguageTo[] __asm__("s_0956cc68");
extern const char sCSPHNavLanguageCheckLanguagesSendUnchangedLanguageSToHMI[] __asm__("s_0956ccbc");
extern const char sCSPHNavLanguageCheckLanguagesCouldNotResolveLangS[] __asm__("s_0956cd00");
extern const char sCSPHNavLanguageSetAvailableTTSLanguagesDDS[] __asm__("s_0956cd78");
extern const char sCSPHNavLanguageOnLanguageUpdateCurrentTtsLanguageS[] __asm__("s_0956cddc");
extern const char sCPNavUpdateCtrlProcessEventRetrySetTheLanguageSAgain[] __asm__("s_0956ce18");
extern const char sCSPHNavLanguageSetAvailableNavLanguagesDDS[] __asm__("s_0956ce58");

void CSPHNavLanguage::responseSetLanguage(const int &result)
{
    CHBTrace trace(&traceResponse);
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavLanguageResponseSetLanguageResultD, result);
    switch (result) {
    case 1:
    case 2:
    case 3:
    case 6:
    case 7:
    case 9:
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavLanguageResponseSetLanguageFailedStartRetry);
        m_retryTimer.start(10000, 1);
        break;
    case 0:
        break;
    default:
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavLanguageResponseSetLanguageFailedNoRetryPossible);
        break;
    }
}

void CSPHNavLanguage::requestAFA_TriggerVoiceOutputExFailed(int result)
{
    CHBTrace trace(&traceResponse);
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavLanguageRequestAFATriggerVoiceOutputExFailedResultD, result);
    if (result == 0x204 || result == 0x205) {
        m_retryTimer.start(1000, 1);
        m_isVoiceOutputFailed = 1;
    }
}

void CSPHNavLanguage::requestSetLanguageFailed(int result)
{
    CHBTrace trace(&traceResponse);
    switch (result) {
    case 0:
    case 0x200:
    case 0x202:
        break;
    default:
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavLanguageRequestSetLanguageFailedResDStartRetry, result);
        m_retryTimer.start(10000, 1);
        break;
    }
}

CHBString CSPHNavLanguage::languageName(const CLanguageCode &code)
{
    CHBString name;
    unsigned short country = code.m_country;
    if (country)
        name.format(sCCCC, code.m_first, code.m_second, (country >> 10 & 31) + '@', (country >> 5 & 31) + '@');
    else
        name.format(sCC, code.m_first, code.m_second);
    return name;
}

void CSPHNavLanguage::setNLGLanguage()
{
    CHBTrace trace(&traceLanguage);
    CHBString value;
    value.format(sGR4S, m_language.c_str());
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavLanguageCheckLanguagesSetNLGLanguageToS, m_language.c_str());
    m_device.setProperty(1, 5, value);
}

CHBString CSPHNavLanguage::getBestMatchingTTSLanguage(const CLanguageCode &code)
{
    CHBTrace trace(&traceSpeaker);
    CHBString language(languageName(code));
    CHBString best;
    unsigned int bestLength = 0;
    for (int i = 0; i < m_ttsLanguages.count(); i++) {
        CHBString candidate(m_ttsLanguages.at(i));
        unsigned int length = 0;
        while (length < candidate.length() && length < language.length()
               && candidate.at(length) == language.at(length))
            length++;
        if (length > bestLength) {
            bestLength = length;
            if (length > 1)
                best = candidate;
        }
    }
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavLanguageGetBestMatchingTTSLanguageFoundS, best.c_str());
    return best;
}

int CSPHNavLanguage::isTTSLanguageAvailable(const CHBString &language)
{
    int isAvailable = 0;
    CHBTrace trace(&traceSpeaker);
    for (int i = 0; i < m_ttsLanguages.count(); i++) {
        if (m_ttsLanguages.at(i) == language) {
            isAvailable = 1;
            break;
        }
    }
    return isAvailable;
}

CHBString CSPHNavLanguage::getTTSLanguageFromSpeakerId(int id)
{
    CHBTrace trace(&traceSpeaker);
    for (int i = 0; i < m_speakers.count(); i++) {
        if (m_speakers.at(i).m_ids.count() > 0 && id == m_speakers.at(i).m_ids.at(0)) {
            if (trace.isEnabled(64))
                trace.debug(sCSPHNavLanguageGetTTSLanguageFromSpeakerIdIdDFound, id);
            return getBestMatchingTTSLanguage(m_speakers.at(i).m_code);
        }
    }
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavLanguageGetTTSLanguageFromSpeakerIdIdDNotFound, id);
    return noLanguage;
}

CNavSpeaker CSPHNavLanguage::getBestMatchingNavSpeaker(const CHBString &language)
{
    CHBTrace trace(&traceSpeaker);
    CNavSpeaker speaker;
    unsigned int bestLength = 0;
    CHBString best;
    for (int i = 0; i < m_speakers.count(); i++) {
        CHBString candidate(languageName(m_speakers.at(i).m_code));
        unsigned int length = 0;
        while (length < language.length() && length < candidate.length()
               && language.at(length) == candidate.at(length))
            length++;
        if (length > bestLength) {
            bestLength = length;
            if (length > 1) {
                best = candidate;
                speaker = m_speakers.at(i);
            }
        }
    }
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavLanguageGetBestMatchingNavSpeakerFoundS, best.c_str());
    return speaker;
}

int CSPHNavLanguage::getSpeakerIdFromTTSLanguage(const CHBString &language)
{
    CHBTrace trace(&traceSpeaker);
    CNavSpeaker speaker(getBestMatchingNavSpeaker(language));
    if (speaker.m_ids.count() > 0) {
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavLanguageGetSpeakerIdFromTTSLanguageIdDFound, speaker.m_ids.at(0));
        return speaker.m_ids.at(0);
    }
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavLanguageGetSpeakerIdFromTTSLanguageNoSpeakerIdAvailable);
    return -1;
}

void CSPHNavLanguage::checkLanguages()
{
    CHBTrace trace(&traceLanguage);
    if (m_speakers.count() == 0) {
        if (m_isLanguagePending && trace.isEnabled(64))
            trace.debug(sCSPHNavLanguageCheckLanguagesWaitForAvailableSpeakers);
        return;
    }
    if (m_ttsLanguages.count() == 0) {
        if (m_isLanguagePending && trace.isEnabled(64))
            trace.debug(sCSPHNavLanguageCheckLanguagesWaitForAvailableTtsLanguages);
        return;
    }
    if (m_speakerId == 0) {
        if (m_isLanguagePending && trace.isEnabled(64))
            trace.debug(sCSPHNavLanguageCheckLanguagesWaitForValidNavSpeaker0);
        return;
    }
    if (m_requestedLanguage.isEmpty()) {
        m_requestedLanguage = getTTSLanguageFromSpeakerId(m_speakerId);
        if (m_requestedLanguage.isEmpty()) {
            if (m_isLanguagePending && trace.isEnabled(64))
                trace.debug(sCSPHNavLanguageCheckLanguagesWaitForValidLanguageToSet);
            return;
        }
    }
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavLanguageCheckLanguagesCurrentTTSLanguageS, m_ttsLanguage.c_str());
    if (isTTSLanguageAvailable(m_requestedLanguage)) {
        m_language = m_requestedLanguage;
    } else {
        m_language = m_ttsLanguage;
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavLanguageCheckLanguagesLanguageSNotFoundAsTTSLanguage, m_requestedLanguage.c_str());
    }
    if (m_isReportPending && getSpeakerIdFromTTSLanguage(m_requestedLanguage) == m_speakerId && m_ttsLanguage == m_language) {
        m_isReportPending = 0;
        m_presenter->setCurrentLanguage(m_requestedLanguage);
    }
    if (m_isGuidanceStopped && getSpeakerIdFromTTSLanguage(m_requestedLanguage) == m_speakerId && m_ttsLanguage == m_language) {
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavLanguageCheckLanguagesRestartTheRouteGuidanceAfterChangingThe);
        m_presenter->restartGuidance();
        m_isGuidanceStopped = 0;
    }
    if (m_ttsLanguage.isEmpty()) {
        if (m_isLanguagePending && trace.isEnabled(64))
            trace.debug(sCSPHNavLanguageCheckLanguagesWaitingForTTSLanguage);
        return;
    }
    if (!m_isLanguagePending) {
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavLanguageCheckLanguagesDoNotChangeLanguage);
        return;
    }
    int id = getSpeakerIdFromTTSLanguage(m_requestedLanguage);
    if (id == -1) {
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavLanguageCheckLanguagesLangSNotFoundSwitchToEn, m_requestedLanguage.c_str());
        m_requestedLanguage = CHBString(sEnGb);
        if (isTTSLanguageAvailable(m_requestedLanguage))
            m_language = m_requestedLanguage;
        id = getSpeakerIdFromTTSLanguage(m_requestedLanguage);
    }
    if (m_isGuidanceActive && (m_language != m_ttsLanguage || id != m_speakerId)) {
        if (!m_isGuidanceStopped) {
            if (trace.isEnabled(64))
                trace.debug(sCSPHNavLanguageCheckLanguagesStopTheRouteGuidance);
            m_presenter->stopGuidance();
            m_isGuidanceStopped = 1;
        }
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavLanguageCheckLanguagesWaitForRouteGuidanceToStop);
        return;
    }
    if (m_isSpeaking) {
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavLanguageCheckLanguagesWaitForNaviToStopSpeaking);
        return;
    }
    if (id != -1) {
        if (id != m_speakerId) {
            if (trace.isEnabled(64))
                trace.debug(sCSPHNavLanguageCheckLanguagesSetDbLangSIdD, m_requestedLanguage.c_str(), id);
            m_presenter->m_device->setSpeaker(0, 3, id);
        } else {
            if (trace.isEnabled(64))
                trace.debug(sCSPHNavLanguageCheckLanguagesUnchangedDbLangSIdD, m_requestedLanguage.c_str(), id);
        }
        m_isLanguagePending = 0;
        m_isReportPending = 1;
        setNLGLanguage();
        if (m_ttsLanguage != m_language) {
            if (trace.isEnabled(64))
                trace.debug(sCSPHNavLanguageCheckLanguagesSetTTSLanguageToS, m_language.c_str());
            setTTSLanguage(m_language);
            m_retryTimer.start(10000, 1);
        } else {
            if (trace.isEnabled(64))
                trace.debug(sCSPHNavLanguageCheckLanguagesTtsLanguageUnchangedSendEmptyLanguageTo);
            m_presenter->setCurrentLanguage(noLanguage);
            if (trace.isEnabled(64))
                trace.debug(sCSPHNavLanguageCheckLanguagesSendUnchangedLanguageSToHMI, m_requestedLanguage.c_str());
            m_presenter->setCurrentLanguage(m_requestedLanguage);
        }
    } else {
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavLanguageCheckLanguagesCouldNotResolveLangS, m_requestedLanguage.c_str());
    }
}

void CSPHNavLanguage::setAvailableTTSLanguages(const CNavStringList &languages)
{
    m_ttsLanguages = languages;
    CHBTrace trace(&traceLanguage);
    for (int i = 0; i < languages.count(); i++) {
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavLanguageSetAvailableTTSLanguagesDDS, i, languages.count(), languages.at(i).c_str());
    }
    m_presenter->setAvailableTTSLanguages(languages);
    if (m_ttsLanguage != m_requestedLanguage)
        m_isLanguagePending = 1;
    checkLanguages();
}

void CSPHNavLanguage::onLanguageUpdate(const CHBString &language, const int &status)
{
    CHBTrace trace(&traceResponse);
    if (status == 2) {
        m_ttsLanguage = language;
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavLanguageOnLanguageUpdateCurrentTtsLanguageS, m_ttsLanguage.c_str());
        checkLanguages();
    }
}

void CSPHNavLanguage::processEvent(const CNavTimerEvent &event)
{
    CHBTrace trace(&traceSpeaker);
    if (*event.m_timer == m_retryTimer) {
        if (getSpeakerIdFromTTSLanguage(m_requestedLanguage) != m_speakerId || m_ttsLanguage != m_language
            || m_isVoiceOutputFailed) {
            m_isVoiceOutputFailed = 0;
            if (trace.isEnabled(64))
                trace.debug(sCPNavUpdateCtrlProcessEventRetrySetTheLanguageSAgain, m_requestedLanguage.c_str());
            setLanguage(m_requestedLanguage);
        }
    }
}

void CSPHNavLanguage::setAvailableNavLanguages(const CNavSpeakerList &languages)
{
    m_speakers = languages;
    CHBTrace trace(&traceResponse);
    for (int i = 0; i < languages.count(); i++) {
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavLanguageSetAvailableNavLanguagesDDS, i, languages.count(),
                        languageName(languages.at(i).m_code).c_str());
    }
    checkLanguages();
}
