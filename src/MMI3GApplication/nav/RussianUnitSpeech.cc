/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "navRussianSpeech.h"

extern const char sSSS[] __asm__("s_09468b10");
extern const char sSNolMinut[] __asm__("s_09468b2c");
extern const char minutu[] __asm__("s_09468b98");
extern const char minuty[] __asm__("s_09468ba0");
extern const char minut[] __asm__("s_09468ba8");
extern const char tschas[] __asm__("s_09468bb0");
extern const char tschasa[] __asm__("s_09468bb8");
extern const char tschasow[] __asm__("s_09468bc0");
extern const char metrow[] __asm__("s_09468bcc");
extern const char jardow[] __asm__("s_09468bd4");
extern const char futow[] __asm__("s_09468bdc");
extern const char kilomeTr[] __asm__("s_09468be4");
extern const char kilomeTra[] __asm__("s_09468bf0");
extern const char kilomeTrow[] __asm__("s_09468c00");
extern const char milju[] __asm__("s_09468c10");
extern const char mili[] __asm__("s_09468c18");
extern const char mil[] __asm__("s_09468c20");
extern const char odnuTschetWertMili[] __asm__("s_09468c24");
extern const char polmili[] __asm__("s_09468c44");
extern const char triTschetWertiMili[] __asm__("s_09468c50");

int lastDigit(int value) __asm__("FUN_082ccbf4");
int isTeen(int value) __asm__("FUN_082ccc06");

void appendTimeWords(CRussianSpeech *speech, CRussianText *text, CRussianText *hour, CRussianText *hourUnit, CRussianText *minute, CRussianText *minuteUnit) __asm__("FUN_082cccb4");
void minuteUnit(CRussianSpeech *speech, int value, CRussianText *text) __asm__("FUN_082ccdd8");
void hourUnit(CRussianSpeech *speech, int value, CRussianText *text) __asm__("FUN_082cce70");
void distanceUnit(CRussianSpeech *speech, int value, CRussianText *text) __asm__("FUN_082ccf08");

void appendTimeWords(CRussianSpeech *speech, CRussianText *text, CRussianText *hour, CRussianText *hourUnit, CRussianText *minute, CRussianText *minuteUnit)
{
    if (!minute->isEmpty())
        formatText(bufferOf(text), sSSS, textOf(hour), textOf(hourUnit), textOf(minute), textOf(minuteUnit));
    else
        formatText(bufferOf(text), sSNolMinut, textOf(hour), textOf(hourUnit));
}

void minuteUnit(CRussianSpeech *speech, int value, CRussianText *text)
{
    if (lastDigit(value) == 1 && isTeen(value) != 1)
        assignText(text, minutu);
    else if (lastDigit(value) > 1 && lastDigit(value) < 5 && isTeen(value) != 1)
        assignText(text, minuty);
    else
        assignText(text, minut);
}

void hourUnit(CRussianSpeech *speech, int value, CRussianText *text)
{
    if (lastDigit(value) == 1 && isTeen(value) != 1)
        assignText(text, tschas);
    else if (lastDigit(value) > 1 && lastDigit(value) < 5 && isTeen(value) != 1)
        assignText(text, tschasa);
    else
        assignText(text, tschasow);
}

void distanceUnit(CRussianSpeech *speech, int value, CRussianText *text)
{
    speech->m_usedParts |= 0x400000;
    switch (speech->m_distance.m_unit) {
    case 1:
        assignText(text, metrow);
        break;
    case 4:
        assignText(text, jardow);
        break;
    case 3:
        assignText(text, futow);
        break;
    case 2:
        if (lastDigit(value) == 1 && isTeen(value) != 1)
            assignText(text, kilomeTr);
        else if (lastDigit(value) > 1 && lastDigit(value) < 5 && isTeen(value) != 1)
            assignText(text, kilomeTra);
        else
            assignText(text, kilomeTrow);
        break;
    case 6:
        if (lastDigit(value) == 1 && isTeen(value) != 1)
            assignText(text, milju);
        else if (lastDigit(value) > 1 && lastDigit(value) < 5 && isTeen(value) != 1)
            assignText(text, mili);
        else
            assignText(text, mil);
        break;
    case 5:
        switch (lastDigit(value)) {
        case 1:
            assignText(text, odnuTschetWertMili);
            break;
        case 2:
            assignText(text, polmili);
            break;
        case 3:
            assignText(text, triTschetWertiMili);
            break;
        default:
            assignText(text, s_noText);
        }
        break;
    default:
        assignText(text, s_noText);
    }
}
