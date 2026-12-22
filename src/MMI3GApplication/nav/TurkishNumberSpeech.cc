/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
#include "navNumberSpeech.h"

extern const char *const s_turkishOrdinals[] __asm__("d_0946ee58");
extern const char *const s_turkishDigits[] __asm__("d_0946edec");
extern const char *const s_turkishFinalDigits[] __asm__("d_0946ee14");
extern const char *const s_turkishHundreds[] __asm__("d_0946ee34");
extern const char *const s_turkishTens[] __asm__("d_0946ed9c");
extern const char *const s_turkishFinalTens[] __asm__("d_0946edc4");
extern const char moduleName[] __asm__("s_0946eb0c");
extern const char ordinalFunction[] __asm__("s_0946eb14");
extern const char ilk[] __asm__("s_0946eb08");
extern const char shortPause[] __asm__("s_0946eb1c");
extern const char numberStart[] __asm__("s_0946ea78");
extern const char numberEnd[] __asm__("s_0946ea8c");
extern const char finalYuez[] __asm__("s_0946ea7c");
extern const char yuez[] __asm__("s_0946ea84");
extern const char finalSifir[] __asm__("s_0946d95c");
extern const char sifir[] __asm__("s_0946d91c");

int appendTurkishNumber(CSpeechText *text, int isFinal, int value) __asm__("FUN_082d77c8");
int appendTurkishOrdinal(CSpeechText *text, short value, int isFirst) __asm__("FUN_082d793c");
int appendTurkishNumberForms(CSpeechText *text, short value, unsigned int forms) __asm__("FUN_082d79ac");

int appendTurkishNumber(CSpeechText *text, int isFinal, int value)
{
    appendText(text, numberStart);
    int hundreds = value / 100 % 10;
    int tens = value / 10 % 10;
    int ones = value % 10;
    if (hundreds != 0) {
        if (hundreds == 1)
            appendText(text, text->m_isFinal ? finalYuez : yuez);
        else {
            register const char *const *words __asm__("r0") = s_turkishHundreds;
            appendText(text, words[hundreds]);
        }
    }
    if (value == 0) {
        appendText(text, isFinal ? finalSifir : sifir);
    } else {
        if (tens != 0)
            appendText(text, (isFinal && ones == 0) != 0 ? s_turkishFinalTens[tens] : s_turkishTens[tens]);
        if (ones != 0)
            appendText(text, isFinal ? s_turkishFinalDigits[ones] : s_turkishDigits[ones]);
    }
    if (!isFinal)
        appendText(text, numberEnd);
    return 1;
}

int appendTurkishOrdinal(CSpeechText *text, short value, int isFirst)
{
    if ((value == 1 && isFirst) != 0)
        return appendText(text, ilk);
    if (value >= 1 && value <= 12) {
        register const char *const *ordinals __asm__("r0") = s_turkishOrdinals;
        return appendText(text, ordinals[value]);
    }
    speechRangeError(text, moduleName, ordinalFunction, value);
    return 0;
}

int appendTurkishNumberForms(CSpeechText *text, short value, unsigned int forms)
{
    int isAppended = 0;
    if (hasForm(forms, NUMBER_CARDINAL))
        isAppended = appendTurkishNumber(text, text->m_isFinal, value) > 0;
    if (hasForm(forms, NUMBER_ORDINAL)) {
        if (isAppended)
            appendText(text, shortPause);
        isAppended = appendTurkishOrdinal(text, value, 0) > 0;
    }
    if (hasForm(forms, NUMBER_SPELLED)) {
        if (isAppended)
            appendText(text, shortPause);
        appendDigits(text, value, s_turkishDigits, s_turkishFinalDigits);
    }
    return 1;
}
