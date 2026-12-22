/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: strcpy=0x08048cd0 memset=0x0804b7cc */
#include "navRussianSpeech.h"

struct SRussianRoadPart {
    int m_number;
    CRussianText m_letters;
};

extern const char emptyText[] __asm__("s_09469028");

void *copyBytes(void *to, const void *from, unsigned int size) __asm__("FUN_08049910");
char *charAt(CRussianText *text, unsigned int index) __asm__("FUN_082cebcc");
void keepLetters(CRussianText *text) __asm__("FUN_082ceb50");
void lowerText(CRussianText *text) __asm__("FUN_082ce118");
void findNumber(const CRussianText *text, int *value, int *start, int *end) __asm__("FUN_082cea68");
void middleText(const CRussianText *source, CRussianText *text, int start, int length) __asm__("FUN_082ce654");
void tailText(const CRussianText *source, CRussianText *text, int start) __asm__("FUN_082ce6e0");

void fillText(CRussianText *const text, const int letter, unsigned int count) __asm__("FUN_082cedb0");
void spreadLetters(CRussianText *text, int separator) __asm__("FUN_082cede8");
void splitRoadName(CRussianSpeech *speech, SRussianRoadPart *parts, int *count) __asm__("FUN_082cef00");

void fillText(CRussianText *const text, const int letter, unsigned int count)
{
    if (count > 149)
        count = 149;
    memset(text->m_text, letter, count);
    text->m_text[count] = 0;
}

void spreadLetters(CRussianText *text, int separator)
{
    if (text->m_text[0] && textLength(text->m_text) * 2 <= 149) {
        CRussianText spread;
        fillText(&spread, separator, textLength(text->m_text) * 2 - 1);
        for (unsigned int i = 0; i < textLength(text->m_text); i++)
            *charAt(&spread, i * 2) = text->m_text[i];
        copyText(text->m_text, &spread);
    }
}

void splitRoadName(CRussianSpeech *speech, SRussianRoadPart *parts, int *count)
{
    *count = 0;
    if (parts) {
        CRussianText rest;
        CRussianText tail;
        strcpy(rest.m_text, speech->m_text.m_text);
        initText(&tail);
        while (rest.m_text[0] && *count <= 2) {
            int value;
            int start;
            int end;
            findNumber(&rest, &value, &start, &end);
            if (start < 0) {
                copyText(parts[*count].m_letters.m_text, &rest);
                parts[*count].m_number = -1;
                rest.m_text[0] = 0;
            } else {
                if (start == 0)
                    assignText(&parts[*count].m_letters, emptyText);
                else
                    middleText(&rest, &parts[*count].m_letters, 0, start);
                parts[*count].m_number = value;
                if (end < (int)textLength(rest.m_text) - 1) {
                    tailText(&rest, &tail, end + 1);
                    copyText(rest.m_text, &tail);
                } else
                    rest.m_text[0] = 0;
            }
            if (parts[*count].m_letters.m_text[0]) {
                keepLetters(&parts[*count].m_letters);
                lowerText(&parts[*count].m_letters);
                spreadLetters(&parts[*count].m_letters, ' ');
            }
            ++*count;
        }
    }
}
