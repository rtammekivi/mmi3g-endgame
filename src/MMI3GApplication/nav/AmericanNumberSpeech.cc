/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
#include "navNumberSpeech.h"

extern const char *const s_americanDigits[] __asm__("d_0946d738");
extern const char *const s_americanFinalDigits[] __asm__("d_0946d710");
extern const char *const s_americanTeens[] __asm__("d_0946d760");
extern const char *const s_americanFinalTeens[] __asm__("d_0946d788");
extern const char *const s_americanTyEndings[] __asm__("d_0946d7b0");
extern const char *const s_americanDyEndings[] __asm__("d_0946d7b8");
extern const char *const s_americanOrdinals[] __asm__("d_0946d7bc");
extern const char *const s_americanOrdinalStarts[] __asm__("d_0946d7ec");

extern const char hundredp[] __asm__("s_0946d248");
extern const char hundred[] __asm__("s_0946d254");
extern const char teenp[] __asm__("s_0946d260");
extern const char teen[] __asm__("s_0946d268");
extern const char twen[] __asm__("s_0946d270");
extern const char thir[] __asm__("s_0946d278");
extern const char fiv[] __asm__("s_0946d280");
extern const char eigh[] __asm__("s_0946d288");
extern const char pvz[] __asm__("s_0946d290");
extern const char pnz[] __asm__("s_0946d294");
extern const char zfsEngl[] __asm__("s_0946d32c");
extern const char zfsEnglNth[] __asm__("s_0946d338");
extern const char pause200ms[] __asm__("s_0946d348");

int appendAmericanCardinal(CSpeechText *text, int isFinal, int value) __asm__("FUN_082d5e78");
int appendAmericanDigits(CSpeechText *text, short value, int isFinal) __asm__("FUN_082d5f34");

int appendAmericanDigit(CSpeechText *text, unsigned int digit, int isFinal) __asm__("FUN_082d5c54");
int appendAmericanNumber(CSpeechText *text, int isFinal, int value) __asm__("FUN_082d5c90");
int appendAmericanOrdinal(CSpeechText *text, short value, int isSplit) __asm__("FUN_082d5ec8");
int appendAmericanNumberForms(CSpeechText *text, short value, unsigned int forms) __asm__("FUN_082d5f6c");

int appendAmericanDigit(CSpeechText *text, unsigned int digit, int isFinal)
{
    if (digit > 9)
        return 0;
    if (isFinal)
        return appendText(text, s_americanFinalDigits[digit]);
    return appendText(text, s_americanDigits[digit]);
}

int appendAmericanNumber(CSpeechText *text, int isFinal, int value)
{
    int hundreds = value / 100 % 10;
    int tens = value / 10 % 10;
    int ones = value % 10;
    if (hundreds != 0) {
        appendText(text, s_americanDigits[hundreds]);
        if ((tens == 0 && ones == 0 && isFinal) != 0)
            appendText(text, hundredp);
        else
            appendText(text, hundred);
    }
    const char *const *ending = s_americanTyEndings;
    const char *words = 0;
    switch (tens) {
    case 1:
        words = isFinal ? s_americanFinalTeens[ones] : s_americanTeens[ones];
        if (words) {
            appendText(text, words);
        } else {
            appendText(text, s_americanDigits[ones]);
            appendText(text, isFinal ? teenp : teen);
        }
        return 1;
    case 2:
        words = twen;
        break;
    case 3:
        words = thir;
        ending = s_americanDyEndings;
        break;
    case 5:
        words = fiv;
        break;
    case 8:
        words = eigh;
        ending = s_americanDyEndings;
        break;
    case 4:
    case 9:
        ending = s_americanDyEndings;
        break;
    }
    if (tens != 0) {
        if (!words)
            words = s_americanDigits[tens];
        appendText(text, words);
        if ((isFinal && ones == 0) != 0)
            ending++;
        appendText(text, *ending);
    }
    if ((ones == 0 && value != 0) == 0)
        appendText(text, isFinal ? s_americanFinalDigits[ones] : s_americanDigits[ones]);
    return 1;
}

int appendAmericanOrdinal(CSpeechText *text, short value, int isSplit)
{
    if (value >= 1 && value <= 12) {
        if ((isSplit && value <= 3) != 0) {
            register const char *const *starts __asm__("r0") = s_americanOrdinalStarts;
            return appendText(text, starts[value]);
        }
        register const char *const *ordinals __asm__("r0") = s_americanOrdinals;
        return appendText(text, ordinals[value]);
    }
    speechRangeError(text, zfsEngl, zfsEnglNth, value);
    return 0;
}

int appendAmericanNumberForms(CSpeechText *text, short value, unsigned int forms)
{
    int isAppended = 0;
    if (hasForm(forms, NUMBER_CARDINAL)) {
        int isSpoken = appendAmericanCardinal(text, text->m_isFinal, value) > 0;
        isAppended = isSpoken;
        if (value > 0 && value % 100 == 0) {
            if (isSpoken)
                appendText(text, pause200ms);
            short isFinal = text->m_isFinal;
            appendText(text, pvz);
            appendAmericanNumber(text, 0, value);
            if (isFinal) {
                appendText(text, hundredp);
            } else {
                appendText(text, hundred);
                appendText(text, pnz);
            }
            isAppended = 1;
        }
        if (value > 100 && value % 100 != 0)
            forms |= 1 << NUMBER_SPELLED;
    }
    if (hasForm(forms, NUMBER_ORDINAL)) {
        if (isAppended)
            appendText(text, pause200ms);
        int isSpoken = appendAmericanOrdinal(text, value, 0) > 0;
        isAppended = isSpoken;
        if (value <= 3) {
            if (isSpoken)
                appendText(text, pause200ms);
            isAppended = appendAmericanOrdinal(text, value, 1) > 0;
        }
    }
    if (hasForm(forms, NUMBER_SPELLED)) {
        if (isAppended)
            appendText(text, pause200ms);
        appendAmericanDigits(text, value, text->m_isFinal);
    }
    return 1;
}
