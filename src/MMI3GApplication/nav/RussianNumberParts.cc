/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: strcpy=0x08048cd0 */
#include "navRussianSpeech.h"

extern const char *const s_russianDigits[] __asm__("d_09469c24");
extern const char *const s_russianOrdinals[] __asm__("d_09469c60");
extern const char *const s_russianShortDigits[] __asm__("d_09469c4c");
extern const char s_noEnding[] __asm__("d_09469a34");

extern const char odin[] __asm__("s_094699f4");
extern const char p[] __asm__("s_09469b00");
extern const char sS[] __asm__("s_09469b04");
extern const char ub[] __asm__("s_09469b0c");
extern const char sSSS[] __asm__("s_09469b10");
extern const char sSS[] __asm__("s_09469b20");
extern const char sSSSS[] __asm__("s_09469b30");
extern const char sSS2[] __asm__("s_09469b48");
extern const char sSSS2[] __asm__("s_09469b50");
extern const char odnu[] __asm__("s_09469bac");
extern const char dwe[] __asm__("s_09469bb4");
extern const char desjat[] __asm__("s_09469bb8");
extern const char tschetyr[] __asm__("s_09469bc0");
extern const char nadzat[] __asm__("s_09469bcc");
extern const char dewjanosTo[] __asm__("s_09469bd8");
extern const char sorok[] __asm__("s_09469be8");
extern const char dzat[] __asm__("s_09469bf0");
extern const char desjat2[] __asm__("s_09469bf8");
extern const char sto[] __asm__("s_09469c04");
extern const char dweSti[] __asm__("s_09469c08");
extern const char sta[] __asm__("s_09469c14");
extern const char sot[] __asm__("s_09469c1c");

int numberValue(const CRussianNumber *number) __asm__("FUN_082cdfa4");
const char *wordsOf(const CRussianText *text) __asm__("FUN_082cfaf8");
int appendWords(CRussianText *text, const char *words) __asm__("FUN_082cfe48");

CRussianText joinNumber(CRussianNumber *number, const CRussianText &hundreds, const CRussianText &tens, const CRussianText &ones) __asm__("FUN_082cfb08");
CRussianText onesText(CRussianNumber *const number) __asm__("FUN_082cfd08");
CRussianText tensText(CRussianNumber *const number) __asm__("FUN_082cfec0");
CRussianText hundredsText(CRussianNumber *const number) __asm__("FUN_082d0098");

CRussianText joinNumber(CRussianNumber *number, const CRussianText &hundreds, const CRussianText &tens, const CRussianText &ones)
{
    CRussianText result;
    char ending[4];
    initText(&result);
    if (number->m_gender == 0 && numberValue(number) != 0)
        strcpy(ending, number->m_isLast ? p : s_noEnding);
    else
        strcpy(ending, s_noEnding);
    switch (number->m_parts) {
    case 4:
        formatText((char *)textOf(&result), sS, wordsOf(&hundreds), ending);
        break;
    case 6:
        formatText((char *)textOf(&result), sSSS, wordsOf(&hundreds), wordsOf(&tens), ending, number->m_isGenitive ? ub : s_noEnding);
        break;
    case 5:
        formatText((char *)textOf(&result), sSS, wordsOf(&hundreds), wordsOf(&ones), ending);
        break;
    case 7:
        formatText((char *)textOf(&result), sSSSS, wordsOf(&hundreds), wordsOf(&tens), number->m_isGenitive ? ub : s_noEnding, wordsOf(&ones), ending);
        break;
    case 2:
        formatText((char *)textOf(&result), sSS2, wordsOf(&tens), ending, number->m_isGenitive ? ub : s_noEnding);
        break;
    case 1:
        formatText((char *)textOf(&result), sS, wordsOf(&ones), ending);
        break;
    case 3:
        formatText((char *)textOf(&result), sSSS2, wordsOf(&tens), number->m_isGenitive ? ub : s_noEnding, wordsOf(&ones), ending);
        break;
    }
    return result;
}

