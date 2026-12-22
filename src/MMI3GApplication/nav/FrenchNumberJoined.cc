/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
#include "navNumberSpeech.h"

extern const char *const s_digits[] __asm__("d_09477054");
extern const char *const s_finalDigits[] __asm__("d_0947707c");
extern const char *const s_teens[] __asm__("d_09477104");
extern const char *const s_finalTeens[] __asm__("d_09477120");

extern const char quatre[] __asm__("s_09475970");
extern const char dix[] __asm__("s_09475a20");
extern const char vingt2[] __asm__("s_09475a80");
extern const char et[] __asm__("s_094766f4");
extern const char pvz[] __asm__("s_09476b08");
extern const char cent[] __asm__("s_09476b80");
extern const char cin[] __asm__("s_09476b88");
extern const char si[] __asm__("s_09476b90");
extern const char hui[] __asm__("s_09476b94");
extern const char cent2[] __asm__("s_09476b9c");
extern const char unep[] __asm__("s_09476ba4");
extern const char une[] __asm__("s_09476bac");
extern const char di[] __asm__("s_09476bb0");
extern const char vingtp[] __asm__("s_09476bb4");
extern const char vingt[] __asm__("s_09476bbc");
extern const char trentep[] __asm__("s_09476bc4");
extern const char trente[] __asm__("s_09476bcc");
extern const char tren[] __asm__("s_09476bd4");
extern const char quarantep[] __asm__("s_09476bdc");
extern const char quarante[] __asm__("s_09476be8");
extern const char quaran[] __asm__("s_09476bf4");
extern const char cinquantep[] __asm__("s_09476bfc");
extern const char cinquante[] __asm__("s_09476c08");
extern const char cinquan[] __asm__("s_09476c14");
extern const char soixantep[] __asm__("s_09476c20");
extern const char soixante[] __asm__("s_09476c2c");
extern const char soixan[] __asm__("s_09476c38");
extern const char quatreVingt[] __asm__("s_09476c40");
extern const char pnz[] __asm__("s_09476c50");

int appendFrenchNumber(CSpeechText *text, int isFinal, int value, int form) __asm__("FUN_082e091c");

int appendFrenchNumber(CSpeechText *text, int isFinal, int value, int form)
{
    int hundreds = value / 100 % 10;
    int rest = value % 100;
    appendText(text, pvz);
    if (hundreds == 1) {
        appendText(text, cent);
    } else if (hundreds != 0) {
        switch (hundreds) {
        case 5:
            appendText(text, cin);
            break;
        case 6:
            appendText(text, si);
            break;
        case 8:
            appendText(text, hui);
            break;
        default:
            appendText(text, s_digits[hundreds]);
        case 0:
        case 1:
            break;
        }
        if ((rest == 0 && isFinal) != 0)
            appendText(text, cent);
        else
            appendText(text, cent2);
    }
    if (rest != 0) {
        int tens = rest / 10 % 10;
        int digit = rest % 10;
        int isJoined = 1;
        const char *words;
        switch (tens) {
        case 0:
        digit:
            words = isFinal ? s_finalDigits[digit] : s_digits[digit];
            if (form == 1) {
                switch (digit) {
                case 6:
                    words = si;
                    break;
                case 8:
                    words = hui;
                    break;
                }
            }
            if ((form == 2 && digit == 1) != 0)
                words = isFinal ? unep : une;
            appendText(text, words);
            break;
        case 1:
        teen:
            if (digit == 7) {
                appendText(text, di);
                goto digit;
            }
            if (digit > 7) {
                appendText(text, dix);
                goto digit;
            }
            words = di;
            if ((form == 1 && digit == 0) == 0)
                words = isFinal ? s_finalTeens[digit] : s_teens[digit];
            appendText(text, words);
            break;
        case 2:
        twenty:
            if (digit == 0) {
                appendText(text, isFinal ? vingtp : vingt);
                break;
            }
            appendText(text, vingt2);
            if ((isJoined && digit == 1) == 0)
                goto digit;
            goto joined;
        case 3:
            switch (digit) {
            case 0:
                appendText(text, isFinal ? trentep : trente);
                break;
            case 1:
                appendText(text, trente);
                goto joined;
            case 2:
            case 3:
                appendText(text, tren);
                goto digit;
            default:
                appendText(text, trente);
                goto digit;
            }
            break;
        case 4:
            switch (digit) {
            case 0:
                appendText(text, isFinal ? quarantep : quarante);
                break;
            case 1:
                appendText(text, quarante);
                goto joined;
            case 2:
            case 3:
                appendText(text, quaran);
                goto digit;
            default:
                appendText(text, quarante);
                goto digit;
            }
            break;
        case 5:
            switch (digit) {
            case 0:
                appendText(text, isFinal ? cinquantep : cinquante);
                break;
            case 1:
                appendText(text, cinquante);
                goto joined;
            case 2:
            case 3:
                appendText(text, cinquan);
                goto digit;
            default:
                appendText(text, cinquante);
                goto digit;
            }
            break;
        case 6:
            switch (digit) {
            case 0:
                appendText(text, isFinal ? soixantep : soixante);
                break;
            case 1:
                appendText(text, soixante);
            joined:
                appendText(text, et);
                goto digit;
            case 2:
            case 3:
                appendText(text, soixan);
                goto digit;
            default:
                appendText(text, soixante);
                goto digit;
            }
            break;
        case 7:
            appendText(text, soixante);
            if (digit == 1)
                appendText(text, et);
            goto teen;
        case 8:
            appendText(text, quatre);
            isJoined = 0;
            goto twenty;
        case 9:
            appendText(text, quatreVingt);
            goto teen;
        }
    }
    if (!isFinal)
        appendText(text, pnz);
    return 1;
}
