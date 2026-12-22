/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: strlen=0x0804cc08 strchr=0x0804ce00 */
#include "CISLitText.h"

extern "C" unsigned strlen(const char *text);
extern "C" char *strchr(const char *text, int character);

static inline int isPresent(const void *data) { return data != 0; }
static inline int isGreater(int first, int second) { return first > second; }
static inline int isMissing(const void *data) { return data == 0; }

void copyLitTextRotated(const char *source, char *target, int size, int separator)
{
    if (!(isPresent(source) & isPresent(target)) || !size)
        return;
    int position = 0;
    while (source[position] && source[position] != separator)
        position++;
    if (source[position] == separator) {
        int index = position + 1;
        size--;
        char character;
        while (size > 0 && (character = source[index]) != 0) {
            *target++ = character;
            index++;
            size--;
        }
        index = 0;
        while (isGreater(size, 0) & isGreater(position, index)) {
            *target++ = source[index];
            index++;
            size--;
        }
        *target = 0;
    } else {
        copyLitText(target, source, size);
    }
}

void swapLitTextWords(char *text, int separator)
{
    if (!text)
        return;
    char character;
    char *middle = strchr(text, separator);
    if (!middle)
        return;
    char *end = middle + strlen(middle);
    char *first = text;
    char *last = middle - 1;
    while (first < last) {
        character = *first;
        *first++ = *last;
        *last-- = character;
    }
    first = middle + 1;
    last = end - 1;
    while (first < last) {
        character = *first;
        *first++ = *last;
        *last-- = character;
    }
    for (first = middle; first < end; first++)
        first[0] = first[1];
    first = text;
    last = end - 2;
    while (first < last) {
        character = *first;
        *first++ = *last;
        *last-- = character;
    }
}

static inline int isContinuation(unsigned char character) { return character >= 128 && character <= 191; }
static inline int isExtended(unsigned char character) { return character >= 128; }
static inline int isWithin(unsigned char character) { return character <= 191; }

int decodeUtf8(const unsigned char **text)
{
    const unsigned char *position = *text;
    unsigned short character = *position++;
    *text = position;
    if (character > 191) {
        if ((character & 224) == 192) {
            unsigned char second = position[0];
            if (second >= 128 && second <= 191) {
                character = (character & 63) << 6 | (second & 63);
                *text = position + 1;
            }
        } else if ((character & 240) == 224) {
            unsigned char second = position[0];
            unsigned char third = position[1];
            if ((isContinuation(second) & isExtended(third)) && third <= 191) {
                character = (character & 31) << 12 | (second & 63) << 6 | (third & 63);
                *text = position + 2;
            }
        } else {
            unsigned char second = position[0];
            unsigned char third = position[1];
            unsigned char fourth = position[2];
            if ((isContinuation(second) & isExtended(third)) && (isWithin(third) & isExtended(fourth)) && fourth <= 191) {
                character = (character & 15) << 18 | (second & 63) << 12 | (third & 63) << 6 | (fourth & 63);
                *text = position + 3;
            }
        }
    }
    return character;
}

int convertToUtf8(const char *source, char *target, int size)
{
    if ((isMissing(source) | isMissing(target)) || size <= 0)
        return 0;
    int length = 0;
    while (*source) {
        unsigned char character = *source++;
        if ((signed char)character >= 0) {
            if (size > 1) {
                *target++ = character;
                size--;
            }
            length++;
        } else {
            if (size > 2) {
                *target++ = (character >> 6) | 192;
                *target++ = (character & 63) | 128;
                size -= 2;
            } else {
                size = 0;
            }
            length += 2;
        }
    }
    *target = 0;
    return length;
}
