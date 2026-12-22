/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "navNumberSpeech.h"

struct CRussianLanguage {
    const void *m_methods;
    void *m_streets;
    void *m_numbers;
    char m_c[166];
    char m_text[512];
};

void clearText(char *text) __asm__("FUN_082cd780");
int putText(char *text, const char *words) __asm__("FUN_082cd150");
const char *textOf(char *text) __asm__("FUN_082ccca4");
int appendWords(char *text, const char *words) __asm__("FUN_082cde98");
const char *numberText(CRussianLanguage *self, int isFinal, int value, int isOrdinal) __asm__("FUN_082ee890");
void splitNumber(void *numbers, int kind, int value, int isFinal) __asm__("FUN_082d0318");
int hundredsOf(void *numbers) __asm__("FUN_082ee820");
int tensOf(void *numbers) __asm__("FUN_082ccc06");
int digitOf(void *numbers) __asm__("FUN_082ccbf4");
const char *speechText(CRussianLanguage *self, int isFinal, int value, int form) __asm__("FUN_082eeaec");

int appendForms(CRussianLanguage *self, CSpeechText *text, int value, unsigned int forms) __asm__("FUN_082eec40");

int appendForms(CRussianLanguage *self, CSpeechText *text, int value, unsigned int forms)
{
    char buffer[512];
    int isComplete = 1;
    if (text) {
        int isFinal = text->m_isFinal == 1;
        clearText(buffer);
        if (isComplete && hasForm(forms, 0)) {
            putText(buffer, speechText(self, isFinal, value, 1));
            if (*buffer)
                appendText(text, textOf(buffer));
            else
                isComplete = 0;
        }
        if (isComplete && hasForm(forms, 1)) {
            putText(buffer, speechText(self, isFinal, value, 2));
            if (*buffer)
                appendText(text, textOf(buffer));
            else
                isComplete = 0;
        }
        if (isComplete && hasForm(forms, 2)) {
            putText(buffer, speechText(self, isFinal, value, 4));
            if (*buffer)
                appendText(text, textOf(buffer));
            else
                isComplete = 0;
        }
    } else {
        isComplete = 0;
    }
    return isComplete;
}
