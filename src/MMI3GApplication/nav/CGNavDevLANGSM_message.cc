/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN13CGNavDevVoiceC1EhRK9CHBString=0x0833a720 _ZN15CGNavDevSpeakerC1ERK20CGNavDevLanguageCodeRK9CHBString=0x0833a830 _ZN15CGNavDevSpeakerD1Ev=0x08100d5c _ZN20CGNavDevLanguageCodeC1Ev=0x0833a654 _ZN25CGNavDevAvailableLanguageC1Ev=0x08e3bfb4 _ZN25CGNavDevAvailableLanguageD1Ev=0x08e3c004 _ZN25CGNavDevAvailableSpeakersC1Ei=0x08e3274c _ZN25CGNavDevAvailableSpeakersD1Ev=0x08e32ba4 _ZN26CGNavDevAvailableLanguagesC1Ei=0x08e3b8ac _ZN26CGNavDevAvailableLanguagesD1Ev=0x08e3bbe4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 memcpy=0x08049910 */
#include "CGNavDevCtrl.h"
#include "CGNavDevLANGSM.h"

extern const char s_receviedFullyOperableFirstTimeCheckForPending[] __asm__("s_098410f8");
extern const char s_receviedFullyOperableFirstTimeGetLanguages[] __asm__("s_09841130");
extern const char s_receviedAvailableLanguagesSize[] __asm__("s_09841164");
extern const char s_format[] __asm__("s_0984118c");
extern const char s_requestSpeakerFor[] __asm__("s_09841194");
extern const char s_receivedPropertyUpdateAvailableLanguagesUndemandedIgnored[] __asm__("s_098411ac");
extern const char s_receviedAvailableSpeakerCountryReqSize[] __asm__("s_098411f0");
extern const char s_format2[] __asm__("s_09841228");
extern const char s_speakerForAllLanguagesLoadedGoToOperableCheckPending[] __asm__("s_09841234");
extern const char s_receivedPropertyUpdateAvailableSpeakerUndemandedIgnored[] __asm__("s_09841278");
extern const char s_receivedSpeechLanguage0x0x0x[] __asm__("s_098412b8");
extern const char s_loadingLanguageMatchesNavLang[] __asm__("s_098412e8");
extern const char s_languageFoundInTableAtPosition[] __asm__("s_0984130c");
extern const char s_couldNotFindLanguageInTable[] __asm__("s_09841334");
extern const char s_receivedSpeechSpeakerWhileLoading0xLoadStatus[] __asm__("s_09841358");
extern const char s_loadingLanguageFinished[] __asm__("s_09841394");
extern const char s_loadingSpeechSpeakerFailedWrongSpeakerDelivered[] __asm__("s_098413b0");
extern const char s_receivedSpeechSpeaker0xLoadStatus[] __asm__("s_098413e8");
extern const char s_loadingSpeakerMatchesSpeaker[] __asm__("s_09841418");
extern const char s_eventNotProcessedWithFuncIDCurrentState[] __asm__("s_0984143c");
extern const CHBTraceInfo traceNavigationTopicLANG __asm__("d_09d0f578");

