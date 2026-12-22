/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

extern const unsigned offsetsFromUtf8[6] __asm__("d_09807e10");
extern const char trailingBytesForUtf8[256] __asm__("d_09807e28");
extern const unsigned char firstByteMark[7] __asm__("d_09807f28");

int ucs2ToString(const unsigned short *text, CHBString &string, unsigned size) __asm__("FUN_08c79e28");
int stringToUcs2(const CHBString &string, unsigned short *text, unsigned &size) __asm__("FUN_08c79f8c");

int ucs2ToString(const unsigned short *text, CHBString &string, unsigned size)
{
    if (!text)
        return 0;
    const unsigned short *source = text;
    const unsigned short *end = text + size;
    while (source < end) {
        char bytes[5];
        char *target = bytes;
        char *targetEnd = bytes + 4;
        unsigned character = *source++;
        if (character >= 0xd800 && character <= 0xdbff) {
            if (source < end) {
                unsigned low = *source;
                if (low >= 0xdc00 && low <= 0xdfff) {
                    character = ((character - 0xd800) << 10) + (low - 0xdc00) + 0x10000;
                    ++source;
                }
            } else {
                return 0;
            }
        }
        unsigned count;
        if (character < 0x80) {
            count = 1;
        } else if (character < 0x800) {
            count = 2;
        } else if (character < 0x10000) {
            count = 3;
        } else if (character < 0x110000) {
            count = 4;
        } else {
            count = 3;
            character = 0xfffd;
        }
        target += count;
        if (target > targetEnd)
            return 0;
        switch (count) {
        case 4:
            *--target = (character | 0x80) & 0xbf;
            character >>= 6;
        case 3:
            *--target = (character | 0x80) & 0xbf;
            character >>= 6;
        case 2:
            *--target = (character | 0x80) & 0xbf;
            character >>= 6;
        case 1:
            *--target = character | firstByteMark[count];
        }
        bytes[count] = 0;
        string = string + CHBString(bytes);
    }
    return 1;
}

inline int isLegalUtf8(const unsigned char *source, int length)
{
    unsigned char a;
    const unsigned char *p = source + length;
    switch (length) {
    default:
        return 0;
    case 4:
        if ((a = *--p) < 0x80 || a > 0xbf)
            return 0;
    case 3:
        if ((a = *--p) < 0x80 || a > 0xbf)
            return 0;
    case 2:
        if ((a = *--p) > 0xbf)
            return 0;
        switch (*source) {
        case 0xe0:
            if (a < 0xa0)
                return 0;
            break;
        case 0xed:
            if (a > 0x9f)
                return 0;
            break;
        case 0xf0:
            if (a < 0x90)
                return 0;
            break;
        case 0xf4:
            if (a > 0x8f)
                return 0;
            break;
        default:
            if (a < 0x80)
                return 0;
        }
    case 1:
        if (*source >= 0x80 && *source < 0xc2)
            return 0;
    }
    if (*source > 0xf4)
        return 0;
    return 1;
}

int stringToUcs2(const CHBString &string, unsigned short *text, unsigned &size)
{
    if (!text)
        return 0;
    const unsigned char *start = (const unsigned char *)string.c_str();
    int length = string.size() + 1;
    unsigned short *targetEnd = text + size;
    const unsigned char *source = start;
    const unsigned char *sourceEnd = start + length;
    unsigned short *target = text;
    while (source < sourceEnd) {
        unsigned character = 0;
        unsigned short extra = trailingBytesForUtf8[*source];
        if (source + extra >= sourceEnd)
            return 0;
        if (!isLegalUtf8(source, extra + 1))
            return 0;
        switch (extra) {
        case 5:
            character += *source++;
            character <<= 6;
        case 4:
            character += *source++;
            character <<= 6;
        case 3:
            character += *source++;
            character <<= 6;
        case 2:
            character += *source++;
            character <<= 6;
        case 1:
            character += *source++;
            character <<= 6;
        case 0:
            character += *source++;
        }
        character -= offsetsFromUtf8[extra];
        if (target >= targetEnd)
            return 0;
        if (character <= 0xffff) {
            if (character >= 0xd800 && character <= 0xdfff)
                *target++ = 0xfffd;
            else
                *target++ = character;
        } else if (character > 0x10ffff) {
            *target++ = 0xfffd;
        } else {
            if (target + 1 >= targetEnd)
                return 0;
            character -= 0x10000;
            *target++ = (character >> 10) + 0xd800;
            *target++ = (character & 0x3ff) + 0xdc00;
        }
    }
    size = target - text;
    return 1;
}
