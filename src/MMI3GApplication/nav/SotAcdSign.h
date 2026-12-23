#ifndef SOTACDSIGN_H
#define SOTACDSIGN_H

#include "SotAcdList.h"

class SotAcdSign {
public:
    enum { TextSize = 10 };

    SotAcdSign();
    short toHeading(int code) const __asm__("FUN_08f43b10");
    int decode(int x, int y, const signed char *data, unsigned int kind) __asm__("FUN_08f43b58");
    int firstLetter() const __asm__("FUN_08f43a58");
    int lastLetter() const __asm__("FUN_08f43a6c");
    int firstDigit() const __asm__("FUN_08f43a80");
    int lastDigit() const __asm__("FUN_08f43a9a");
    const SotAcdPosition *position() const __asm__("FUN_08f3d0de");
    const char *text() const __asm__("FUN_08f3d0f0");
    short heading() const __asm__("FUN_08f3d102");
    unsigned char info() const __asm__("FUN_08f3d114");

private:
    const char *m_name;
    SotAcdPosition m_position;
    char m_text[TextSize];
    short m_heading;
    unsigned char m_info;
    char m_letters;
    char m_digits;
};

#endif
