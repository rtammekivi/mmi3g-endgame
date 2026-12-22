/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9SNavOrderC1EiRK17CHBMessageAddress=0x08e46c10 _ZN9SNavOrderD1Ev=0x08e46c2c */
#include "CSNCNavSpeechOutputImpl.h"

extern const CHBTraceInfo traceSendLanguage __asm__("d_09a7697c");
extern const CHBTraceInfo traceSpeaker __asm__("d_09a76994");
extern const CHBTraceInfo traceTriggerVoiceOutput __asm__("d_09a76988");
extern const char textFile[] __asm__("s_094153a0");
extern const char textLanguageError[] __asm__("s_094153bc");
extern const char textSpeakerError[] __asm__("s_09415408");
extern const char textTriggerError[] __asm__("s_094155e4");
extern const char textTriggerStored[] __asm__("s_09415618");

enum {
    ACR_SPEECH_AVAILABLESPEAKERS = 3019,
    ACR_SPEECH_LANGUAGE = 3021,
    ACR_SPEECH_SPEAKER = 3023,
    ACR_SPEECH_TRIGGERVOICEOUTPUT = 3042
};

bool CNavSpeechOutputFromMMI::sendLanguageToNavCore(SSpeechRequest &message, unsigned char language, unsigned char region, unsigned variant)
{
    bool isFailed = true;
    CHBTrace trace(&traceSendLanguage);
    message.m_language.m_language = language;
    message.m_language.m_region = region;
    message.m_language.m_variant = variant;
    if (speechRingSpeicherMMI.isInitAndStoreIsOk(0)) {
        if (speechRingSpeicherMMI.storeData(&message, 20))
            hbAssertFailed(190, textFile);
        else
            isFailed = false;
    }
    if (isFailed)
        trace.info(textLanguageError, message.m_auftragstyp);
    return !isFailed;
}

void CNavSpeechOutputFromMMI::requestLanguage(const CNavSpeechLanguage &language)
{
    SSpeechRequest message;
    unsigned char code = 0;
    unsigned char region = 0;
    unsigned short variant = 0;
    language.get(code, region, variant);
    message.m_auftragsnummer = 0;
    message.m_auftragstyp = ACR_SPEECH_LANGUAGE;
    sendLanguageToNavCore(message, code, region, variant);
}

void CNavSpeechOutputFromMMI::requestAvailableSpeakers(const CHBMessageAddress &client, const CNavSpeechLanguage &language)
{
    SSpeechRequest message;
    m_language = language;
    unsigned char code = 0;
    unsigned char region = 0;
    unsigned short variant = 0;
    language.get(code, region, variant);
    message.m_auftragsnummer = speechRingSpeicherMMI.nextAuftragsnummer();
    message.m_auftragstyp = ACR_SPEECH_AVAILABLESPEAKERS;
    if (sendLanguageToNavCore(message, code, region, variant)) {
        SNavOrder order(message.m_auftragsnummer, client);
        m_impl->m_auftragVector.append(order);
    }
}

void CNavSpeechOutputFromMMI::requestSpeaker(const unsigned char &speaker)
{
    CHBTrace trace(&traceSpeaker);
    SSpeechRequest message;
    message.m_auftragsnummer = 0;
    message.m_auftragstyp = ACR_SPEECH_SPEAKER;
    message.m_speaker.m_speaker = speaker;
    unsigned size = messageSize(&message, message.m_speaker);
    bool isFailed = true;
    if (speechRingSpeicherMMI.isInitAndStoreIsOk(0)) {
        if (speechRingSpeicherMMI.storeData(&message, size))
            hbAssertFailed(132, textFile);
        else
            isFailed = false;
    }
    if (isFailed)
        trace.info(textSpeakerError);
}

void CNavSpeechOutputFromMMI::requestTriggerVoiceOutput(const CHBMessageAddress &client, const unsigned short &kind,
                                                        const unsigned short &priority, const CHBString &text)
{
    CHBTrace trace(&traceTriggerVoiceOutput);
    SSpeechRequest message;
    int auftragsnummer = speechRingSpeicherMMI.nextAuftragsnummer();
    message.m_auftragsnummer = auftragsnummer;
    message.m_auftragstyp = ACR_SPEECH_TRIGGERVOICEOUTPUT;
    message.m_trigger.m_kind = kind;
    message.m_trigger.m_priority = priority;
    copyNavText(message.m_trigger.m_text, text, sizeof(message.m_trigger.m_text));
    if (speechRingSpeicherMMI.storeData(&message, 272)) {
        trace.info(textTriggerError);
    } else {
        trace.info(textTriggerStored, auftragsnummer, text.c_str());
        SNavOrder order(auftragsnummer, client);
        m_impl->m_auftragVector.append(order);
    }
}
