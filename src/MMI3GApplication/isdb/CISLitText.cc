/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: __sdivsi3_i4=0x08048e3c _ZN11CHeapObjectC2EhP22CHeapObjectBasePointer=0x080b6a3c _ZN11CHeapObjectD2Ev=0x080b6b00 _ZN18CHeapObjectPointerC2ERKS_=0x08cc4888 _ZN18CHeapObjectPointerC1ERKS_=0x08cc4888 _ZN18CHeapObjectPointerC2EP11CHeapObject=0x08cc48a0 _ZN18CHeapObjectPointerC2ER22CHeapObjectBasePointer=0x08cc48b4 _ZN18CHeapObjectPointerC2ER22CHeapObjectBasePointerP17CHeapObjectLoaderP13CHeapJobQueuei=0x08cc48cc _ZN18CHeapObjectPointerD2Ev=0x08cc48ec _ZN18CHeapObjectPointerD1Ev=0x08cc4900 _ZN11CDataBufferC1Ei=0x0924b5dc _ZN11CDataBufferD1Ev=0x0924b5ec _ZN14CBlockIteratorC1EPKvj=0x080b625e _ZN22CHeapObjectBasePointerC1Ev=0x080b8be0 _ZN22CHeapObjectBasePointerD1Ev=0x080b8bec _ZN17CGdbRefTableEntryC1Ev=0x08cb7080 _ZN17CGdbRefTableEntryD1Ev=0x08cb709c memset=0x0804b7cc memcpy=0x08049910 sprintf=0x0804bf58 strcpy=0x08048cd0 _ZN9CHeapLockC1ER6CMutex=0x080b8bb8 _ZN9CHeapLockD1Ev=0x080b8b88 strlen=0x0804cc08 strcat=0x0804a8ec */
#include "CISLitText.h"

extern "C" unsigned strlen(const char *text);
extern "C" char *strcat(char *target, const char *source);

extern const char s_unknownDirection[] __asm__("s_09827ad8");
extern const char s_noDirection[] __asm__("s_09827adc");
extern const char s_north[] __asm__("s_09827ae0");
extern const char s_south[] __asm__("s_09827ae4");
extern const char s_east[] __asm__("s_09827ae8");
extern const char s_west[] __asm__("s_09827aec");
extern const char s_northEast[] __asm__("s_09827af0");
extern const char s_southEast[] __asm__("s_09827af4");
extern const char s_northWest[] __asm__("s_09827af8");
extern const char s_southWest[] __asm__("s_09827afc");

static inline int isNull(const void *pointer) { return pointer == 0; }
static inline int isEqual(const CISLitLocation &first, const CISLitLocation &second)
{
    if (first.m_block != second.m_block)
        return 0;
    int index = first.m_index;
    return second.m_index == index;
}
static inline int isEmpty(int size) { return size <= 0; }
static inline int isPositive(int size) { return size > 0; }
static inline int isCharacter(char character) { return character != 0; }

int CISLitColumns::getLastUsed(int amount) const
{
    int index = amount > ColumnAmount ? ColumnAmount : amount;
    index--;
    while (index > 0 && !m_columns[index].m_text[0])
        index--;
    return index;
}

const char *getLitDirectionName(unsigned direction)
{
    switch (direction) {
    case 0:
        return s_noDirection;
    case 1:
        return s_north;
    case 2:
        return s_south;
    case 3:
        return s_east;
    case 4:
        return s_west;
    case 5:
        return s_northEast;
    case 6:
        return s_southEast;
    case 7:
        return s_northWest;
    case 8:
        return s_southWest;
    default:
        return s_unknownDirection;
    }
}

int CISLitRange::extend(int start, int length)
{
    if (start <= m_start) {
        int end = start + length;
        if (end >= m_start + m_length) {
            m_start = start;
            m_length = length;
            return 1;
        }
        if (end >= m_start) {
            m_length = m_start - start + m_length;
            m_start = start;
            return 1;
        }
        return 0;
    }
    int end = m_start + m_length;
    if (start > end)
        return 0;
    if (start + length > end)
        m_length = start + length - m_start;
    return 1;
}

int compareLitText(const char *first, const char *second)
{
    if (!first)
        first = s_emptyLitText;
    if (!second)
        second = s_emptyLitText;
    char character;
    do {
        character = *first++;
        int difference = (unsigned char)character - (unsigned char)*second++;
        if (difference)
            return difference;
    } while (character);
    return 0;
}

int compareLitText(const char *first, const char *second, int size)
{
    if (!first)
        first = s_emptyLitText;
    if (!second)
        second = s_emptyLitText;
    for (; size > 0; size--) {
        char character = *first++;
        int difference = (unsigned char)character - (unsigned char)*second++;
        if (difference)
            return difference;
        if (!character)
            return 0;
    }
    return 0;
}

int compareLitTextUntil(const char *first, const char *second, char terminator)
{
    if (!first)
        first = s_emptyLitText;
    if (!second)
        second = s_emptyLitText;
    char character;
    do {
        character = *first++;
        char other = *second++;
        if (character == terminator)
            character = 0;
        if (other == terminator)
            other = 0;
        int difference = (unsigned char)character - (unsigned char)other;
        if (difference)
            return difference;
    } while (character);
    return 0;
}

int copyLitText(char *target, const char *source, int size)
{
    if (isNull(target) | isEmpty(size))
        return 0;
    int length = 0;
    size--;
    if (source) {
        while (isCharacter(*source) & isPositive(size)) {
            *target++ = *source++;
            size--;
            length++;
        }
    }
    *target = 0;
    return length;
}

int containsLitCharacter(const char *text, int character)
{
    if (text) {
        while (*text && *text != character)
            text++;
    }
    return text && *text == character;
}

int isLitTextAttribute(unsigned type)
{
    switch (type) {
    case 2:
    case 3:
    case 4:
    case 13:
    case 14:
    case 15:
    case 17:
    case 19:
    case 20:
    case 22:
    case 23:
    case 24:
    case 25:
        return 1;
    default:
        if (type - 600 > 199)
            return 0;
        return 1;
    }
}

int isLitSearchAttribute(unsigned type)
{
    switch (type) {
    case 2:
    case 3:
    case 13:
    case 14:
    case 19:
    case 20:
    case 24:
    case 25:
        return 1;
    default:
        return 0;
    }
}

int containsLitLocation(const CISLitLocation *location, const CISLitLocation *locations, int amount)
{
    if (locations) {
        for (int index = 0; index < amount; index++) {
            if (isEqual(locations[index], *location))
                return 1;
        }
    }
    return 0;
}

int appendLitText(char *target, const char *source)
{
    if (isNull(target) | isNull(source))
        return 0;
    if (strlen(target) + strlen(source) > 119)
        return 0;
    strcat(target, source);
    return 1;
}
