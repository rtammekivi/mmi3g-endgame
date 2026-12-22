/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: strlen=0x0804cc08 strncmp=0x0804b0cc */
#include "CISLitHouseNumber.h"

extern "C" unsigned strlen(const char *text);
extern "C" int strncmp(const char *first, const char *second, unsigned size);

static inline int isOdd(int number) { return number & 1; }
static inline int isEven(int number) { return (number & 1) == 0; }
static inline int isMissing(const void *data) { return data == 0; }

int parseLitDirection(const char *text)
{
    if (!text)
        return LitDirectionNone;
    switch (text[0]) {
    case 0:
        return LitDirectionNone;
    case 'N':
        if (!text[1])
            return LitDirectionNorth;
        if (text[1] == 'E' && !text[2])
            return LitDirectionNorthEast;
        if (text[1] == 'W' && !text[2])
            return LitDirectionNorthWest;
        break;
    case 'S':
        if (!text[1])
            return LitDirectionSouth;
        if (text[1] == 'E' && !text[2])
            return LitDirectionSouthEast;
        if (text[1] == 'W' && !text[2])
            return LitDirectionSouthWest;
        break;
    case 'E':
        if (!text[1])
            return LitDirectionEast;
        break;
    case 'W':
        if (!text[1])
            return LitDirectionWest;
        break;
    }
    return LitDirectionUnknown;
}

int overlapsHouseNumbers(int first, int last, unsigned type, int low, int high)
{
    switch (type) {
    case LitHouseNumberSingle:
        return low >= first && last >= high;
    case LitHouseNumberEven:
        if (first == last && isOdd(first))
            return 0;
        first += first & 1;
        last &= ~1;
        return last >= low && high >= first;
    case LitHouseNumberOdd:
        if (first == last && isEven(first))
            return 0;
        last |= 1;
        first |= 1;
        return last >= low && high >= first;
    case LitHouseNumberAll:
        return last >= low && high >= first;
    }
    return 0;
}

int containsHouseNumber(int number, unsigned type, int low, int high)
{
    switch (type) {
    case LitHouseNumberSingle:
        return number == low;
    case LitHouseNumberEven:
        return number >= low && high >= number && isEven(number);
    case LitHouseNumberOdd:
        return number >= low && high >= number && isOdd(number);
    case LitHouseNumberAll:
        return number >= low && high >= number;
    }
    return 0;
}

void collectNextCharacters(int number, const char *text, unsigned type, int low, int high, const char *suffix, int *characters)
{
    if (isMissing(characters) | isMissing(text))
        return;
    int size = strlen(text);
    if (!size) {
        if (number <= 0) {
            if (!low)
                characters['0'] = 1;
            for (int factor = 1; factor <= high; factor *= 10) {
                for (int digit = 1; digit <= 9; digit++) {
                    if (overlapsHouseNumbers(digit * factor, digit * factor + factor - 1, type, low, high))
                        characters['0' + digit] = 1;
                }
            }
        } else {
            int base = number * 10;
            for (int factor = 1; base * factor <= high; factor *= 10) {
                if (factor * (base + 10) > low) {
                    for (int digit = 0; digit <= 9; digit++) {
                        if (overlapsHouseNumbers(factor * (base + digit), factor * (base + digit) + factor - 1, type, low, high))
                            characters['0' + digit] = 1;
                    }
                }
            }
        }
    }
    if (!containsHouseNumber(number, type, low, high) || !suffix)
        return;
    if (size > (int)strlen(suffix))
        return;
    if (!strncmp(text, suffix, size))
        characters[(unsigned char)suffix[size]] = 1;
}

int isHouseNumberPrefix(int number, unsigned type, int low, int high)
{
    int base = number * 10;
    for (int factor = 1; base * factor <= high; factor *= 10) {
        if (factor * (base + 10) > low) {
            for (int digit = 0; digit <= 9; digit++) {
                if (overlapsHouseNumbers(factor * (base + digit), factor * (base + digit) + factor - 1, type, low, high))
                    return 1;
            }
        }
    }
    return 0;
}
