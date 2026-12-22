/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "navRussianSpeech.h"

extern const void *const s_russianNumberMethods[] __asm__("d_09468974");

void constructNumber(CRussianNumber *const number, const int isLast, const int value, const int gender) __asm__("FUN_082d0180");
void setNumber(CRussianNumber *const number, const int value) __asm__("FUN_082d0274");

void constructNumber(CRussianNumber *const number, const int isLast, const int value, const int gender)
{
    number->m_methods = s_russianNumberMethods;
    number->m_hundreds = value / 100 % 10;
    number->m_tens = value / 10 % 10;
    number->m_ones = value % 10;
    number->m_isLast = isLast;
    number->m_gender = gender;
    number->m_parts = 0;
    number->m_isOutOfRange = (unsigned int)value > 999;
}

void setNumber(CRussianNumber *const number, const int value)
{
    number->m_hundreds = value / 100 % 10;
    number->m_tens = value / 10 % 10;
    number->m_ones = value % 10;
    number->m_isOutOfRange = (unsigned int)value > 999;
}
