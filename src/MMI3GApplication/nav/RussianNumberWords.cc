/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "navRussianSpeech.h"

extern const char nomer[] __asm__("s_09468f5c");
extern const char sS[] __asm__("s_09468fa8");
extern const char s[] __asm__("s_0946902c");
extern const char streetName[] __asm__("s_09469038");
extern const char twoWords[] __asm__("s_0946903c");
extern const char threeWords[] __asm__("s_0946904c");

void initSentenceWith(CRussianSentence *sentence, const char *words) __asm__("FUN_082cdc3c");
int appendWords(CRussianSentence *sentence, const char *words) __asm__("FUN_082cde98");
int putSentence(CRussianText *text, const CRussianSentence *sentence) __asm__("FUN_082cd12c");

int numberValue(CRussianNumber *const number) __asm__("FUN_082cdfa4");
void appendNumberWithUnit(CRussianSpeech *speech, CRussianText *text, CRussianNumber *number) __asm__("FUN_082ce15c");
void appendRussianTime(CRussianSpeech *speech, CRussianText *text, CRussianNumber *hourNumber, CRussianNumber *minuteNumber) __asm__("FUN_082ce23c");
void appendPausedNumber(CRussianSpeech *speech, CRussianText *text, CRussianNumber *number) __asm__("FUN_082ce370");
void appendExitWords(CRussianSpeech *speech, CRussianText *text, CRussianNumber *number) __asm__("FUN_082cdf10");
void appendStreetWords(CRussianSpeech *speech, CRussianText *text, CRussianNumber *number) __asm__("FUN_082ce3f4");

static inline int isEmptyText(const CRussianText *text)
{
    if (text->m_text[0])
        return 0;
    return 1;
}

int numberValue(CRussianNumber *const number)
{
    return number->m_hundreds * 100 + number->m_tens * 10 + number->m_ones;
}

void appendNumberWithUnit(CRussianSpeech *speech, CRussianText *text, CRussianNumber *number)
{
    CRussianText unit;
    CRussianText words;
    initText(&unit);
    initText(&words);
    speech->unitText(number, &unit);
    numberText(number, &words);
    formatText(bufferOf(text), sS, textOf(&words), textOf(&unit));
}

void appendRussianTime(CRussianSpeech *speech, CRussianText *text, CRussianNumber *hourNumber, CRussianNumber *minuteNumber)
{
    if (speech->m_time.m_isValid) {
        unsigned char dayHour = speech->m_time.m_hour;
        if (dayHour > 23)
            return;
        unsigned char minute = speech->m_time.m_minute;
        if (minute <= 59) {
            unsigned char hour;
            if (speech->m_time.m_format == 2)
                hour = (dayHour + 11) % 12 + 1;
            else
                hour = dayHour;
            CRussianText hourWords;
            CRussianText hourUnit;
            CRussianText minuteWords;
            CRussianText minuteUnit;
            initText(&hourWords);
            initText(&hourUnit);
            initText(&minuteWords);
            initText(&minuteUnit);
            setNumber(hourNumber, hour);
            numberText(hourNumber, &hourWords);
            speech->hourText(hourNumber, &hourUnit);
            if (minute) {
                setNumber(minuteNumber, minute);
                numberText(minuteNumber, &minuteWords);
                speech->minuteText(minuteNumber, &minuteUnit);
            }
            speech->appendTime(text, &hourWords, &hourUnit, &minuteWords, &minuteUnit);
        }
    } else
        unknownToken(speech, text);
}

void appendPausedNumber(CRussianSpeech *speech, CRussianText *text, CRussianNumber *number)
{
    if (numberValue(number) <= 0)
        putText(text, s_emptyText);
    else {
        CRussianText words;
        initText(&words);
        numberText(number, &words);
        formatText(bufferOf(text), s, textOf(&words));
    }
}

void appendExitWords(CRussianSpeech *speech, CRussianText *text, CRussianNumber *number)
{
    appendPausedNumber(speech, text, number);
    if (text->m_text[0]) {
        CRussianSentence words;
        initSentenceWith(&words, nomer);
        appendWords(&words, bufferOf(text));
        putSentence(text, &words);
    }
}

void appendStreetWords(CRussianSpeech *speech, CRussianText *text, CRussianNumber *number)
{
    if (!speech->m_street.m_isValid)
        putText(text, s_emptyText);
    else if (!speech->m_street.m_number)
        formatText(bufferOf(text), streetName, textOf(&speech->m_street.m_name));
    else {
        CRussianText words;
        initText(&words);
        speech->prepareStreet();
        number->m_isLast = isEmptyText(&speech->m_street.m_after);
        numberText(number, &words);
        CRussianText *before = &speech->m_street.m_before;
        if (before->m_text[0] == 0) {
            CRussianText *after = &speech->m_street.m_after;
            if (isEmptyText(after))
                putText(text, textOf(&words));
            else
                formatText(bufferOf(text), twoWords, textOf(&words), textOf(after));
        } else {
            CRussianText *after = &speech->m_street.m_after;
            if (isEmptyText(after))
                formatText(bufferOf(text), twoWords, textOf(before), textOf(&words));
            else
                formatText(bufferOf(text), threeWords, textOf(before), textOf(&words), textOf(after));
        }
    }
}
