/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
struct SSpeechBuffer {
    char *m_start;
    char *m_end;
    unsigned int m_free;
    char m_isReady;
};

class CSpeechDriver {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void play(const char *text);
};

struct SSpeechState {
    char m_0[36];
    int m_flags;
};

struct SRussianLanguage {
    char m_0[16];
    void *m_units;
    char m_14[158];
    char m_text[4];
};


extern char s_isSpeechBlocked __asm__("d_09cb88b1");
extern SSpeechState s_speechState __asm__("d_09cb8d9c");
extern int s_speechLock __asm__("d_09cd1600");

extern const char argumentText[] __asm__("s_0947bbf0");

int initLock(void *lock) __asm__("FUN_08e88e3c");
int waitLock(void *lock, int timeout) __asm__("FUN_08e88eec");
int freeLock(void *lock) __asm__("FUN_08e88ea8");
int logSpeech(const char *text) __asm__("FUN_082f1ce4");
CSpeechDriver *speechDriver() __asm__("FUN_0829b6c8");
void sendSpeech(const char *text) __asm__("FUN_082bac78");
void updateUnits(void *units) __asm__("FUN_082ee866");
void unitText(void *units, char *text) __asm__("FUN_082cf9f0");
const char *textOf(char *text) __asm__("FUN_082ccca4");

int appendSpeech(SSpeechBuffer *speech, const char *text, unsigned int length) __asm__("FUN_082d2dd0");
int playSpeech(int kind, const char *text) __asm__("FUN_082d2fd0");
const char *currentUnitText(SRussianLanguage *language) __asm__("FUN_082ee9bc");

int appendSpeech(SSpeechBuffer *speech, const char *text, unsigned int length)
{
    if ((!speech || !text) != 0)
        return -1;
    while ((*text == ' ' && length) != 0) {
        text++;
        length--;
    }
    if (!length)
        return 0;
    unsigned int count = length;
    char *end = speech->m_end;
    if (speech->m_start != end) {
        if (length + 2 > speech->m_free)
            return -1;
        *end = ' ';
        speech->m_free--;
        end++;
    }
    if (length + 1 > speech->m_free)
        return -1;
    while ((*text && length) != 0) {
        *end++ = *text++;
        length--;
    }
    speech->m_free -= count;
    *end = 0;
    speech->m_end = end;
    if (!speech->m_isReady)
        speech->m_isReady = 2;
    return 1;
}

int playSpeech(int kind, const char *text)
{
    if (s_isSpeechBlocked) {
        s_speechState.m_flags |= 2;
        return 0;
    }
    initLock(&s_speechLock);
    if (waitLock(&s_speechLock, 10))
        return -1;
    s_speechState.m_flags |= 1;
    logSpeech(text);
    speechDriver()->play(text);
    freeLock(&s_speechLock);
    sendSpeech(text);
    return 0;
}

const char *currentUnitText(SRussianLanguage *language)
{
    if (language->m_units) {
        updateUnits(language->m_units);
        unitText(language->m_units, language->m_text);
        return textOf(language->m_text);
    }
    return argumentText;
}
