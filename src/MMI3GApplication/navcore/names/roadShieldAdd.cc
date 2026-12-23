/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: strncmp=0x0804b0cc memcpy=0x08049910 */
#include "roadShields.h"

enum { PREFIX_SIZE = 5, TEXT_SIZE = 224, NUMBER_WITH_LETTER = 2 };

extern const unsigned char s_characterTypes[] __asm__("d_098758f5");

extern "C" int strncmp(const char *first, const char *second, unsigned size);

unsigned readNumber(const char *text, int mode, int *length) __asm__("FUN_08edb5e0");
unsigned readRomanNumber(const char *text) __asm__("FUN_08edb75e");

static inline int areBoth(int first, int second)
{
    return first & second;
}

static inline int isEither(int first, int second)
{
    return first | second;
}

static inline int isClear(unsigned flags, int bit)
{
    return (flags >> bit ^ 1) & 1;
}

static inline int isNoDigit(char character)
{
    return ((unsigned)s_characterTypes[(unsigned char)character] >> 2 ^ 1) & 1;
}

static inline int isNoLetter(char character)
{
    return ((unsigned)s_characterTypes[(unsigned char)character] >> 3 ^ 1) & 1;
}

void addShield(SShieldList *list, const SShieldSource *source, const SShieldPattern *pattern, const char *text, int id)
{
    int letterLength = 0;
    int prefixLength;
    const char *number;
    unsigned heading = 0;
    unsigned value;
    if (isEither(!source, !list))
        return;
    unsigned flags = source->m_flags;
    if (pattern->m_isMajorOnly && isClear(flags, SHIELD_IS_MAJOR))
        return;
    if (isSet(flags, SHIELD_HAS_HEADING))
        heading = headingOf(text);
    int length;
    for (length = 0; length < PREFIX_SIZE; length++) {
        if (!pattern->m_prefix[length])
            break;
    }
    prefixLength = length;
    if (length) {
        if (strncmp(pattern->m_prefix, text, length))
            return;
        number = text + length;
    } else {
        number = text;
        while (*number && isNoDigit(*number)) {
            if (isNoLetter(*number))
                return;
            number++;
        }
        if (!*number)
            return;
    }
    unsigned first = pattern->m_first;
    unsigned last = pattern->m_last;
    if (pattern->m_isRoman)
        value = readRomanNumber(number);
    else
        value = readNumber(number, pattern->m_isLetterNumber ? NUMBER_WITH_LETTER : 0, &letterLength);
    if (!value)
        return;
    if (areBoth(first != 0, first > value))
        return;
    if (areBoth(last != 0, value > last))
        return;
    SWayNames *name;
    unsigned i;
    for (i = 0; i < list->m_count; i++) {
        name = list->m_names[i];
        if (name->m_first == pattern->m_table) {
            if (pattern->m_isDescending && name->m_unknown4 <= value)
                break;
            if (!pattern->m_isDescending && name->m_unknown4 >= value)
                break;
            if (isSet(flags, SHIELD_IS_SINGLE))
                return;
        }
    }
    name = list->m_names[i];
    if (i < list->m_count) {
        if (name->m_first == pattern->m_table && name->m_unknown4 == value && name->m_isMain == pattern->m_isMain
            && name->m_hasLetter == pattern->m_hasLetter && name->m_isGeneric == !length && name->m_heading == heading)
            return;
        if (isClear(flags, SHIELD_IS_SINGLE) || name->m_first != pattern->m_table) {
            for (length = list->m_capacity - 2; length >= (int)i; length--)
                *list->m_names[length + 1] = *list->m_names[length];
            if (list->m_count < list->m_capacity)
                list->m_count++;
        }
    } else {
        if (i >= list->m_capacity)
            return;
        list->m_count++;
    }
    name->m_first = pattern->m_table;
    name->m_unknown4 = value;
    name->m_isMain = pattern->m_isMain;
    name->m_hasLetter = pattern->m_hasLetter;
    name->m_isGeneric = !prefixLength;
    name->m_heading = heading;
    copyText(name->m_text, text, TEXT_SIZE);
    name->m_id = id;
    name->m_isShield = 1;
    name->m_isRoman = pattern->m_isRoman;
    name->m_numberStart = number - text;
    name->m_prefixLength = prefixLength;
    name->m_numberLength = 0;
    name->m_numberEnd = 0;
    if (letterLength) {
        name->m_numberEnd = number - text + letterLength;
        name->m_numberLength = letterLength;
    }
    trimHeading(name->m_text);
}
