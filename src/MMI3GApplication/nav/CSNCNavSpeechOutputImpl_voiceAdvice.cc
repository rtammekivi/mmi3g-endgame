/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CSNCNavSpeechOutputImpl.h"

extern const CHBTraceInfo traceVoiceAdvice __asm__("d_09a76948");
extern const CHBTraceInfo traceReadRingSpeicher __asm__("d_09a7693c");
extern const char textFile[] __asm__("s_0941512c");
extern const char textVoiceAdvice[] __asm__("s_09415148");
extern const char textVoiceAdviceResult[] __asm__("s_0941516c");
extern const char textVoiceAdviceProcessing[] __asm__("s_09415190");
extern const char textVoiceRequestResult[] __asm__("s_094151b8");
extern const char textUnknown[] __asm__("s_094151dc");

enum {
    ACR_RG_VOICEADVICE = 204,
    ACR_RG_VOICEADVICERESULT = 205,
    ACR_RG_VOICEADVICECANCEL = 206,
    ACR_RG_VOICEADVICEPROCESSING = 207,
    ACR_RG_VOICEREQUESTRESULT = 218,
    ACR_SPEECH_REPEAT = 3004
};

enum {
    AUDIO_MODE_NONE = 0,
    AUDIO_MODE_ADVICE = 1,
    AUDIO_MODE_REPEAT = 3
};

enum {
    ERROR_VOICEADVICE = 3,
    ERROR_CANCEL = 4
};

int CSNCNavSpeechOutputImpl::sendOrder(int auftragstyp, int audioMode)
{
    int result = 0;
    SVoiceAdviceRequest message;
    message.m_auftragsnummer = 0;
    message.m_auftragstyp = auftragstyp;
    message.m_audioMode = audioMode;
    bool isFailed = true;
    if (speechRingSpeicher.isInitAndStoreIsOk(0)) {
        if (speechRingSpeicher.storeData(&message, 12))
            hbAssertFailed(217, textFile);
        else
            isFailed = false;
    }
    if (isFailed) {
        result = -1;
        setError(ERROR_VOICEADVICE);
    }
    return result;
}

void CSNCNavSpeechOutputImpl::requestVoiceAdvice(const CHBMessageAddress &client, const unsigned char &audioMode)
{
    CHBTrace trace(&traceVoiceAdvice);
    m_client = client;
    m_audioMode = AUDIO_MODE_ADVICE;
    int state = 0;
    int mode = audioMode;
    trace.info(textVoiceAdvice, mode);
    if (mode == AUDIO_MODE_REPEAT) {
        if (sendOrder(ACR_SPEECH_REPEAT, 0)) {
            m_audioMode = state;
        } else {
            voiceAdviceFinished(m_client);
            m_audioMode = state;
        }
    } else if (mode == AUDIO_MODE_ADVICE) {
        state = sendOrder(ACR_RG_VOICEADVICE, AUDIO_MODE_ADVICE);
        if (state == 0)
            m_audioMode = mode;
    } else {
        state = sendOrder(ACR_RG_VOICEADVICE, mode);
        if (state == 0)
            voiceAdviceFinished(m_client);
        m_audioMode = 0;
    }
    if (m_audioMode)
        voiceAdviceStarted(client);
}

void CSNCNavSpeechOutputImpl::cancelVoiceAdvice()
{
    SVoiceAdviceRequest message;
    message.m_auftragsnummer = 0;
    message.m_auftragstyp = ACR_RG_VOICEADVICECANCEL;
    message.m_audioMode = 0;
    bool isFailed = true;
    if (speechRingSpeicher.isInitAndStoreIsOk(0)) {
        if (speechRingSpeicher.storeData(&message, 12))
            hbAssertFailed(174, textFile);
        else
            isFailed = false;
    }
    if (isFailed)
        setError(ERROR_CANCEL);
    if (m_audioMode) {
        voiceAdviceFinished(m_client);
        m_audioMode = AUDIO_MODE_NONE;
    }
}

void CSNCNavSpeechOutputImpl::readRing()
{
    CHBTrace trace(&traceReadRingSpeicher);
    int size = 0;
    const SNavCoreMessage *message = speechRingSpeicher.peekData(&size, 0);
    if (speechRingSpeicher.isReadOk() && message) {
        switch (message->m_auftragstyp) {
        case ACR_RG_VOICEADVICERESULT:
            trace.info(textVoiceAdviceResult);
            readVoiceAdviceResult(message);
            break;
        case ACR_RG_VOICEADVICEPROCESSING:
            trace.info(textVoiceAdviceProcessing);
            readVoiceAdviceProcessing(message);
            break;
        case ACR_RG_VOICEREQUESTRESULT:
            trace.info(textVoiceRequestResult);
            readVoiceRequestResult(message);
            break;
        default:
            trace.info(textUnknown, message->m_auftragstyp, message->m_auftragsnummer);
            break;
        }
    }
}
