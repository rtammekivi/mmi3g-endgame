/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
#include "navNumberSpeech.h"

extern const char *const s_frenchDigits[] __asm__("d_09477054");
extern const char *const s_frenchFinalDigits[] __asm__("d_0947707c");
extern const char *const s_frenchOrdinals[] __asm__("d_09477134");

extern const char premiere[] __asm__("s_09476c64");
extern const char ieme[] __asm__("s_09476c70");
extern const char zfsF[] __asm__("s_09476c78");
extern const char nte[] __asm__("s_09476c80");
extern const char pause200ms[] __asm__("s_09476c88");

int appendFrenchNumber(CSpeechText *text, int isFinal, int value, int gender) __asm__("FUN_082e091c");

int appendFrenchOrdinal(CSpeechText *text, short value) __asm__("FUN_082e0d7c");
int appendFrenchNumberForms(CSpeechText *text, short value, unsigned int forms) __asm__("FUN_082e0df0");

int appendFrenchOrdinal(CSpeechText *text, short value)
{
    if (value == 1)
        return appendText(text, premiere);
    if (value >= 2 && value <= 12) {
        register const char *const *ordinals __asm__("r0") = s_frenchOrdinals;
        appendText(text, ordinals[value]);
        return appendText(text, ieme);
    }
    speechRangeError(text, zfsF, nte, value);
    return 0;
}

int appendFrenchNumberForms(CSpeechText *text, short value, unsigned int forms)
{
    int isAppended = 0;
    if (hasForm(forms, NUMBER_CARDINAL)) {
        if (appendFrenchNumber(text, text->m_isFinal, value, 0) > 0)
            appendText(text, pause200ms);
        isAppended = appendFrenchNumber(text, text->m_isFinal, value, 1) > 0;
    }
    if (hasForm(forms, NUMBER_ORDINAL)) {
        if (isAppended)
            appendText(text, pause200ms);
        isAppended = appendFrenchOrdinal(text, value) > 0;
    }
    if (hasForm(forms, NUMBER_SPELLED)) {
        if (isAppended)
            appendText(text, pause200ms);
        appendDigits(text, value, s_frenchDigits, s_frenchFinalDigits);
    }
    return 1;
}
