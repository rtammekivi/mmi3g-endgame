/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CGNamingText.h"

void joinSignNumber(const unsigned *from, unsigned *number) __asm__("FUN_0927b394");
const unsigned *splitSignText(const unsigned *text, unsigned short *prefix) __asm__("FUN_0927b482");
void capitalizeSignNumber(CGNamingText *text) __asm__("FUN_0927df80");

enum { SectionSign = 0xa7 };

inline int isDigit(unsigned code)
{
    return code - '0' <= 9;
}

inline int isSignCode(unsigned code)
{
    int a = code == '&';
    int b = isDigit(code);
    return a | b;
}

inline int isSpace(const unsigned &code)
{
    if (code == ' ')
        return 1;
    return 0;
}

inline void removeSignSpaces(unsigned *number)
{
    if (number) {
        int count = 0;
        int hasSpace = 0;
        for (int i = 0; number[i] && (isSignCode(number[i]) || isSpace(number[i]) || !hasSpace); i++) {
            if (number[i] != ' ') {
                number[count] = number[i];
                count++;
            } else if (!hasSpace) {
                hasSpace = count != 0;
            }
        }
        number[count] = 0;
    }
}

void joinSignNumber(const unsigned *from, unsigned *number)
{
    if (((from != 0) & (number != 0)) != 0) {
        const unsigned *read = from;
        const unsigned *dash = 0;
        unsigned *start = number;
        while (*read) {
            if (*read >= '0' && *read <= '9')
                break;
            if (*read == '-')
                dash = read;
            read++;
        }
        if (*read) {
            while ((*read && *read != '-') != 0)
                *number++ = *read++;
            *number = 0;
        } else {
            if (dash)
                from = dash + 1;
            if (from != number) {
                while (*from)
                    *number++ = *from++;
                *number = 0;
            }
        }
        removeSignSpaces(start);
    }
}

const unsigned *splitSignText(const unsigned *text, unsigned short *prefix)
{
    const unsigned *result = text;
    *prefix = 0;
    if (text) {
        while ((*text && *text != SectionSign) != 0)
            text++;
        if (*text == SectionSign) {
            *prefix = text[-1];
            result = text + 1;
        }
    }
    return result;
}

void capitalizeSignNumber(CGNamingText *text)
{
    unsigned *data = text->data();
    if (data) {
        for (unsigned count = text->capacity(); count; count--) {
            unsigned *code = data++;
            if (*code >= 'a' && *code <= 'z')
                *code -= 'a' - 'A';
        }
    }
}
