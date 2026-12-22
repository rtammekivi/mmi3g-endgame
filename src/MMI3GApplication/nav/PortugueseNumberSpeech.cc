/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
#include "navNumberSpeech.h"

extern const char *const s_portugueseDigits[] __asm__("d_0947183c");
extern const char *const s_portugueseFinalDigits[] __asm__("d_09471864");

extern const char pause200ms[] __asm__("s_094713e4");

int appendPortugueseCardinal(CSpeechText *text, int isFinal, int value, int isMasculine) __asm__("FUN_082da7e4");
int appendPortugueseOrdinal(CSpeechText *text, short value, int isFeminine) __asm__("FUN_082da83c");

int appendPortugueseNumberForms(CSpeechText *text, short value, unsigned int forms) __asm__("FUN_082da888");

int appendPortugueseNumberForms(CSpeechText *text, short value, unsigned int forms)
{
    int isAppended = 0;
    if (hasForm(forms, NUMBER_CARDINAL)) {
        int isSpoken = appendPortugueseCardinal(text, text->m_isFinal, value, 1) > 0;
        isAppended = isSpoken;
        if (value >= 500 && value <= 599) {
            if (isSpoken)
                appendText(text, pause200ms);
            isAppended = appendPortugueseCardinal(text, text->m_isFinal, value, 0) > 0;
        }
    }
    if (value >= 1 && value <= 12 && hasForm(forms, NUMBER_ORDINAL)) {
        if (isAppended)
            appendText(text, pause200ms);
        isAppended = appendPortugueseOrdinal(text, value, 1) > 0;
    }
    if (hasForm(forms, NUMBER_SPELLED)) {
        if (isAppended)
            appendText(text, pause200ms);
        appendDigits(text, value, s_portugueseDigits, s_portugueseFinalDigits);
    }
    return 1;
}
