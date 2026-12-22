/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/nav */
#include "rgTrace.h"

struct SSpeechBuffer {
    void *m_target;
    short m_size;
};

struct SLanguageDriver {
    int m_0;
    int m_4;
    void *m_8;
    void *m_12;
    void *m_16;
    int (*m_format)(SSpeechBuffer *buffer, int message, void *data);
};

extern SLanguageDriver *activeDriver __asm__("d_09a32e48");
extern SLanguageDriver *const languageDrivers[] __asm__("d_09461800");
extern const char s_driverInvalid[] __asm__("s_09461858");
extern const char s_noSentence[] __asm__("s_09461878");
extern const char s_noDriver[] __asm__("s_09461a4c");
extern const char s_empty[] __asm__("s_09461a8c");
extern const char s_unknown[] __asm__("s_09461c48");
extern const char s_badToken[] __asm__("s_09461c50");
extern const char s_badTokenShort[] __asm__("s_09461c80");

int equalsLanguage(const SLanguageDriver *driver, const char *language) __asm__("FUN_08e859ca");
int initSpeech(int force) __asm__("FUN_082a8908");
void setSpeechError(int level, const char *text, ...) __asm__("FUN_082aba08");
int speechError() __asm__("FUN_082aba40");

int isDriverFor(SLanguageDriver *driver, const char *language) __asm__("FUN_082aba58");
int std_test(const char *caller, const void *sentence) __asm__("FUN_082aba94");
SLanguageDriver *findDriver(const char *language) __asm__("FUN_082abaf4");
SLanguageDriver *zfs_get_active_language() __asm__("FUN_082abd10");
int formatMessage(void *target, short size, int message, void *data) __asm__("FUN_082abe2c");
int isMessageNumber(unsigned short number) __asm__("FUN_082abfe4");
void get_token_text(int token, const char *caller, const char *kind, int parameter) __asm__("FUN_082aca48");

int isDriverFor(SLanguageDriver *driver, const char *language)
{
    if (!driver)
        return 0;
    if (!driver->m_8)
        return 0;
    if (!driver->m_12)
        return 0;
    if (!driver->m_16)
        return 0;
    if (language && !equalsLanguage(driver, language))
        return 0;
    return 1;
}

int std_test(const char *caller, const void *sentence)
{
    if (!isDriverFor(activeDriver, 0)) {
        rgTrace(&traceSpeech, s_driverInvalid, caller);
        return 0;
    }
    if (!sentence) {
        rgTrace(&traceSpeech, s_noSentence, caller);
        return 0;
    }
    return 1;
}

SLanguageDriver *findDriver(const char *language)
{
    for (unsigned int i = 0; i <= 13; i++)
        if (isDriverFor(languageDrivers[i], language))
            return languageDrivers[i];
    return 0;
}

SLanguageDriver *zfs_get_active_language()
{
    if (!isDriverFor(activeDriver, 0)) {
        rgTrace(&traceDebug, s_noDriver);
        initSpeech(1);
        if (!isDriverFor(activeDriver, 0))
            return 0;
    }
    return activeDriver;
}

int formatMessage(void *target, short size, int message, void *data)
{
    setSpeechError(0, s_empty);
    SLanguageDriver *driver = activeDriver;
    if (driver->m_format) {
        SSpeechBuffer buffer;
        buffer.m_target = target;
        buffer.m_size = size;
        int result = driver->m_format(&buffer, message, data);
        if (!speechError())
            return result;
    }
    return 0;
}

int isMessageNumber(unsigned short number)
{
    if (number < 1 || number > 999)
        return 0;
    return 1;
}

void get_token_text(int token, const char *caller, const char *kind, int parameter)
{
    if (!kind)
        kind = s_unknown;
    rgTrace(&traceSpeech, s_badToken, caller, kind, parameter);
    setSpeechError(2, s_badTokenShort);
}
