/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#include "rgTrace.h"

extern "C" unsigned int strlen(const char *s) __asm__("FUN_0804cc08");

struct SSpeechText {
    int m_0;
    short m_isJoined;
};

extern const char s_format[] __asm__("s_09461b18");
extern const char s_tooLong[] __asm__("s_09461b1c");
extern const char s_nothing[] __asm__("s_09461b3c");
extern const char s_beforeNumber[] __asm__("s_09461b5c");
extern const char s_afterNumber[] __asm__("s_09461b60");

int formatText(char *target, int size, const char *format, ...) __asm__("FUN_08e85840");
void setSpeechError(int level, const char *text, ...) __asm__("FUN_082aba08");
int appendText(SSpeechText *text, const char *part) __asm__("FUN_082ac340");
int add2buf_ziffernwort(SSpeechText *text, int number, const char *const *digits, const char *const *lastDigits) __asm__("FUN_082ac384");

int add2buf_ziffernwort(SSpeechText *text, int number, const char *const *digits, const char *const *lastDigits)
{
    char buffer[32];
    if (formatText(buffer, 30, s_format, number) < 0) {
        rgTrace(&traceSpeech, s_tooLong);
        setSpeechError(2, s_tooLong);
        return 0;
    }
    const char *next = buffer;
    if (!strlen(buffer)) {
        rgTrace(&traceSpeech, s_nothing);
        setSpeechError(2, s_nothing);
        return 0;
    }
    appendText(text, s_beforeNumber);
    while (*next) {
        unsigned int digit = *next++ - '0';
        if (digit > 9)
            break;
        if (text->m_isJoined && !*next)
            appendText(text, lastDigits[digit]);
        else
            appendText(text, digits[digit]);
    }
    if (!text->m_isJoined)
        appendText(text, s_afterNumber);
    return 1;
}
