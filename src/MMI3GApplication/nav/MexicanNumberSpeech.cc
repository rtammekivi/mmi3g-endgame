/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
#include "navNumberSpeech.h"

extern const char *const s_mexicanDigits[] __asm__("d_0947af2c");
extern const char *const s_mexicanFinalDigits[] __asm__("d_0947af04");
extern const char *const s_mexicanTeens[] __asm__("d_0947af54");
extern const char *const s_mexicanFinalTeens[] __asm__("d_0947afa4");
extern const char *const s_mexicanTens[] __asm__("d_0947af7c");

extern const char pvz[] __asm__("s_0947a9b4");
extern const char cien[] __asm__("s_0947a9b8");
extern const char cienTo[] __asm__("s_0947a9c0");
extern const char quinienTas[] __asm__("s_0947a9cc");
extern const char quinienTosp[] __asm__("s_0947a9dc");
extern const char quinienTos[] __asm__("s_0947a9ec");
extern const char sete[] __asm__("s_0947a9fc");
extern const char nove[] __asm__("s_0947aa04");
extern const char cienTas[] __asm__("s_0947aa0c");
extern const char cienTosp[] __asm__("s_0947aa18");
extern const char cienTos[] __asm__("s_0947aa24");
extern const char vein[] __asm__("s_0947aa30");
extern const char tep[] __asm__("s_0947aa38");
extern const char te[] __asm__("s_0947aa40");
extern const char veinTy[] __asm__("s_0947aa44");
extern const char tap[] __asm__("s_0947aa50");
extern const char ta[] __asm__("s_0947aa58");
extern const char tay[] __asm__("s_0947aa5c");
extern const char una[] __asm__("s_0947aa64");
extern const char un[] __asm__("s_0947aa68");
extern const char pnz[] __asm__("s_0947aa6c");
extern const char pause200ms[] __asm__("s_0947aaf4");

int appendMexicanOrdinal(CSpeechText *text, short value, int isFeminine) __asm__("FUN_082e574c");

int appendMexicanNumber(CSpeechText *text, int isFinal, int value, int isCounting, int isFeminine) __asm__("FUN_082e545c");
int appendMexicanNumberForms(CSpeechText *text, short value, unsigned int forms) __asm__("FUN_082e5798");

int appendMexicanNumber(CSpeechText *text, int isFinal, int value, int isCounting, int isFeminine)
{
    appendText(text, pvz);
    int hundreds = value / 100 % 10;
    int tens = value / 10 % 10;
    int ones = value % 10;
    const char *words;
    if (hundreds != 0) {
        if ((hundreds == 1 && tens == 0) != 0) {
            if (ones == 0) {
                appendText(text, cien);
                goto tens;
            }
        }
        switch (hundreds) {
        case 1:
            appendText(text, cienTo);
            words = 0;
            break;
        case 5:
            if (isFeminine)
                appendText(text, quinienTas);
            else if (text->m_isFinal)
                appendText(text, quinienTosp);
            else
                appendText(text, quinienTos);
            words = 0;
            break;
        case 7:
            words = sete;
            break;
        case 9:
            words = nove;
            break;
        case 2:
        case 3:
        case 4:
        case 6:
        case 8:
            words = s_mexicanDigits[hundreds];
            break;
        default:
            words = 0;
            break;
        }
        if (words) {
            appendText(text, words);
            if (isFeminine) {
                appendText(text, cienTas);
            } else {
                if ((isFinal && tens == 0) != 0) {
                    if (ones == 0) {
                        appendText(text, cienTosp);
                        goto tens;
                    }
                }
                appendText(text, cienTos);
            }
        }
    }
tens:
    switch (tens) {
    case 0:
        break;
    case 1:
        appendText(text, isFinal ? s_mexicanFinalTeens[ones] : s_mexicanTeens[ones]);
        goto end;
    case 2:
        if (ones == 0) {
            appendText(text, vein);
            appendText(text, text->m_isFinal ? tep : te);
            goto end;
        }
        appendText(text, veinTy);
        break;
    default:
        appendText(text, s_mexicanTens[tens]);
        if ((ones == 0 && isFinal) != 0) {
            appendText(text, tap);
            goto end;
        }
        if (ones == 0) {
            appendText(text, ta);
            goto end;
        }
        appendText(text, tay);
        break;
    }
    if ((ones == 0 && value != 0) == 0) {
        if (!isCounting) {
            if (ones == 1) {
                words = isFeminine ? una : un;
                goto last;
            }
        }
        words = isFinal ? s_mexicanFinalDigits[ones] : s_mexicanDigits[ones];
    last:
        appendText(text, words);
    }
end:
    if (!isFinal)
        appendText(text, pnz);
    return 1;
}

int appendMexicanNumberForms(CSpeechText *text, short value, unsigned int forms)
{
    bool isAppended = false;
    if (forms & 1) {
        isAppended = appendMexicanNumber(text, text->m_isFinal, value, 0, 1) > 0;
        if (isAppended)
            appendText(text, pause200ms);
        isAppended = appendMexicanNumber(text, text->m_isFinal, value, 0, 0) > 0;
        if (value >= 500 && value <= 599) {
            if (isAppended)
                appendText(text, pause200ms);
            isAppended = appendMexicanNumber(text, text->m_isFinal, value, 1, 0) > 0;
        }
    }
    if (value >= 1 && value <= 12 && hasForm(forms, NUMBER_ORDINAL)) {
        if (isAppended)
            appendText(text, pause200ms);
        isAppended = appendMexicanOrdinal(text, value, 1) > 0;
    }
    if (hasForm(forms, NUMBER_SPELLED)) {
        if (isAppended)
            appendText(text, pause200ms);
        appendDigits(text, value, s_mexicanDigits, s_mexicanFinalDigits);
    }
    return 1;
}
