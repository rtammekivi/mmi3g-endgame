/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9CHBStringC1Ej=0x08079034 _ZN9CHBStringD1Ev=0x08077774 memcpy=0x08049910 memcmp=0x0804b44c */
#define CHBSTRING_IMPL
#include "CHBString.h"
#include "CHBCharacterTable.h"

extern "C" void *memcpy(void *to, const void *from, unsigned size);
extern "C" int memcmp(const void *a, const void *b, unsigned size);

CHBString &append(CHBString &string, const char *text, unsigned length) __asm__("FUN_080789ec");

CHBString decodeCharacters(const CHBCharacterTable &table, const char *text, unsigned size) __asm__("FUN_08c79a58");
int lowerBound(const char (*bytes)[4], int count, const char *key, CHBCharacterByteCompare compare) __asm__("FUN_08c79b24");
int upperBound(const char (*bytes)[4], int count, const char *key, CHBCharacterByteCompare compare) __asm__("FUN_08c79b98");
CHBString decodeLatin(const char *text, unsigned size) __asm__("FUN_08c7ac40");
CHBString decodeWestern(const char *text, unsigned size) __asm__("FUN_08c7ac6c");

extern const CHBCharacterTable latinTable __asm__("d_09a587d2");
extern const CHBCharacterTable westernTable __asm__("d_09a58bd2");

CHBString decodeCharacters(const CHBCharacterTable &table, const char *text, unsigned size)
{
    unsigned length = 0;
    for (unsigned i = 0; i < size; ++i) {
        CHBCharacterEntry entry = table.m_entries[(unsigned char)text[i]];
        length += entry.m_length;
    }
    CHBString string(length);
    for (unsigned i = 0; i < size; ++i) {
        CHBCharacterEntry entry = table.m_entries[(unsigned char)text[i]];
        append(string, entry.m_bytes, entry.m_length);
    }
    return string;
}

int CHBCharacterByteCompare::operator()(const char *bytes, const char *key) const
{
    unsigned char a = bytes[m_index];
    unsigned char b = *key;
    if (a < b)
        return 1;
    return a > b ? -1 : 0;
}

int lowerBound(const char (*bytes)[4], int count, const char *key, CHBCharacterByteCompare compare)
{
    int first = 0;
    while (count > 0) {
        int half = count / 2;
        int rest = half;
        if (compare(bytes[first + half], key) > 0) {
            ++rest;
            first += rest;
            count -= rest;
            rest = count;
        }
        count = rest;
    }
    return first;
}

int upperBound(const char (*bytes)[4], int count, const char *key, CHBCharacterByteCompare compare)
{
    int first = 0;
    while (count > 0) {
        int half = count / 2;
        int rest = half;
        if (compare(bytes[first + half], key) >= 0) {
            ++rest;
            first += rest;
            count -= rest;
            rest = count;
        }
        count = rest;
    }
    return first;
}

CHBString decodeLatin(const char *text, unsigned size)
{
    return decodeCharacters(latinTable, text, size);
}

CHBString decodeWestern(const char *text, unsigned size)
{
    return decodeCharacters(westernTable, text, size);
}
