/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN13CGNavDevVoiceC1EhRK9CHBString=0x0833a720 _ZN15CGNavDevSpeakerC1ERK20CGNavDevLanguageCodeRK9CHBString=0x0833a830 _ZN15CGNavDevSpeakerD1Ev=0x08100d5c _ZN20CGNavDevLanguageCodeC1Ev=0x0833a654 _ZN26CGNavDevAvailableLanguagesC1Ei=0x08e3b8ac _ZN26CGNavDevAvailableLanguagesD1Ev=0x08e3bbe4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 memcpy=0x08049910 */
#include "CGNavDevCtrl.h"
#include "CGNavDevLANGSM.h"

extern const char s_receviedFullyOperableFirstTimeCheckForPending[] __asm__("s_09840b28");
extern const char s_receviedFullyOperableFirstTimeGetDBLanguages[] __asm__("s_09840b60");
extern const char s_receviedAvailableDBLanguagesSize[] __asm__("s_09840b94");
extern const char s_format[] __asm__("s_09840bc0");
extern const char s_goToOperableCheckPending[] __asm__("s_09840bc8");
extern const char s_receivedPropertyUpdateNavDatabaseAvailableLanguagesUndemande[] __asm__("s_09840bec");
extern const char s_receivedNavDatabaseLanguage0x0x0xLoad[] __asm__("s_09840c3c");
extern const char s_loadingLanguageMatchesNavLang[] __asm__("s_09840c78");
extern const char s_currentLanguageArrivesBeforeAvailableStore[] __asm__("s_09840c9c");
extern const char s_couldNotFindLanguageInTable[] __asm__("s_09840cd4");
extern const char s_loadingSpeechSpeakerFailedWrongSpeakerDelivered[] __asm__("s_09840cf8");
extern const char s_eventNotProcessedWithFuncIDCurrentState[] __asm__("s_09840d30");
extern const CHBTraceInfo traceTopicLANGDB __asm__("d_09d0f51c");

void CGNavDevLANGDBSM::processMessage(const CGNavDevMessage &message)
{
    CHBTrace trace(&traceTopicLANGDB);
    if (message.functionId() == 0x23c) {
        if (controller()->device().functions()->operability()->status().get() == 2) {
            if (trace.isEnabled(64))
                trace.debug(s_receviedFullyOperableFirstTimeCheckForPending);
            removeObservation(0x23c);
            m_isWaitingForLanguage = 1;
            if (trace.isEnabled(64))
                trace.debug(s_receviedFullyOperableFirstTimeGetDBLanguages);
            controller()->device().functions()->databaseLanguages()->prepare();
            controller()->device().functions()->databaseLanguages()->send();
        }
        return;
    }
    if (message.functionId() == 0x432) {
        if (m_isWaitingForLanguage == 1) {
            CGNavDevAvailableLanguages languages(16);
            controller()->device().database().languages(languages);
            CGNavDevLanguageCode code;
            CHBString name;
            if (trace.isEnabled(64))
                trace.debug(s_receviedAvailableDBLanguagesSize, languages.count());
            for (int i = 0; i < languages.count(); i++) {
                languages.at(i).get(code.m_first, code.m_second, code.m_variant, name);
                m_speakers.append(CGNavDevSpeaker(code, name));
                m_speakers.at(i).voices().append(CGNavDevVoice(i + 1, CHBString()));
                if (trace.isEnabled(64))
                    trace.debug(s_format, m_speakers.at(i).toString().c_str());
            }
            if (trace.isEnabled(64))
                trace.debug(s_goToOperableCheckPending);
            m_isWaitingForLanguage = 0;
            setState(STATE_OPERABLE);
            controller()->setLANG_AvailableLangSpeaker(m_speakers);
            if (loadPending() == 0) {
                if (findSpeakerId(m_code, m_speakerId) != 0)
                    controller()->setLANG_CurrentSpeaker(m_speakerId);
            }
        } else {
            trace.warning(s_receivedPropertyUpdateNavDatabaseAvailableLanguagesUndemande);
        }
        return;
    }
    if (message.functionId() == 0x433) {
        CGNavDevLanguageCode code;
        code.m_first = controller()->device().functions()->databaseLanguage()->first().get();
        code.m_second = controller()->device().functions()->databaseLanguage()->second().get();
        code.m_variant = controller()->device().functions()->databaseLanguage()->variant().get();
        m_loadProgress = controller()->device().functions()->databaseLanguage()->loadStatus().get();
        int language = 0;
        if (trace.isEnabled(64))
            trace.debug(s_receivedNavDatabaseLanguage0x0x0xLoad, (unsigned char)code.m_first, (unsigned char)code.m_second, code.m_first, code.m_second, code.m_variant, m_loadProgress);
        if (m_loadProgress == 0) {
            m_isLoadStarted = 1;
            controller()->setLANG_LoadProgress(m_loadProgress);
        } else if (m_loadProgress == 255) {
            int status = LOAD_STARTED;
            if (m_loadingCode == code) {
                if (trace.isEnabled(64))
                    trace.debug(s_loadingLanguageMatchesNavLang, m_loadingLanguage);
                m_language = m_loadingLanguage;
                m_code = m_loadingCode;
                if (findSpeakerId(m_code, m_speakerId) != 1)
                    m_speakerId = 0;
                setState(STATE_OPERABLE);
                if (loadPending() == 0) {
                    status = LOAD_FINISHED;
                    controller()->setLANG_LoadProgress(m_loadProgress);
                    controller()->setLANG_CurrentLanguage(m_language);
                    controller()->setLANG_CurrentSpeaker(m_speakerId);
                }
            } else if (findLanguage(code, language) != 1) {
                if (m_loadingLanguage == 0) {
                    m_code = code;
                    if (trace.isEnabled(64))
                        trace.debug(s_currentLanguageArrivesBeforeAvailableStore, code.toString().c_str());
                } else {
                    trace.warning(s_couldNotFindLanguageInTable, code.toString().c_str());
                }
            } else {
                m_language = language;
                if (m_loadingLanguage == 0) {
                    m_code = code;
                    setState(STATE_OPERABLE);
                    if (loadPending() == 0) {
                        status = LOAD_FINISHED;
                        controller()->setLANG_LoadProgress(m_loadProgress);
                        controller()->setLANG_CurrentLanguage(m_language);
                        if (findSpeakerId(m_code, m_speakerId) != 0)
                            controller()->setLANG_CurrentSpeaker(m_speakerId);
                    }
                } else {
                    if (m_isLoadStarted == 1) {
                        retry();
                        return;
                    }
                    trace.warning(s_loadingSpeechSpeakerFailedWrongSpeakerDelivered);
                    status = LOAD_FAILED;
                    setState(STATE_OPERABLE);
                }
            }
            controller()->setLANG_LoadProgress(m_loadProgress);
            controller()->setLANG_LoadStatus(status);
        } else {
            controller()->setLANG_LoadProgress(m_loadProgress);
        }
        return;
    }
    trace.warning(s_eventNotProcessedWithFuncIDCurrentState, mostFunctionName(message.functionId()), message.functionId(), stateText().c_str());
}
