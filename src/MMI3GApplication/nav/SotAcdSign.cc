/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: snprintf=0x080492f0 */
#include "SotAcdSign.h"

extern const char s_unlimited[] __asm__("s_09928aac");
extern const char s_limitText[] __asm__("s_09928ab0");
extern const char s_periodText[] __asm__("s_09928ab8");

extern "C" int snprintf(char *text, unsigned int size, const char *format, ...);

SotAcdPosition *normalisePosition(SotAcdPosition *position) __asm__("FUN_0827c314");

short SotAcdSign::toHeading(int code) const
{
    if ((unsigned int)code > 119)
        return -1;
    return (code * -3 + 450) % 360;
}

int SotAcdSign::decode(int x, int y, const signed char *data, unsigned int kind)
{
    unsigned short limit;
    int first;
    int second;
    if (!data)
        return 0;
    switch (kind) {
    case 1:
        m_position.m_x = x;
        m_position.m_y = y;
        m_position.m_flags = 0;
        normalisePosition(&m_position);
        m_heading = toHeading(data[0] & 127);
        m_info = data[0] & 128;
        m_letters = 0;
        m_digits = 0;
        snprintf(m_text, TextSize, s_unlimited);
        return 1;
    case 2: {
        m_position.m_x = x;
        m_position.m_y = y;
        m_position.m_flags = 0;
        normalisePosition(&m_position);
        m_heading = toHeading(data[0] & 127);
        unsigned char code = data[1];
        limit = code & 15;
        limit *= 10;
        unsigned char unit = code >> 4;
        first = 0;
        second = 0;
        if (limit == 0) {
            first = 'V';
            second = '3';
        }
        if (unit >= 1 && unit <= 3) {
            first = 'R';
            second = unit + '0';
        }
        m_info = (data[0] & 128) | unit;
        m_letters = 0;
        m_digits = 0;
        snprintf(m_text, TextSize, s_limitText, limit, first, second);
        return 1;
    }
    case 4: {
        m_position.m_x = x;
        m_position.m_y = y;
        m_position.m_flags = 0;
        normalisePosition(&m_position);
        m_heading = toHeading(data[0] & 127);
        unsigned char code = data[1];
        limit = code & 15;
        limit *= 10;
        unsigned char unit = code >> 4;
        first = 'V';
        second = unit + '0';
        if (limit != 0) {
            first = 'R';
            second += 4;
        }
        if (unit)
            unit = 1;
        m_info = (data[0] & 128) | unit;
        m_letters = data[2];
        m_digits = data[3];
        int fromLetter = firstLetter();
        int toLetter = lastLetter();
        int fromDigit = firstDigit();
        int toDigit = lastDigit();
        if (fromLetter != toLetter) {
            fromLetter = (unsigned char)(fromLetter + 'a');
            toLetter = (unsigned char)(toLetter + 'a');
        } else {
            toLetter = ' ';
            fromLetter = ' ';
        }
        if (fromDigit != toDigit) {
            fromDigit = (unsigned char)(fromDigit + '0');
            toDigit = (unsigned char)(toDigit + '0');
        } else {
            toDigit = ' ';
            fromDigit = ' ';
        }
        snprintf(m_text, TextSize, s_periodText, limit, first, second, fromLetter, toLetter, fromDigit, toDigit);
        return 1;
    }
    default:
        return 0;
    }
}
