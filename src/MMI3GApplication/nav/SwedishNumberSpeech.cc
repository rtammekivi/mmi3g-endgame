/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
#include "navNumberSpeech.h"

extern const char *const s_swedishDigits[] __asm__("d_094701ac");
extern const char *const s_swedishFinalDigits[] __asm__("d_09470184");
extern const char *const s_swedishTeens[] __asm__("d_094701d4");
extern const char *const s_swedishFinalTeens[] __asm__("d_094701fc");

extern const char fem[] __asm__("s_0946ef18");
extern const char sex[] __asm__("s_0946ef1c");
extern const char hundrap[] __asm__("s_0946fd24");
extern const char hundra[] __asm__("s_0946fd30");
extern const char tjugo[] __asm__("s_0946fd38");
extern const char tjugo2[] __asm__("s_0946fd40");
extern const char tjugop[] __asm__("s_0946fd48");
extern const char tret[] __asm__("s_0946fd50");
extern const char fyr[] __asm__("s_0946fd58");
extern const char sjut[] __asm__("s_0946fd60");
extern const char at[] __asm__("s_0946fd68");
extern const char nit[] __asm__("s_0946fd6c");
extern const char tiop[] __asm__("s_0946fd74");
extern const char tio[] __asm__("s_0946fd7c");
extern const char pnz[] __asm__("s_0946fd84");
extern const char pause200ms[] __asm__("s_0946fdf8");

int appendSwedishOrdinal(CSpeechText *text, short value, int isDefinite) __asm__("FUN_082d8e8c");

int appendSwedishNumber(CSpeechText *text, int isFinal, int value, int isJoined) __asm__("FUN_082d8c68");
int appendSwedishNumberForms(CSpeechText *text, short value, unsigned int forms) __asm__("FUN_082d8ed8");

int appendSwedishNumber(CSpeechText *text, int isFinal, int value, int isJoined)
{
    int hundreds = value / 100 % 10;
    int tens = value / 10 % 10;
    int ones = value % 10;
    if (hundreds != 0) {
        appendText(text, s_swedishDigits[hundreds]);
        if ((tens == 0 && ones == 0 && isFinal) != 0)
            appendText(text, hundrap);
        else
            appendText(text, hundra);
    }
    const char *words;
    const char *finalWords = 0;
    switch (tens) {
    case 1:
        appendText(text, isFinal ? s_swedishFinalTeens[ones] : s_swedishTeens[ones]);
        goto end;
    case 2:
        words = ones != 0 ? tjugo : tjugo2;
        finalWords = tjugop;
        break;
    case 3:
        words = tret;
        break;
    case 4:
        words = fyr;
        break;
    case 5:
        words = fem;
        break;
    case 6:
        words = sex;
        break;
    case 7:
        words = sjut;
        break;
    case 8:
        words = at;
        break;
    case 9:
        words = nit;
        break;
    default:
        goto ones;
    }
    if ((finalWords && isFinal) != 0) {
        if (ones == 0) {
            appendText(text, finalWords);
            goto end;
        }
    }
    appendText(text, words);
    if (!finalWords) {
        if ((isFinal && ones == 0) != 0) {
            appendText(text, tiop);
            goto end;
        }
        appendText(text, tio);
    }
ones:
    if ((ones == 0 && value != 0) == 0)
        appendText(text, isFinal ? s_swedishFinalDigits[ones] : s_swedishDigits[ones]);
end:
    int isOpen = isFinal == 0;
    int isAlone = isJoined == 0;
    if (isOpen & isAlone)
        appendText(text, pnz);
    return 1;
}

int appendSwedishNumberForms(CSpeechText *text, short value, unsigned int forms)
{
    text->m_isNumberJoined = 1;
    int isAppended = 0;
    if (hasForm(forms, NUMBER_CARDINAL))
        isAppended = appendSwedishNumber(text, text->m_isFinal, value, 0) > 0;
    if (hasForm(forms, NUMBER_ORDINAL)) {
        if (isAppended)
            appendText(text, pause200ms);
        int isSpoken = appendSwedishOrdinal(text, value, 1) > 0;
        isAppended = isSpoken;
        if (value <= 2) {
            if (isSpoken)
                appendText(text, pause200ms);
            isAppended = appendSwedishOrdinal(text, value, 0) > 0;
        }
    }
    if (hasForm(forms, NUMBER_SPELLED)) {
        if (isAppended)
            appendText(text, pause200ms);
        appendDigits(text, value, s_swedishDigits, s_swedishFinalDigits);
    }
    return 1;
}
