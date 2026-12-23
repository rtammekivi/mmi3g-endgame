/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: atomic_set_value=0x0804b36c atomic_clr_value=0x08049e6c */
#include "icbMessages.h"

enum { AUDIO_ON = 1, AUDIO_OFF, AUDIO_REPEAT, SPEECH_BEGIN = 1, SPEECH_END = 3, SPEECH_PRIORITY = 128 };

extern int s_voiceNumber __asm__("d_09a5bf7c");
extern int s_speechPriority __asm__("d_09a5bf80");
extern int s_isRepeating __asm__("d_09a5bf84");
extern const char s_voiceStart[] __asm__("s_0989e88c");
extern const char s_badAudioMode[] __asm__("s_0989e8c4");
extern const char s_voiceAbort[] __asm__("s_0989e8f4");
extern const char s_abortSingle[] __asm__("s_0989e91c");
extern const char s_repeatSingle[] __asm__("s_0989e950");
extern const char s_muteOn[] __asm__("s_0989e984");
extern const char s_muteOnResult[] __asm__("s_0989e9b8");
extern const char s_muteOff[] __asm__("s_0989e9dc");
extern const char s_muteOffResult[] __asm__("s_0989ea10");
extern const char s_repeatBegin[] __asm__("s_0989ea34");
extern const char s_requestBegin[] __asm__("s_0989ea78");
extern const char s_voiceResult[] __asm__("s_0989ea90");
extern const char s_requestEnd[] __asm__("s_0989eaa4");
extern const char s_inventEnd[] __asm__("s_0989eab8");

void abortVoice() __asm__("FUN_082f1df4");
void stopVoice() __asm__("FUN_082f1e80");
void repeatVoice() __asm__("FUN_082b95f0");
void acknowledgeSpeech() __asm__("FUN_08ecae90");
void speechEnded(int result) __asm__("FUN_082f1e4c");

int handleVoiceMessage(const SIcbRequest *request)
{
    SIcbMessage message;
    switch (request->m_type) {
    case ICB_VOICE_START: {
        s_voiceNumber = request->m_number;
        int mode = request->m_value;
        icbTrace(&traceIcb, s_voiceStart, readClock(), mode);
        switch (mode) {
        case AUDIO_ON:
            s_isRepeating = 0;
            if (s_speechPriority)
                acknowledgeSpeech();
            break;
        case AUDIO_OFF:
            s_isRepeating = 0;
            abortVoice();
            stopVoice();
            break;
        case AUDIO_REPEAT:
            repeatVoice();
            s_isRepeating = 1;
            break;
        default:
            initMessage(&message, s_voiceNumber, ICB_VOICE_RESULT);
            message.m_result = -1;
            sendMessage(&message, s_badAudioMode);
            break;
        }
        return 1;
    }
    case ICB_VOICE_ABORT:
        icbTrace(&traceIcb, s_voiceAbort, readClock());
        abortVoice();
        return 1;
    case ICB_ABORT_SINGLE:
        icbTrace(&traceIcb, s_abortSingle, readClock());
        abortVoice();
        return 1;
    case ICB_REPEAT_SINGLE:
        icbTrace(&traceIcb, s_repeatSingle, readClock());
        repeatVoice();
        return 1;
    case ICB_MUTE_ON:
        icbTrace(&traceIcb, s_muteOn, readClock());
        atomic_set_value(&navFlags, FLAG_MUTE);
        initMessage(&message, request->m_number, ICB_MUTE_ON_RESULT);
        sendMessage(&message, s_muteOnResult);
        return 1;
    case ICB_MUTE_OFF:
        icbTrace(&traceIcb, s_muteOff, readClock());
        atomic_clr_value(&navFlags, FLAG_MUTE);
        initMessage(&message, request->m_number, ICB_MUTE_OFF_RESULT);
        sendMessage(&message, s_muteOffResult);
        return 1;
    }
    return 0;
}

void speechChanged(int state)
{
    SIcbMessage message;
    switch (state) {
    case SPEECH_BEGIN:
        if (s_isRepeating) {
            s_isRepeating = 0;
            icbTrace(&traceIcb, s_repeatBegin);
            acknowledgeSpeech();
        } else {
            initMessage(&message, 0, ICB_SPEECH);
            message.m_value = SPEECH_PRIORITY;
            s_speechPriority = SPEECH_PRIORITY;
            sendMessage(&message, s_requestBegin);
        }
        break;
    case SPEECH_END:
        initMessage(&message, s_voiceNumber, ICB_VOICE_RESULT);
        sendMessage(&message, s_voiceResult);
        initMessage(&message, 0, ICB_SPEECH);
        s_speechPriority = 0;
        message.m_value = 0;
        sendMessage(&message, s_requestEnd);
        speechEnded(-1);
        icbTrace(&traceIcb, s_inventEnd, readClock());
        break;
    }
}
