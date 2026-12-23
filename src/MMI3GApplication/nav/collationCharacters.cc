/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "CCollationTables.h"

enum { InvalidCharacter = -1 };

struct CCharacterFlags {
    unsigned char m_value;

    int isNotLower() const { return (m_value >> 1 ^ 1) & 1; }
};

char convertCharacter(void *converter, int character) __asm__("FUN_08e7ff7a");
int decodeCharacter(int character) __asm__("FUN_08e7e660");
int decodeCharacters(const char *text, int *size) __asm__("FUN_08e7e670");

int convertText(void *converter, const char *source, char *target, int size) __asm__("FUN_08e80078");
int decodeFirst(void *converter, const unsigned char *text, int *isValid) __asm__("FUN_08e8012c");
int decodeText(void *converter, const char *text, int *size, int *isValid) __asm__("FUN_08e80168");
int toUpperCharacter(int character) __asm__("FUN_08e803d8");
int toLowerCharacter(int character) __asm__("FUN_08e80450");

static inline int isNull(const void *pointer) { return pointer == 0; }

int convertText(void *converter, const char *source, char *target, int size)
{
    if ((isNull(source) | isNull(target)) || size <= 0)
        return 0;
    char *start = target;
    size--;
    while (size > 0 && *source) {
        char *position = target++;
        *position = convertCharacter(converter, *source++);
        size--;
    }
    *target++ = 0;
    return *source ? start - target : target - start;
}

int decodeFirst(void *, const unsigned char *text, int *isValid)
{
    if (!text) {
        if (isValid)
            *isValid = 0;
        return 0;
    }
    int character = decodeCharacter(*text);
    if (isValid)
        *isValid = character != InvalidCharacter;
    return character;
}

int decodeText(void *, const char *text, int *size, int *isValid)
{
    int character = decodeCharacters(text, size);
    if (isValid)
        *isValid = character != InvalidCharacter;
    return character;
}

int toUpperCharacter(int character)
{
    CCollationTables *tables = getCollationTablePool()->getOpenTables(CCollationTablePool::CurrentSlot);
    if (!tables)
        return character;
    const CCharacterFlags *flags = (const CCharacterFlags *)tables->find(CCollationTables::TableFlags, character);
    if (!flags)
        return character;
    if (flags->isNotLower())
        return character;
    const unsigned *entry = (const unsigned *)tables->find(CCollationTables::TableOtherCases, character);
    if (!entry)
        return character;
    return swapCollationLong(*entry);
}

int toLowerCharacter(int character)
{
    CCollationTables *tables = getCollationTablePool()->getOpenTables(CCollationTablePool::CurrentSlot);
    if (!tables)
        return character;
    const CCharacterFlags *flags = (const CCharacterFlags *)tables->find(CCollationTables::TableFlags, character);
    if (!flags)
        return character;
    if (~flags->m_value & 1)
        return character;
    const unsigned *entry = (const unsigned *)tables->find(CCollationTables::TableOtherCases, character);
    if (!entry)
        return character;
    return swapCollationLong(*entry);
}
