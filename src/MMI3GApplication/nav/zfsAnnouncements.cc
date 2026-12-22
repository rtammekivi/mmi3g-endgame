/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/nav */
#include "ISpeechOutput.h"
#include "rgTrace.h"

struct SSpeechState {
    char m_0[28];
    int m_active;
    char m_32[20];
    int m_lastDistance;
};

extern SSpeechState speechState __asm__("d_09cb8d9c");
extern signed char speechPending __asm__("d_09cb3f5c");
extern signed char mustBeQuiet __asm__("d_09cb88b1");

struct SSpeechText {
    int m_0;
    int m_length;
};

extern const char s_active[] __asm__("s_094610c8");
extern const char s_inactive[] __asm__("s_094610d0");
extern const char s_output[] __asm__("s_094610d8");
extern const char s_nothing[] __asm__("s_094610e0");
extern const char s_stateButOutput[] __asm__("s_094610e4");
extern const char s_quiet[] __asm__("s_09461160");
extern const char s_starting[] __asm__("s_09461214");
extern const char s_startSuppressed[] __asm__("s_09461230");

int addPhrase(SSpeechText *text, int phrase, int gender, int number) __asm__("FUN_082ac27c");
int addNumber(SSpeechText *text, int number, int gender, int unit) __asm__("FUN_082ac1fc");
void startSpeech() __asm__("FUN_082a4740");
int say(int announcement, void *data) __asm__("FUN_082a6490");
void resetSpeech() __asm__("FUN_082a7b84");
void setGuidanceState(int state, int force) __asm__("FUN_082a7af8");
void *currentProfile() __asm__("FUN_0829b208");
int isStartAllowed(void *profile) __asm__("FUN_0829b436");
void sayAnnouncement(int announcement, int option) __asm__("FUN_082a6ab8");
void continueSpeech(ISpeechOutput *output) __asm__("FUN_082bb00c");
void *currentOptions() __asm__("FUN_0829ab84");
int isNetworkLeavingAllowed(void *options) __asm__("FUN_0829acf0");
int sayDirection(int direction, int option) __asm__("FUN_082a682c");

void forgetDistance(unsigned int flags) __asm__("FUN_082a4d34");
void traceOutputState(int module, const char *name, int active, int output) __asm__("FUN_082a5218");
int speakPhrase(SSpeechText *text, const void *sentence, int phrase, int gender, int number) __asm__("FUN_082a554c");
int speakPhraseVariant(SSpeechText *text, const void *sentence, int phrase, int gender, int number) __asm__("FUN_082a55f8");
int speakNumber(SSpeechText *text, const void *sentence, int value, int gender, int unit) __asm__("FUN_082a5660");
void continueOutput() __asm__("FUN_082a603c");
void sayLeavingStreet(int offroad) __asm__("FUN_082a677c");
int sayNetworkLeaving() __asm__("FUN_082a6938");
void zfsage_esgehtlos() __asm__("FUN_082a6d5c");
int activateSpeech() __asm__("FUN_082a7c44");
void sayFinished(unsigned int flags, int complete) __asm__("FUN_082a7da8");

void forgetDistance(unsigned int flags)
{
    if ((flags >> 1) & 1)
        speechState.m_lastDistance = -1;
}

void traceOutputState(int module, const char *name, int active, int output)
{
    if (active != output)
        rgTrace(&traceWarning, s_stateButOutput, module, name, active ? s_active : s_inactive, output ? s_output : s_nothing);
}

static inline int isMissing(const SSpeechText *text, const void *sentence)
{
    return !sentence || !text;
}

int speakPhrase(SSpeechText *text, const void *sentence, int phrase, int gender, int number)
{
    if (isMissing(text, sentence))
        return 0;
    int length = text->m_length;
    speechOutput->speakPhrase(phrase, 0);
    if (addPhrase(text, phrase, gender, number) && length != text->m_length)
        return 1;
    return 0;
}

int speakPhraseVariant(SSpeechText *text, const void *sentence, int phrase, int gender, int number)
{
    if (isMissing(text, sentence))
        return 0;
    int length = text->m_length;
    speechOutput->speakPhrase(phrase, 1);
    if (addPhrase(text, phrase, gender, number) && length != text->m_length)
        return 1;
    return 0;
}

int speakNumber(SSpeechText *text, const void *sentence, int value, int gender, int unit)
{
    if (isMissing(text, sentence))
        return 0;
    speechOutput->speakNumber(value);
    int length = text->m_length;
    if (addNumber(text, value, gender, unit) && length != text->m_length)
        return 1;
    return 0;
}

void continueOutput()
{
    if (mustBeQuiet) {
        speechOutput->stop();
        rgTrace(&traceInfo, s_quiet);
    } else if (speechOutput->isIdle()) {
        continueSpeech(speechOutput);
    }
}

void sayLeavingStreet(int offroad)
{
    startSpeech();
    say(offroad ? 3 : 2, 0);
    speechPending = 0;
}

int sayNetworkLeaving()
{
    int said = 0;
    if (isNetworkLeavingAllowed(currentOptions())) {
        sayDirection(1, 1);
        said = 1;
    }
    return said;
}

void zfsage_esgehtlos()
{
    if (isStartAllowed(currentProfile())) {
        rgTrace(&traceInfo, s_starting);
        sayAnnouncement(9, 0);
    } else {
        rgTrace(&traceInfo, s_startSuppressed);
    }
}

int activateSpeech()
{
    if (speechState.m_active == 1)
        return 0;
    resetSpeech();
    speechState.m_active = 1;
    return 1;
}

void sayFinished(unsigned int flags, int complete)
{
    startSpeech();
    if ((flags >> 1) & 1) {
        activateSpeech();
        setGuidanceState(0, 1);
    }
    if (flags & 1)
        say(complete ? 4 : 5, 0);
    speechPending = 0;
}
