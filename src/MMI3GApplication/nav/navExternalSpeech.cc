/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: strlen=0x0804cc08 */
extern "C" unsigned int strlen(const char *text);

struct SSpeechText {
    char *m_text;
    char m_4[8];
    char m_isReady;
    char m_name[511];
    char m_20c[4];
};


extern int s_debugTrace[] __asm__("d_09cb7b34");
extern const short *_Ctype __asm__("d_09a610f0");
extern char s_isFirstSpeech __asm__("d_09cb88af");
extern void *s_markContext __asm__("d_09874e6c");

extern const char argumentText[] __asm__("s_0946abbc");
extern const char externalSpeechSDisknoD[] __asm__("s_0946abc0");
extern const char externalSpeechNoDriverActiveNowInitSpeech[] __asm__("s_0946abe0");
extern const char externalSpeechInitFails[] __asm__("s_0946ac18");
extern const char markZfErsteAnsage[] __asm__("s_0946ac38");
extern const char pause200ms[] __asm__("s_0947bc48");

void rgTrace(void *context, const char *format, ...) __asm__("FUN_08e832b0");
int isSpeechBlocked(void *state) __asm__("FUN_082f1cf4");
int isDriverActive() __asm__("FUN_082abd10");
int initSpeech(int kind) __asm__("FUN_082a8908");
int playSpeech(int kind, const char *text) __asm__("FUN_082d2fd0");
int playDisk(int kind, int disk) __asm__("FUN_082a65b0");
int flushSpeech(SSpeechText *speech, int kind) __asm__("FUN_082d2ed0");
void clearSpeech(SSpeechText *speech) __asm__("FUN_082d2d9c");
void mark(void *context, const char *text) __asm__("FUN_08e89ac0");
int openSpeech() __asm__("FUN_082d2d64");
int startSpeech(int handle) __asm__("FUN_082abb38");
int appendUnit(SSpeechText *speech, short part, short count, int kind) __asm__("FUN_082abe9c");
int appendSpeech(SSpeechText *speech, const char *name) __asm__("FUN_082d2e8c");

int speakExternal(const char *text, int disk) __asm__("FUN_082d3060");
int speak(SSpeechText *speech) __asm__("FUN_082d3110");
void speakTwice(int count) __asm__("FUN_082eed58");

int speakExternal(const char *text, int disk)
{
    char state[180];
    rgTrace(s_debugTrace, externalSpeechSDisknoD, text ? text : argumentText, disk);
    if (!isSpeechBlocked(state)) {
        if (!isDriverActive()) {
            rgTrace(s_debugTrace, externalSpeechNoDriverActiveNowInitSpeech);
            if (!initSpeech(1))
                rgTrace(s_debugTrace, externalSpeechInitFails);
        }
        if (text)
            playSpeech(0, text);
        else
            playDisk(1, disk);
    }
    return 1;
}

int speak(SSpeechText *speech)
{
    if (!speech)
        return 0;
    if (strlen(speech->m_text))
        flushSpeech(speech, 0);
    if (speech->m_isReady) {
        const char *name = speech->m_name;
        while (_Ctype[*name] & 324)
            name++;
        if (*name) {
            if (s_isFirstSpeech) {
                mark(s_markContext, markZfErsteAnsage);
                s_isFirstSpeech = 0;
            }
            playSpeech(0, name);
        }
    }
    clearSpeech(speech);
    return 1;
}

void speakTwice(int count)
{
    SSpeechText speech;
    if (!isDriverActive()) {
        if (!startSpeech(openSpeech()))
            return;
    }
    clearSpeech(&speech);
    SSpeechText *text = &speech;
    int kind = 1;
    if ((unsigned int)(count - 1) <= 11)
        kind = 3;
    for (short i = 0; i <= 1; i++) {
        if (appendUnit(text, i, count, kind) > 0)
            appendSpeech(text, pause200ms);
    }
    speak(&speech);
}
