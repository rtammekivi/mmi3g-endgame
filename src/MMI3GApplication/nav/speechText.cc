/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: strlen=0x0804cc08 */
#include "CRGSegInfo.h"

extern "C" unsigned int strlen(const char *s);

struct SSpeechText;

int appendText(SSpeechText *text, const char *part) __asm__("FUN_082ac340");
const char *streetNumber(const char *name, short length) __asm__("FUN_082ac780");

int spellText(SSpeechText *text, const char *spelling) __asm__("FUN_082ac4a8");
const char *shortStreetNumber(const SSegmentRecord *record, int maxLength) __asm__("FUN_082ac808");

int spellText(SSpeechText *text, const char *spelling)
{
    char letter[2];
    if (!spelling)
        return 0;
    while (*spelling) {
        letter[0] = *spelling;
        letter[1] = 0;
        spelling++;
        if (letter[0] <= 96)
            letter[0] += 32;
        appendText(text, letter);
    }
    return 1;
}

const char *shortStreetNumber(const SSegmentRecord *record, int maxLength)
{
    short length;
    for (length = 0; length <= 223; length++)
        if (!record->m_name[length])
            break;
    const char *number = streetNumber(record->m_name, length);
    if (!number)
        return 0;
    if ((int)strlen(number) > maxLength)
        return 0;
    return number;
}
