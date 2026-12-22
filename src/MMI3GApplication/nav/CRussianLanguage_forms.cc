/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
struct CRussianLanguage {
    const void *m_methods;
    void *m_streets;
    void *m_numbers;
    char m_c[166];
    char m_text[512];
};

extern const char argumentText2[] __asm__("s_0947bbf0");
extern const char emptyText[] __asm__("s_0947bc40");
extern const char argumentText[] __asm__("s_0947bc44");

int putText(char *text, const char *words) __asm__("FUN_082cd150");
const char *textOf(char *text) __asm__("FUN_082ccca4");
int appendWords(char *text, const char *words) __asm__("FUN_082cde98");
const char *numberText(CRussianLanguage *self, int isFinal, int value, int isOrdinal) __asm__("FUN_082ee890");
void splitNumber(void *numbers, int kind, int value, int isFinal) __asm__("FUN_082d0318");
int hundredsOf(void *numbers) __asm__("FUN_082ee820");
int tensOf(void *numbers) __asm__("FUN_082ccc06");
int digitOf(void *numbers) __asm__("FUN_082ccbf4");

const char *speechText(CRussianLanguage *self, int isFinal, int value, int form) __asm__("FUN_082eeaec");

const char *speechText(CRussianLanguage *self, int isFinal, int value, int form)
{
    switch (form) {
    case 1:
        putText(self->m_text, numberText(self, isFinal, value, 0));
        break;
    case 2:
        if ((unsigned short)(value - 1) <= 11)
            putText(self->m_text, numberText(self, isFinal, value, 1));
        else
            putText(self->m_text, emptyText);
        break;
    case 4:
        if (self->m_numbers) {
            splitNumber(self->m_numbers, 0, value, 0);
            int hundreds = hundredsOf(self->m_numbers);
            int tens = tensOf(self->m_numbers);
            int digit = digitOf(self->m_numbers);
            putText(self->m_text, emptyText);
            appendWords(self->m_text, numberText(self, isFinal, hundreds, 0));
            appendWords(self->m_text, argumentText);
            appendWords(self->m_text, numberText(self, isFinal, tens, 0));
            appendWords(self->m_text, argumentText);
            appendWords(self->m_text, numberText(self, isFinal, digit, 0));
        } else {
            putText(self->m_text, argumentText2);
        }
        break;
    default:
        putText(self->m_text, emptyText);
        break;
    }
    return textOf(self->m_text);
}
