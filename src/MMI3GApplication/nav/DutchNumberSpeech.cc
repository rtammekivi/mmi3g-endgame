/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
#include "navNumberSpeech.h"

extern const char *const s_dutchDigits[] __asm__("d_09472c34");
extern const char *const s_dutchFinalDigits[] __asm__("d_09472c0c");
extern const char *const s_dutchTeens[] __asm__("d_09472c5c");
extern const char *const s_dutchFinalTeens[] __asm__("d_09472c68");

extern const char pvz[] __asm__("s_094727f0");
extern const char honderd[] __asm__("s_094727f4");
extern const char honderdp[] __asm__("s_094727fc");
extern const char der[] __asm__("s_09472808");
extern const char ach[] __asm__("s_09472810");
extern const char tienp[] __asm__("s_09472818");
extern const char tien[] __asm__("s_09472820");
extern const char twin[] __asm__("s_09472828");
extern const char veer[] __asm__("s_09472830");
extern const char tach[] __asm__("s_09472838");
extern const char en[] __asm__("s_09472840");
extern const char tigp[] __asm__("s_09472844");
extern const char tig[] __asm__("s_0947284c");
extern const char pnz[] __asm__("s_09472854");

int appendDutchNumber(CSpeechText *text, int isFinal, int value) __asm__("FUN_082dbdc8");

int appendDutchNumber(CSpeechText *text, int isFinal, int value)
{
    appendText(text, pvz);
    int hundreds = value / 100 % 10;
    int tens = value / 10 % 10;
    int ones = value % 10;
    const char *words;
    if (hundreds != 0) {
        if (hundreds > 1)
            appendText(text, s_dutchDigits[hundreds]);
        words = honderd;
        if ((isFinal && ones == 0) != 0) {
            if (tens == 0)
                words = honderdp;
        }
        appendText(text, words);
    }
    words = 0;
    switch (tens) {
    case 0:
        if ((ones == 0 && value != 0) == 0) {
            words = isFinal ? s_dutchFinalDigits[ones] : s_dutchDigits[ones];
            appendText(text, words);
        }
        break;
    case 1:
        switch (ones) {
        case 0:
        case 1:
        case 2:
            appendText(text, isFinal ? s_dutchFinalTeens[ones] : s_dutchTeens[ones]);
            break;
        case 3:
            appendText(text, der);
            goto teen;
        case 8:
            appendText(text, ach);
            goto teen;
        default:
            appendText(text, s_dutchDigits[ones]);
        teen:
            appendText(text, isFinal ? tienp : tien);
            break;
        }
        break;
    case 2:
        words = twin;
        goto ty;
    case 3:
        words = der;
        goto ty;
    case 4:
        words = veer;
        goto ty;
    case 8:
        words = tach;
    default:
    ty:
        if (ones != 0) {
            appendText(text, s_dutchDigits[ones]);
            appendText(text, en);
        }
        if (!words)
            words = s_dutchDigits[tens];
        appendText(text, words);
        appendText(text, isFinal ? tigp : tig);
        break;
    }
    if (!isFinal)
        appendText(text, pnz);
    return 1;
}
