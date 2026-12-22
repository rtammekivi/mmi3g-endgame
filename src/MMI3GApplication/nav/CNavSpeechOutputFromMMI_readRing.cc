/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CHBMessageAddressC1Ev=0x08defd08 _ZN17CHBMessageAddressD1Ev=0x08defd54 _ZN21CNavSpeakerListRingSpC1EPK15SNavSpeakerList=0x081f1b54 _ZN21CNavSpeakerListRingSpD1Ev=0x081f19c4 _ZN18CNavSpeechLanguageC1Ev=0x08e3bfb4 _ZN18CNavSpeechLanguageD1Ev=0x08e3c004 */
#include "CSNCNavSpeechOutputImpl.h"

extern const CHBTraceInfo traceTriggerVoiceOutput __asm__("d_09a76958");
extern const CHBTraceInfo traceAvailableSpeakers __asm__("d_09a76964");
extern const CHBTraceInfo traceReadRingSpeicher __asm__("d_09a76970");
extern const char textSpeakersVectorError[] __asm__("s_09415444");
extern const char textTriggerVectorError[] __asm__("s_09415478");
extern const char textAvailableLanguagesResult[] __asm__("s_094154b0");
extern const char textLanguageResult[] __asm__("s_094154dc");
extern const char textAvailableSpeakersResult[] __asm__("s_09415500");
extern const char textSpeakerResult[] __asm__("s_0941552c");
extern const char textTriggerVoiceOutputResult[] __asm__("s_09415550");
extern const char textVoiceOutputResult[] __asm__("s_0941557c");
extern const char textUnknown[] __asm__("s_094155a4");

enum {
    ACR_SPEECH_AVAILABLELANGUAGES_RESULT = 3018,
    ACR_SPEECH_AVAILABLESPEAKERS_RESULT = 3020,
    ACR_SPEECH_LANGUAGE_RESULT = 3022,
    ACR_SPEECH_SPEAKER_RESULT = 3024,
    ACR_SPEECH_TRIGGERVOICEOUTPUT_RESULT = 3043,
    ACR_SPEECH_VOICEOUTPUT_RESULT = 3045
};

void CNavSpeechOutputFromMMI::readAvailableSpeakers(const SNavCoreMessage *message)
{
    CHBTrace trace(&traceAvailableSpeakers);
    CNavSpeakerListRingSp speakers((const SNavSpeakerList *)(message + 1));
    CHBMessageAddress client;
    if (message->m_auftragsnummer && !m_impl->m_auftragVector.take(client, message->m_auftragsnummer))
        trace.info(textSpeakersVectorError, message->m_auftragsnummer);
    if (speakers.size() >= 0) {
        CNavSpeechLanguage language;
        if (speakers.size() == 0)
            language = m_language;
        else
            language = speakers.language();
        m_impl->availableSpeakersResult(client, language, speakers);
    }
}

void CNavSpeechOutputFromMMI::readTriggerVoiceOutput(const SNavCoreMessage *message)
{
    CHBTrace trace(&traceTriggerVoiceOutput);
    CHBMessageAddress client;
    if (m_impl->m_auftragVector.take(client, message->m_auftragsnummer)) {
        unsigned short result = ((const SSpeechResult *)message)->m_result;
        m_impl->triggerVoiceOutputResult(client, result);
    } else {
        trace.warning(textTriggerVectorError, message->m_auftragsnummer);
    }
}

void CNavSpeechOutputFromMMI::readRingSpeicher()
{
    CHBTrace trace(&traceReadRingSpeicher);
    int size = 0;
    const SNavCoreMessage *message = speechRingSpeicherMMI.peekData(&size, 0);
    if (speechRingSpeicherMMI.isReadOk() && message) {
        switch (message->m_auftragstyp) {
        case ACR_SPEECH_AVAILABLELANGUAGES_RESULT:
            trace.info(textAvailableLanguagesResult);
            readAvailableLanguages(message);
            break;
        case ACR_SPEECH_LANGUAGE_RESULT:
            trace.info(textLanguageResult);
            readLanguage(message);
            break;
        case ACR_SPEECH_AVAILABLESPEAKERS_RESULT:
            trace.info(textAvailableSpeakersResult);
            readAvailableSpeakers(message);
            break;
        case ACR_SPEECH_SPEAKER_RESULT:
            trace.info(textSpeakerResult);
            readSpeaker(message);
            break;
        case ACR_SPEECH_TRIGGERVOICEOUTPUT_RESULT:
            trace.info(textTriggerVoiceOutputResult);
            readTriggerVoiceOutput(message);
            break;
        case ACR_SPEECH_VOICEOUTPUT_RESULT:
            trace.info(textVoiceOutputResult);
            readVoiceOutput(message);
            break;
        default:
            trace.info(textUnknown, message->m_auftragstyp);
            break;
        }
    }
}
