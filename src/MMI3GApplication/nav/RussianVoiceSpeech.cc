/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "navRussianSpeech.h"

extern const char eRus[] __asm__("s_09468f4c");
extern const char mRus[] __asm__("s_09468f54");

void prepareSpeech(CRussianSpeech *speech) __asm__("FUN_082cee70");
void initSentenceWith(CRussianSentence *sentence, const char *words) __asm__("FUN_082cdc3c");
int appendWords(CRussianSentence *sentence, const char *words) __asm__("FUN_082cde98");
int putSentence(CRussianText *text, const CRussianSentence *sentence) __asm__("FUN_082cd12c");

int countChar(const char *text, int letter) __asm__("FUN_082cdbd4");
int replaceChar(char *text, int letter, const char *replacement) __asm__("FUN_082cdd3c");
void prepareVoice(CRussianSpeech *speech) __asm__("FUN_082cde20");

int countChar(const char *text, int letter)
{
    int count = 0;
    for (unsigned int i = 0; i < textLength(text); i++)
        count += text[i] == letter;
    return count;
}

int replaceChar(char *text, int letter, const char *replacement)
{
    int isReplaced = 1;
    int count = countChar(text, letter);
    if (count && text[0]) {
        unsigned int length = count * textLength(replacement) + textLength(text) - count;
        if (length <= 149) {
            CRussianText result;
            initTextWith(&result, s_noText);
            unsigned int used = 0;
            for (unsigned int i = 0; i < textLength(text); i++) {
                if (text[i] != letter)
                    result.m_text[used++] = text[i];
                else
                    for (unsigned int k = 0; k < textLength(replacement); k++)
                        result.m_text[used++] = replacement[k];
            }
            result.m_text[used] = 0;
            copyText(text, &result);
        } else
            isReplaced = 0;
    }
    return isReplaced;
}

void prepareVoice(CRussianSpeech *speech)
{
    prepareSpeech(speech);
    if (speech->m_voice == 105) {
        replaceChar(speech->m_street.m_before.m_text, 'e', eRus);
        replaceChar(speech->m_street.m_before.m_text, 'm', mRus);
        replaceChar(speech->m_street.m_after.m_text, 'e', eRus);
        replaceChar(speech->m_street.m_after.m_text, 'm', mRus);
    }
}