void CGNavDevLANGSM::processMessage(const CGNavDevMessage &message)
{
    CHBTrace trace(&traceNavigationTopicLANG);
    if (message.functionId() == 0x23c) {
        if (controller()->device().functions()->operability()->status().get() == 2) {
            if (trace.isEnabled(64))
                trace.debug(s_receviedFullyOperableFirstTimeCheckForPending);
            removeObservation(0x23c);
            setState(STATE_LOADING_AVAILABLE_LANGUAGES);
            if (trace.isEnabled(64))
                trace.debug(s_receviedFullyOperableFirstTimeGetLanguages);
            controller()->device().functions()->speechLanguages()->prepare();
            controller()->device().functions()->speechLanguages()->send();
        }
        return;
    }
    if (message.functionId() == 0x448 && state() == STATE_LOADING_AVAILABLE_LANGUAGES) {
        CGNavDevAvailableLanguages languages(16);
        controller()->device().speech().languages(languages);
        CGNavDevLanguageCode code;
        CHBString name;
        if (trace.isEnabled(64))
            trace.debug(s_receviedAvailableLanguagesSize, languages.count());
        for (int i = 0; i < languages.count(); i++) {
            languages.at(i).get(code.m_first, code.m_second, code.m_variant, name);
            m_speakers.append(CGNavDevSpeaker(code, name));
            if (trace.isEnabled(64))
                trace.debug(s_format, m_speakers.at(i).toString().c_str());
        }
        m_speakerIndex = 0;
        if (m_speakerIndex < m_speakers.count()) {
            if (trace.isEnabled(64))
                trace.debug(s_requestSpeakerFor, m_speakers.at(m_speakerIndex).toString().c_str());
            setState(STATE_LOADING_AVAILABLE_SPEAKERS);
            controller()->device().speech().requestSpeakers(m_speakers.at(m_speakerIndex).code().m_first, m_speakers.at(m_speakerIndex).code().m_second, m_speakers.at(m_speakerIndex).code().m_variant);
        }
        return;
    }
    if (message.functionId() == 0x448) {
        if (trace.isEnabled(64))
            trace.debug(s_receivedPropertyUpdateAvailableLanguagesUndemandedIgnored);
        return;
    }
    if (message.functionId() == 0x44a && state() == STATE_LOADING_AVAILABLE_SPEAKERS) {
        CGNavDevAvailableSpeakers speakers(16);
        CGNavDevAvailableLanguage language;
        CGNavDevLanguageCode code;
        controller()->device().speech().speakers(language, speakers);
        language.get(code.m_first, code.m_second, code.m_variant);
        if (trace.isEnabled(64))
            trace.debug(s_receviedAvailableSpeakerCountryReqSize, code.toString().c_str(), m_speakers.at(m_speakerIndex).code().toString().c_str(), speakers.count());
        if (code == m_speakers.at(m_speakerIndex).code()) {
            for (int i = 0; i < speakers.count(); i++)
                m_speakers.at(m_speakerIndex).voices().append(CGNavDevVoice(speakers.at(i).id(), speakers.at(i).name()));
            if (trace.isEnabled(64))
                trace.debug(s_format2, m_speakerIndex, m_speakers.at(m_speakerIndex).toString().c_str());
            m_speakerIndex++;
            if (m_speakerIndex < m_speakers.count()) {
                if (trace.isEnabled(64))
                    trace.debug(s_requestSpeakerFor, m_speakers.at(m_speakerIndex).toString().c_str());
                setState(STATE_LOADING_AVAILABLE_SPEAKERS);
                controller()->device().speech().requestSpeakers(m_speakers.at(m_speakerIndex).code().m_first, m_speakers.at(m_speakerIndex).code().m_second, m_speakers.at(m_speakerIndex).code().m_variant);
            } else {
                if (trace.isEnabled(64))
                    trace.debug(s_speakerForAllLanguagesLoadedGoToOperableCheckPending);
                setState(STATE_OPERABLE);
                controller()->setLANG_AvailableLangSpeaker(m_speakers);
                loadPending();
            }
        }
        return;
    }
    if (message.functionId() == 0x44a) {
        if (trace.isEnabled(64))
            trace.debug(s_receivedPropertyUpdateAvailableSpeakerUndemandedIgnored);
        return;
    }
    if (message.functionId() == 0x449) {
        CGNavDevLanguageCode code;
        code.m_first = controller()->device().functions()->speechLanguage()->first().get();
        code.m_second = controller()->device().functions()->speechLanguage()->second().get();
        code.m_variant = controller()->device().functions()->speechLanguage()->variant().get();
        int language = 0;
        if (trace.isEnabled(64))
            trace.debug(s_receivedSpeechLanguage0x0x0x, (unsigned char)code.m_first, (unsigned char)code.m_second, code.m_first, code.m_second, code.m_variant);
        if (m_loadingCode == code) {
            if (trace.isEnabled(64))
                trace.debug(s_loadingLanguageMatchesNavLang, m_loadingLanguage);
            m_language = m_loadingLanguage;
            m_code = m_loadingCode;
        } else {
            int i;
            for (i = 0; navDevLanguageCodes[i].m_second != 'X' && navDevLanguageCodes[i].m_first != 'X'; i++) {
                if (navDevLanguageCodes[i] == code) {
                    language = i;
                    if (trace.isEnabled(64))
                        trace.debug(s_languageFoundInTableAtPosition, i);
                    break;
                }
            }
            if (!(navDevLanguageCodes[i] == code))
                trace.warning(s_couldNotFindLanguageInTable, code.toString().c_str());
            if (language > 0)
                m_language = language;
        }
        controller()->setLANG_CurrentLanguage(m_language);
        return;
    }
    if (message.functionId() == 0x44b && state() == STATE_LOADING_SPEAKER) {
        unsigned char speaker = controller()->device().functions()->speechSpeaker()->speaker().get();
        m_loadProgress = controller()->device().functions()->speechSpeaker()->loadStatus().get();
        if (trace.isEnabled(64))
            trace.debug(s_receivedSpeechSpeakerWhileLoading0xLoadStatus, speaker, m_loadProgress);
        controller()->setLANG_LoadProgress(m_loadProgress);
        if (m_loadProgress == 0)
            m_isLoadStarted = 1;
        if (m_loadProgress == 255) {
            int status = LOAD_STARTED;
            if (m_requestedSpeaker == speaker) {
                if (trace.isEnabled(64))
                    trace.debug(s_loadingLanguageFinished);
                m_speakerId = m_loadingSpeakerId;
                controller()->setLANG_CurrentSpeaker(m_speakerId);
                status = LOAD_FINISHED;
            } else if (m_isLoadStarted == 1) {
                m_isLoadStarted = 0;
                trace.warning(s_loadingSpeechSpeakerFailedWrongSpeakerDelivered);
                status = LOAD_FAILED;
            } else {
                retry();
                return;
            }
            setState(STATE_OPERABLE);
            if (loadPending() == 0)
                controller()->setLANG_LoadStatus(status);
        }
        return;
    }
    if (message.functionId() == 0x44b) {
        unsigned char speaker = controller()->device().functions()->speechSpeaker()->speaker().get();
        m_loadProgress = controller()->device().functions()->speechSpeaker()->loadStatus().get();
        if (trace.isEnabled(64))
            trace.debug(s_receivedSpeechSpeaker0xLoadStatus, speaker, m_loadProgress);
        controller()->setLANG_LoadProgress(m_loadProgress);
        if (m_requestedSpeaker == speaker) {
            if (trace.isEnabled(64))
                trace.debug(s_loadingSpeakerMatchesSpeaker, m_loadingSpeakerId);
        } else {
            m_speakerId = speaker;
        }
        if (m_loadProgress == 255)
            loadPending();
        controller()->setLANG_CurrentSpeaker(m_speakerId);
        return;
    }
    trace.warning(s_eventNotProcessedWithFuncIDCurrentState, mostFunctionName(message.functionId()), message.functionId(), stateText().c_str());
}
