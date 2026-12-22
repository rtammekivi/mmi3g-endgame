/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
#include "navNumberSpeech.h"

extern const char *const s_italianOrdinals[] __asm__("d_09474308");
extern const char *const s_italianDigits[] __asm__("d_094741ec");
extern const char *const s_italianFinalDigits[] __asm__("d_094741c4");
extern const char *const s_italianTeens[] __asm__("d_0947423c");
extern const char *const s_italianFinalTeens[] __asm__("d_09474264");
extern const char *const s_italianTeenStarts[] __asm__("d_09474214");
extern const char *const s_italianTens[] __asm__("d_0947428c");
extern const char *const s_italianTensEndings[] __asm__("d_094742ac");
extern const char moduleName[] __asm__("s_09473dbc");
extern const char ordinalFunction[] __asm__("s_09473dc4");
extern const char numberStart[] __asm__("s_09473d3c");
extern const char numberEnd[] __asm__("s_09473d40");
extern const char finalCento[] __asm__("s_09473d0c");
extern const char cento[] __asm__("s_09473d14");
extern const char finalTuno[] __asm__("s_09473d1c");
extern const char tuno[] __asm__("s_09473d24");
extern const char finalTotto[] __asm__("s_09473d2c");
extern const char totto[] __asm__("s_09473d34");

int appendItalianNumber(CSpeechText *text, int isFinal, int value) __asm__("FUN_082dd4f4");
int appendItalianOrdinal(CSpeechText *text, short value) __asm__("FUN_082dd724");

int appendItalianNumber(CSpeechText *text, int isFinal, int value)
{
    int hundreds = value / 100 % 10;
    int tens = value / 10 % 10;
    int ones = value % 10;
    if (hundreds != 0) {
        if (hundreds > 1)
            appendText(text, s_italianDigits[hundreds]);
        if (isFinal)
            appendText(text, finalCento);
        else
            appendText(text, cento);
    }
    if (tens != 0) {
        if (tens == 1) {
            appendText(text, s_italianTeenStarts[ones]);
            appendText(text, isFinal ? s_italianFinalTeens[ones] : s_italianTeens[ones]);
            return 1;
        }
        tens -= 2;
        appendText(text, s_italianTens[tens]);
        tens *= 3;
        if ((ones == 1 || ones == 8) != 0)
            tens += 2;
        else if ((isFinal && ones == 0) != 0)
            tens++;
        const char *ending = s_italianTensEndings[tens];
        if (ending)
            appendText(text, ending);
        if (ones == 1) {
            appendText(text, isFinal ? finalTuno : tuno);
            return 1;
        }
        if (ones == 8) {
            appendText(text, isFinal ? finalTotto : totto);
            return 1;
        }
    }
    if ((ones == 0 && value != 0) == 0)
        appendText(text, isFinal ? s_italianFinalDigits[ones] : s_italianDigits[ones]);
    return 1;
}

int appendItalianOrdinal(CSpeechText *text, short value)
{
    if (value >= 1 && value <= 12) {
        appendText(text, numberStart);
        register const char *const *ordinals __asm__("r0") = s_italianOrdinals;
        appendText(text, ordinals[value]);
        return appendText(text, numberEnd);
    }
    speechRangeError(text, moduleName, ordinalFunction, value);
    return 0;
}
