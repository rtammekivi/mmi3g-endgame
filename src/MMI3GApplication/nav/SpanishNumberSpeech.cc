/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
#include "navNumberSpeech.h"

extern const char *const s_spanishDigits[] __asm__("d_0947881c");
extern const char *const s_spanishFinalDigits[] __asm__("d_094787f4");
extern const char *const s_spanishTeens[] __asm__("d_09478844");
extern const char *const s_spanishFinalTeens[] __asm__("d_09478894");
extern const char *const s_spanishTens[] __asm__("d_0947886c");

extern const char pvz[] __asm__("s_094781dc");
extern const char cien[] __asm__("s_094781e0");
extern const char ciento[] __asm__("s_094781e8");
extern const char quinienTas[] __asm__("s_094781f0");
extern const char quinienTosp[] __asm__("s_09478200");
extern const char quinienTos[] __asm__("s_09478210");
extern const char sete[] __asm__("s_09478220");
extern const char nove[] __asm__("s_09478228");
extern const char cienTas[] __asm__("s_09478230");
extern const char cienTosp[] __asm__("s_0947823c");
extern const char cienTos[] __asm__("s_09478248");
extern const char vein[] __asm__("s_09478254");
extern const char tep[] __asm__("s_0947825c");
extern const char te[] __asm__("s_09478264");
extern const char veinTy[] __asm__("s_09478268");
extern const char tap[] __asm__("s_09478274");
extern const char ta[] __asm__("s_0947827c");
extern const char tay[] __asm__("s_09478280");
extern const char una[] __asm__("s_09478288");
extern const char un[] __asm__("s_0947828c");
extern const char pnz[] __asm__("s_09478290");
extern const char pause200ms[] __asm__("s_0947830c");

int appendSpanishOrdinal(CSpeechText *text, short value, int isFeminine) __asm__("FUN_082e26c8");

int appendSpanishNumber(CSpeechText *text, int isFinal, int value, int isCounting, int isFeminine) __asm__("FUN_082e23d8");
int appendSpanishNumberForms(CSpeechText *text, short value, unsigned int forms) __asm__("FUN_082e2714");

int appendSpanishNumber(CSpeechText *text, int isFinal, int value, int isCounting, int isFeminine)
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
            appendText(text, ciento);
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
            words = s_spanishDigits[hundreds];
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
        appendText(text, isFinal ? s_spanishFinalTeens[ones] : s_spanishTeens[ones]);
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
        appendText(text, s_spanishTens[tens]);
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
        words = isFinal ? s_spanishFinalDigits[ones] : s_spanishDigits[ones];
    last:
        appendText(text, words);
    }
end:
    if (!isFinal)
        appendText(text, pnz);
    return 1;
}

int appendSpanishNumberForms(CSpeechText *text, short value, unsigned int forms)
{
    bool isAppended = false;
    if (hasForm(forms, NUMBER_CARDINAL)) {
        isAppended = appendSpanishNumber(text, text->m_isFinal, value, 0, 1) > 0;
        if (isAppended)
            appendText(text, pause200ms);
        isAppended = appendSpanishNumber(text, text->m_isFinal, value, 0, 0) > 0;
        if (value >= 500 && value <= 599) {
            if (isAppended)
                appendText(text, pause200ms);
            isAppended = appendSpanishNumber(text, text->m_isFinal, value, 0, 1) > 0;
        }
    }
    if (value >= 1 && value <= 12 && hasForm(forms, NUMBER_ORDINAL)) {
        if (isAppended)
            appendText(text, pause200ms);
        isAppended = appendSpanishOrdinal(text, value, 1) > 0;
    }
    if (hasForm(forms, NUMBER_SPELLED)) {
        if (isAppended)
            appendText(text, pause200ms);
        appendDigits(text, value, s_spanishDigits, s_spanishFinalDigits);
    }
    return 1;
}
