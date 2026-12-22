/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9CHBStringC1Ej=0x08079034 _ZN9CHBStringD1Ev=0x08077774 memcpy=0x08049910 memcmp=0x0804b44c _ZN23CHBCharacterByteCompareC1Ei=0x08c79af0 */
#define CHBSTRING_IMPL
#include "CHBString.h"
#include "CHBCharacterTable.h"

extern "C" void *memcpy(void *to, const void *from, unsigned size);
extern "C" int memcmp(const void *a, const void *b, unsigned size);

CHBString &append(CHBString &string, const char *text, unsigned length) __asm__("FUN_080789ec");

CHBString decodeCharacters(const CHBCharacterTable &table, const char *text, unsigned size) __asm__("FUN_08c79a58");
int lowerBound(const CHBEncodedCharacter *entries, int count, const char *key, CHBCharacterByteCompare compare) __asm__("FUN_08c79b24");
int upperBound(const CHBEncodedCharacter *entries, int count, const char *key, CHBCharacterByteCompare compare) __asm__("FUN_08c79b98");
int encodeCharacters(const CHBEncodingTable &table, const CHBString &string, char *text, unsigned size, char fallback) __asm__("FUN_08c79c0c");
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

int CHBCharacterByteCompare::operator()(const CHBEncodedCharacter &entry, const char *key) const
{
    unsigned char a = entry.m_bytes[m_index];
    unsigned char b = *key;
    if (a < b)
        return 1;
    return a > b ? -1 : 0;
}

int lowerBound(const CHBEncodedCharacter *entries, int count, const char *key, CHBCharacterByteCompare compare)
{
    int first = 0;
    while (count > 0) {
        int half = count / 2;
        int rest = half;
        if (compare(entries[first + half], key) > 0) {
            ++rest;
            first += rest;
            count -= rest;
            rest = count;
        }
        count = rest;
    }
    return first;
}

int upperBound(const CHBEncodedCharacter *entries, int count, const char *key, CHBCharacterByteCompare compare)
{
    int first = 0;
    while (count > 0) {
        int half = count / 2;
        int rest = half;
        if (compare(entries[first + half], key) >= 0) {
            ++rest;
            first += rest;
            count -= rest;
            rest = count;
        }
        count = rest;
    }
    return first;
}

inline int isPresent(const char *text, unsigned size)
{
    return text && size;
}

inline int isInside(unsigned index, unsigned size, unsigned length)
{
    return index < size && index < length;
}

int encodeCharacters(const CHBEncodingTable &table, const CHBString &string, char *text, unsigned size, char fallback)
{
    unsigned index = 0;
    if (isPresent(text, size)) {
    unsigned length = string.length();
    const char *source = string.c_str();
    while (isInside(index, size, length)) {
        unsigned char lead = *source;
        bool converted = false;
        if ((signed char)lead >= 0) {
            text[index] = table.m_entries[lead].m_character;
            ++source;
        } else {
            if (lead <= 0xdf) {
                int first = table.m_lastSingle + 1;
                int count = table.m_lastDouble - table.m_lastSingle;
                int skipped = lowerBound(&table.m_entries[first], count, source, CHBCharacterByteCompare(0));
                first += skipped;
                count -= skipped;
                int matches = upperBound(&table.m_entries[first], count, source, CHBCharacterByteCompare(0));
                if (matches == 1) {
                    if (source[1] == table.m_entries[first].m_bytes[1]) {
                        text[index] = table.m_entries[first].m_character;
                        converted = true;
                    }
                } else if (matches > 0) {
                    skipped = lowerBound(&table.m_entries[first], matches, source + 1, CHBCharacterByteCompare(1));
                    int second = first + skipped;
                    matches -= skipped;
                    int rest = upperBound(&table.m_entries[second], matches, source + 1, CHBCharacterByteCompare(1));
                    if (rest == 1) {
                        text[index] = table.m_entries[second].m_character;
                        converted = true;
                    }
                }
                source += 2;
            } else {
                for (unsigned i = table.m_lastDouble + 1; i <= 255 && !converted; ++i) {
                    if (memcmp(source, table.m_entries[i].m_bytes, 3) == 0) {
                        text[index] = table.m_entries[i].m_character;
                        converted = true;
                    }
                }
                source += 3;
            }
            if (!converted)
                text[index] = fallback;
        }
        ++index;
    }
    if (index < size - 1)
        text[index] = 0;
    else
        text[size - 1] = 0;
    }
    return index;
}

CHBString decodeLatin(const char *text, unsigned size)
{
    return decodeCharacters(latinTable, text, size);
}

CHBString decodeWestern(const char *text, unsigned size)
{
    return decodeCharacters(westernTable, text, size);
}
