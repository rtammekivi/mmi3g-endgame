/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
#include "navNumberSpeech.h"

extern const char *const s_britishDigits[] __asm__("d_094757fc");
extern const char *const s_britishFinalDigits[] __asm__("d_094757d4");
extern const char *const s_britishTeens[] __asm__("d_09475824");
extern const char *const s_britishFinalTeens[] __asm__("d_0947584c");
extern const char *const s_britishTyEndings[] __asm__("d_09475874");
extern const char *const s_britishOrdinals[] __asm__("d_09475880");
extern const char *const s_britishOrdinalStarts[] __asm__("d_094758b0");

extern const char hundredp[] __asm__("s_09475314");
extern const char hundred[] __asm__("s_09475320");
extern const char teenp[] __asm__("s_0947532c");
extern const char teen[] __asm__("s_09475334");
extern const char twen[] __asm__("s_0947533c");
extern const char thir[] __asm__("s_09475344");
extern const char fiv[] __asm__("s_0947534c");
extern const char eigh[] __asm__("s_09475354");
extern const char zfsEngl[] __asm__("s_094753f8");
extern const char zfsEnglNth[] __asm__("s_09475404");
extern const char pause200ms[] __asm__("s_09475414");

int appendBritishCardinal(CSpeechText *text, int isFinal, int value) __asm__("FUN_082deee0");
int appendBritishHundreds(CSpeechText *text, int isFinal, int value) __asm__("FUN_082def30");
int appendBritishDigits(CSpeechText *text, short value, int isFinal) __asm__("FUN_082df004");

int appendBritishNumber(CSpeechText *text, int isFinal, int value) __asm__("FUN_082ded04");
int appendBritishOrdinal(CSpeechText *text, short value, int isSplit) __asm__("FUN_082def98");
int appendBritishNumberForms(CSpeechText *text, short value, unsigned int forms) __asm__("FUN_082df03c");

int appendBritishNumber(CSpeechText *text, int isFinal, int value)
{
    int hundreds = value / 100 % 10;
    int tens = value / 10 % 10;
    int ones = value % 10;
    if (hundreds != 0) {
        appendText(text, s_britishDigits[hundreds]);
        if ((tens == 0 && ones == 0 && isFinal) != 0)
            appendText(text, hundredp);
        else
            appendText(text, hundred);
    }
    const char *const *ending = s_britishTyEndings;
    const char *words = 0;
    int isShortened;
    switch (tens) {
    case 1:
        words = isFinal ? s_britishFinalTeens[ones] : s_britishTeens[ones];
        if (words) {
            appendText(text, words);
        } else {
            appendText(text, s_britishDigits[ones]);
            appendText(text, isFinal ? teenp : teen);
        }
        return 1;
    case 2:
        words = twen;
        isShortened = 1;
        break;
    case 3:
        words = thir;
        isShortened = 1;
        break;
    case 5:
        words = fiv;
        isShortened = 1;
        break;
    case 8:
        words = eigh;
        isShortened = 1;
        break;
    case 4:
    case 6:
    case 7:
    case 9:
        isShortened = 0;
        break;
    }
    if (tens != 0) {
        if (!words)
            words = s_britishDigits[tens];
        appendText(text, words);
        if ((isFinal && ones == 0) != 0)
            ending = &s_britishTyEndings[1];
        appendText(text, *ending);
    }
    if ((ones == 0 && value != 0) == 0)
        appendText(text, isFinal ? s_britishFinalDigits[ones] : s_britishDigits[ones]);
    return 1;
}

int appendBritishOrdinal(CSpeechText *text, short value, int isSplit)
{
    if (value >= 1 && value <= 12) {
        if ((isSplit && value <= 3) != 0) {
            register const char *const *starts __asm__("r0") = s_britishOrdinalStarts;
            return appendText(text, starts[value]);
        }
        register const char *const *ordinals __asm__("r0") = s_britishOrdinals;
        return appendText(text, ordinals[value]);
    }
    speechRangeError(text, zfsEngl, zfsEnglNth, value);
    return 0;
}

int appendBritishNumberForms(CSpeechText *text, short value, unsigned int forms)
{
    int isAppended = 0;
    if (hasForm(forms, NUMBER_CARDINAL)) {
        int isSpoken = appendBritishCardinal(text, text->m_isFinal, value) > 0;
        isAppended = isSpoken;
        if (value > 0 && value % 100 == 0) {
            if (isSpoken)
                appendText(text, pause200ms);
            isAppended = appendBritishHundreds(text, text->m_isFinal, value) > 0;
        }
        if (value > 100 && value % 100 != 0)
            forms |= 1 << NUMBER_SPELLED;
    }
    if (hasForm(forms, NUMBER_ORDINAL)) {
        if (isAppended)
            appendText(text, pause200ms);
        int isSpoken = appendBritishOrdinal(text, value, 0) > 0;
        isAppended = isSpoken;
        if (value <= 3) {
            if (isSpoken)
                appendText(text, pause200ms);
            isAppended = appendBritishOrdinal(text, value, 1) > 0;
        }
    }
    if (hasForm(forms, NUMBER_SPELLED)) {
        if (isAppended)
            appendText(text, pause200ms);
        appendBritishDigits(text, value, text->m_isFinal);
    }
    return 1;
}
