/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: atoi=0x0804c9d8 strlen=0x0804cc08 strncmp=0x0804b0cc */
#include "CSecDriver.h"

extern const char noOption[] __asm__("s_09484b70");
extern const char optionSet[] __asm__("s_09484ba4");
extern const char optionUnknown[] __asm__("s_09484bcc");

struct CSecGreeting {
    const char *m_language;
    const char *m_text;
};

extern const short *characterTypes __asm__("d_09a610f0");
extern bool isInitialized __asm__("d_09cd8a78");
extern CSecOption options[] __asm__("d_09a3345c");
extern CSecOption *currentOptions __asm__("d_09a33458");
extern const CSecGreeting greetings[] __asm__("d_09a33484");

unsigned textLength(const char *text) __asm__("strlen");
const char *parseNumber(int &value, const char *text) __asm__("FUN_083014d8");
const char *parseUnit(char *unit, const char *text) __asm__("FUN_08301584");

static inline int isSpace(int c)
{
    return characterTypes[c] & 0x144;
}

static inline int isDigit(int c)
{
    return characterTypes[c] & 0x20;
}

static inline int isLetter(int c)
{
    return characterTypes[c] & 0x212;
}

const char *parseNumber(int &value, const char *text)
{
    value = 0;
    while (isSpace(*text))
        text++;
    while (isDigit(*text)) {
        value *= 10;
        value += *text++ - '0';
    }
    while (isSpace(*text))
        text++;
    if (*text == ',')
        text++;
    return text;
}

const char *parseUnit(char *unit, const char *text)
{
    while (isSpace(*text))
        text++;
    for (int i = 0; i < 3; i++) {
        if (isLetter(*text))
            *unit++ = *text++;
    }
    while (isSpace(*text))
        text++;
    if (*text == ',')
        text++;
    return text;
}

void CSecDriver::initializeOptions()
{
    if (!isInitialized) {
        options[0].m_value = &m_settings.m_option336;
        options[1].m_value = &m_settings.m_option340;
        options[2].m_value = &m_settings.m_option344;
        options[3].m_value = &m_settings.m_option352;
        options[4].m_value = &m_settings.m_option356;
        isInitialized = true;
    }
    currentOptions = options;
    m_settings.m_optionCount = 5;
}

void CSecDriver::parseOption(const char *option)
{
    const CSecOption *entry = currentOptions;
    if (!option) {
        secWarning.print(noOption);
        return;
    }
    for (int i = 0; i < m_settings.m_optionCount; i++, entry++) {
        if (!strncmp(option, entry->m_name, textLength(entry->m_name))) {
            int value = atoi(option + textLength(entry->m_name) + 1);
            *entry->m_value = value != 0;
            secInfo.print(optionSet, option, *entry->m_value);
            return;
        }
    }
    secWarning.print(optionUnknown, option);
}

void CSecDriver::speakGreeting(const char *command)
{
    for (int i = 0; i <= 7; i++) {
        if (!strncmp(greetings[i].m_language, secLanguage.name(), 2)) {
            speakWords(greetings[i].m_text, 0);
            return;
        }
    }
    speakWords(greetings[1].m_text, 0);
}
