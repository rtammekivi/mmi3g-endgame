/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "navRussianSpeech.h"

extern const char platformMostdevCollectNavsubsystemSrcNavlibsUtilTstaticstringHpp[] __asm__("s_09468fb8");

void *copyBytes(void *to, const void *from, unsigned int size) __asm__("FUN_08049910");
void initTextNumber(CRussianText *text, int value) __asm__("FUN_082ce930");
int findText(const CRussianText *text, const char *words) __asm__("FUN_082ce084");
int isDigitAt(const char *text, unsigned int index) __asm__("FUN_082cea20");
bool isLetterAt(const char *text, unsigned int index) __asm__("FUN_082ceafc");
int parseNumber(const char *text, char **end, int base) __asm__("FUN_0804a400");

void middleText(const CRussianText *source, CRussianText *text, int start, int length) __asm__("FUN_082ce654");
void tailText(const CRussianText *source, CRussianText *text, int start) __asm__("FUN_082ce6e0");
void splitStreet(SRussianStreet *street, const SSpeechRequest *source) __asm__("FUN_082ce768");
void setStreet(SRussianStreet *street, const SSpeechRequest *source) __asm__("FUN_082ce804");
void findStreetNumber(SRussianStreet *street) __asm__("FUN_082ce950");
void findNumber(const char *text, int *value, int *start, int *end) __asm__("FUN_082cea68");
void keepLetters(char *text) __asm__("FUN_082ceb50");
char *charAt(char *const text, const unsigned int index) __asm__("FUN_082cebcc");

void middleText(const CRussianText *source, CRussianText *text, int start, int length)
{
    int size = textLength(source->m_text);
    if ((start >= 0 && size > start) != 0 && length <= size - start) {
        copyBytes((char *)textOf(text), source->m_text + start, length);
        ((char *)textOf(text))[length] = 0;
    } else
        assignText(text, s_emptyText);
}

void tailText(const CRussianText *source, CRussianText *text, int start)
{
    int size = textLength(source->m_text);
    if ((start >= 0 && size > start) != 0) {
        copyBytes((char *)textOf(text), source->m_text + start, size - start);
        ((char *)textOf(text))[size - start] = 0;
    } else
        assignText(text, s_emptyText);
}

void splitStreet(SRussianStreet *street, const SSpeechRequest *source)
{
    if (source->m_hasNumber) {
        street->m_isUnnumbered = 0;
        if (source->m_beforeLength > 0) {
            CRussianText name;
            initTextWith(&name, source->m_name);
            middleText(&name, &street->m_before, 0, source->m_beforeLength);
        }
        if (source->m_afterStart > 0) {
            CRussianText name;
            initTextWith(&name, source->m_name);
            tailText(&name, &street->m_after, source->m_afterStart);
        }
    } else
        street->m_isUnnumbered = 1;
}

void setStreet(SRussianStreet *street, const SSpeechRequest *source)
{
    street->m_isValid = textLength(source->m_name) != 0;
    if (street->m_isValid) {
        street->m_roadClass = source->m_roadClass;
        street->m_kind = source->m_kind;
        assignText(&street->m_name, source->m_name);
        street->m_number = source->m_number;
        splitStreet(street, source);
    }
}

void findStreetNumber(SRussianStreet *street)
{
    if (street->m_isValid) {
        CRussianText number;
        initTextNumber(&number, street->m_number);
        int start = findText(&street->m_name, textOf(&number));
        if (start == -1) {
            assignText(&street->m_before, s_emptyText);
            assignText(&street->m_after, s_emptyText);
        } else if (start >= 0) {
            if (start > 0)
                middleText(&street->m_name, &street->m_before, 0, start);
            int end = textLength(number.m_text) + start;
            if (end < (int)textLength(street->m_name.m_text))
                tailText(&street->m_name, &street->m_after, end);
        }
    }
}

void findNumber(const char *text, int *value, int *start, int *end)
{
    *end = -1;
    *start = -1;
    if (text[0]) {
        for (unsigned int i = 0; i < textLength(text); i++) {
            if (isDigitAt(text, i)) {
                char *rest;
                *start = i;
                *value = parseNumber(text + i, &rest, 10);
                if (*rest)
                    *end = rest - text - 1;
                else
                    *end = textLength(text) - 1;
                break;
            }
        }
    }
}

void keepLetters(char *text)
{
    if (text[0]) {
        CRussianText letters;
        initTextWith(&letters, s_emptyText);
        unsigned int used = 0;
        for (unsigned int i = 0; i < textLength(text); i++) {
            if (isLetterAt(text, i))
                letters.m_text[used++] = text[i];
        }
        letters.m_text[used] = 0;
        copyText(text, &letters);
    }
}

char *charAt(char *const text, const unsigned int index)
{
    if (index >= textLength(text))
        assertFailed(0, platformMostdevCollectNavsubsystemSrcNavlibsUtilTstaticstringHpp, 359);
    return &text[index];
}