CRussianText onesText(CRussianNumber *const number)
{
    CRussianText result;
    initText(&result);
    number->m_parts &= ~RUSSIAN_ONES;
    if (number->m_tens != 1) {
        switch (number->m_gender) {
        case 0:
            number->m_parts |= RUSSIAN_ONES;
            switch (number->m_ones) {
            case 1:
            case 2:
                assignText(&result, number->m_isFeminine == 0 ? s_russianDigits[number->m_ones] : number->m_ones == 1 ? odnu : dwe);
                break;
            case 0:
                if (numberValue(number) == 0)
                    assignText(&result, s_russianDigits[number->m_ones]);
                else
                    number->m_parts &= ~RUSSIAN_ONES;
                break;
            default:
                assignText(&result, s_russianDigits[number->m_ones]);
            }
            break;
        case 1:
            if (number->m_tens == 0) {
                assignText(&result, s_russianOrdinals[number->m_ones]);
                number->m_parts |= RUSSIAN_ONES;
            }
            break;
        case 2:
            if (number->m_ones >= 1 && number->m_ones <= 4) {
                assignText(&result, s_russianShortDigits[number->m_ones]);
                number->m_parts |= RUSSIAN_ONES;
            }
            break;
        }
    }
    return result;
}

CRussianText tensText(CRussianNumber *const number)
{
    CRussianText result;
    initText(&result);
    switch (number->m_gender) {
    case 0:
        number->m_parts |= RUSSIAN_TENS;
        switch (number->m_tens) {
        case 0:
            number->m_parts &= ~RUSSIAN_TENS;
            break;
        case 1:
            if (number->m_ones == 0)
                assignText(&result, desjat);
            else {
                switch (number->m_ones) {
                case 1:
                    assignText(&result, odin);
                    number->m_isGenitive = 1;
                    break;
                case 4:
                    assignText(&result, tschetyr);
                    number->m_isGenitive = 1;
                    break;
                case 2:
                    assignText(&result, dwe);
                    break;
                default:
                    assignText(&result, s_russianDigits[number->m_ones]);
                }
                appendWords(&result, nadzat);
            }
            break;
        default:
            switch (number->m_tens) {
            case 9:
                assignText(&result, dewjanosTo);
                break;
            case 4:
                assignText(&result, sorok);
                break;
            case 2:
            case 3:
                assignText(&result, s_russianDigits[number->m_tens]);
                appendWords(&result, dzat);
                break;
            case 7:
            case 8:
                {
                    number->m_isGenitive = 1;
                    const short &digit = number->m_tens;
                    assignText(&result, s_russianDigits[digit]);
                }
                appendWords(&result, desjat2);
                break;
            default:
                assignText(&result, s_russianDigits[number->m_tens]);
                appendWords(&result, desjat2);
            }
        }
        break;
    case 1:
        if (number->m_tens == 1 && (unsigned int)number->m_ones <= 2) {
            number->m_parts |= RUSSIAN_TENS;
            int index = number->m_ones;
            index += 10;
            assignText(&result, s_russianOrdinals[index]);
        } else
            number->m_parts &= ~RUSSIAN_TENS;
        break;
    default:
        number->m_parts &= ~RUSSIAN_TENS;
    }
    return result;
}

CRussianText hundredsText(CRussianNumber *const number)
{
    CRussianText result;
    initText(&result);
    if (number->m_gender == 0) {
        number->m_parts |= RUSSIAN_HUNDREDS;
        switch (number->m_hundreds) {
        case 0:
            assignText(&result, s_noEnding);
            number->m_parts &= ~RUSSIAN_HUNDREDS;
            break;
        case 1:
            assignText(&result, sto);
            break;
        case 2:
            assignText(&result, dweSti);
            break;
        case 3:
        case 4:
            assignText(&result, s_russianDigits[number->m_hundreds]);
            appendWords(&result, sta);
            break;
        default:
            assignText(&result, s_russianDigits[number->m_hundreds]);
            appendWords(&result, sot);
        }
    } else
        number->m_parts &= ~RUSSIAN_HUNDREDS;
    return result;
}
