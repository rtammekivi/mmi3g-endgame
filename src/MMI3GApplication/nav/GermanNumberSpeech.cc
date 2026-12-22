/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
#include "navNumberSpeech.h"

extern const char *const s_germanOrdinals[] __asm__("d_0946c1e0");
extern const char *const s_germanDigits[] __asm__("d_0946c194");
extern const char *const s_germanJoinedOnes[] __asm__("d_0946c1bc");
extern const int s_germanOneForms[] __asm__("d_0946c244");
extern const char moduleName[] __asm__("s_0946be00");
extern const char ordinalFunction[] __asm__("s_0946be08");
extern const char einhundert[] __asm__("s_0946bca8");
extern const char zweihundert[] __asm__("s_0946bcb4");
extern const char dreihundert[] __asm__("s_0946bcc0");
extern const char vierhundert[] __asm__("s_0946bccc");
extern const char fuenfhundert[] __asm__("s_0946bcd8");
extern const char sechshundert[] __asm__("s_0946bce8");
extern const char siebenhundert[] __asm__("s_0946bcf8");
extern const char achthundert[] __asm__("s_0946bd08");
extern const char neunhundert[] __asm__("s_0946bd14");
extern const char eins[] __asm__("s_0946acd4");
extern const char einen[] __asm__("s_0946bd20");
extern const char einem[] __asm__("s_0946bd28");
extern const char einer[] __asm__("s_0946bd30");
extern const char eine[] __asm__("s_0946bd38");
extern const char elf[] __asm__("s_0946bd40");
extern const char zwoelf[] __asm__("s_0946bd44");
extern const char zehn[] __asm__("s_0946bd4c");
extern const char zwanzig[] __asm__("s_0946bd54");
extern const char dreissig[] __asm__("s_0946bd5c");
extern const char vierzig[] __asm__("s_0946bd68");
extern const char fuenfzig[] __asm__("s_0946bd70");
extern const char sechzig[] __asm__("s_0946bd7c");
extern const char siebzig[] __asm__("s_0946bd84");
extern const char achtzig[] __asm__("s_0946bd8c");
extern const char neunzig[] __asm__("s_0946bd94");

int appendGermanNumber(CSpeechText *text, int isFinal, int value, int form) __asm__("FUN_082d4130");
int appendGermanOrdinal(CSpeechText *text, short value) __asm__("FUN_082d43b8");
int appendGermanInflectedOrdinal(CSpeechText *text, short value) __asm__("FUN_082d4404");
int appendGermanNumberForms(CSpeechText *text, short value, unsigned int forms) __asm__("FUN_082d4450");

int appendGermanNumber(CSpeechText *text, int isFinal, int value, int form)
{
    int hundreds = value / 100 % 10;
    int tens = value / 10 % 10;
    int ones = value % 10;
    switch (hundreds) {
    case 1:
        appendText(text, einhundert);
        break;
    case 2:
        appendText(text, zweihundert);
        break;
    case 3:
        appendText(text, dreihundert);
        break;
    case 4:
        appendText(text, vierhundert);
        break;
    case 5:
        appendText(text, fuenfhundert);
        break;
    case 6:
        appendText(text, sechshundert);
        break;
    case 7:
        appendText(text, siebenhundert);
        break;
    case 8:
        appendText(text, achthundert);
        break;
    case 9:
        appendText(text, neunhundert);
        break;
    }
    if (tens == 0) {
        const char *words;
        if (ones == 1) {
            words = eins;
            switch (form) {
            case 0:
                words = eins;
                break;
            case 1:
                words = einen;
                break;
            case 2:
                words = einem;
                break;
            case 3:
                words = einer;
                break;
            case 4:
                words = eine;
                break;
            }
        } else {
            words = s_germanDigits[ones];
        }
        appendText(text, words);
    } else if (tens == 1 && ones == 1) {
        appendText(text, elf);
    } else if (tens == 1 && ones == 2) {
        appendText(text, zwoelf);
    } else {
        appendText(text, s_germanJoinedOnes[ones]);
        switch (tens) {
        case 1:
            appendText(text, zehn);
            break;
        case 2:
            appendText(text, zwanzig);
            break;
        case 3:
            appendText(text, dreissig);
            break;
        case 4:
            appendText(text, vierzig);
            break;
        case 5:
            appendText(text, fuenfzig);
            break;
        case 6:
            appendText(text, sechzig);
            break;
        case 7:
            appendText(text, siebzig);
            break;
        case 8:
            appendText(text, achtzig);
            break;
        case 9:
            appendText(text, neunzig);
            break;
        }
    }
    return 1;
}

int appendGermanOrdinal(CSpeechText *text, short value)
{
    if (value >= 1 && value <= 12) {
        register const char *const *ordinals __asm__("r0") = s_germanOrdinals;
        return appendText(text, ordinals[value]);
    }
    speechRangeError(text, moduleName, ordinalFunction, value);
    return 0;
}

int appendGermanNumberForms(CSpeechText *text, short value, unsigned int forms)
{
    if (hasForm(forms, NUMBER_CARDINAL)) {
        for (unsigned i = 0; i < 4; i++) {
            appendGermanNumber(text, text->m_isFinal, value, s_germanOneForms[i]);
            if (value % 100 != 1)
                break;
        }
    }
    if (hasForm(forms, NUMBER_ORDINAL)) {
        appendGermanOrdinal(text, value);
        appendGermanInflectedOrdinal(text, value);
    }
    if (hasForm(forms, NUMBER_SPELLED))
        appendDigits(text, value, s_germanDigits, s_germanDigits);
    return 1;
}
