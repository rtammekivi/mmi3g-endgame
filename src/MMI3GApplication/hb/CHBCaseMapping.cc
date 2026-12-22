/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9CHBStringC1Ej=0x08079034 _ZN9CHBStringD1Ev=0x08077774 */
#define CHBSTRING_IMPL
#include "CHBString.h"
#include "CHBCaseMapping.h"

void assign(CHBString &string, const unsigned short *text, unsigned length) __asm__("FUN_08077de8");
void assign(CHBString &string, const unsigned *text, unsigned length) __asm__("FUN_08077b00");

int compare(const CHBCharacterPair &entry, unsigned character) __asm__("FUN_08c7a198");
int compare(const CHBCharacterRange &entry, unsigned character) __asm__("FUN_08c7a1ae");
int compare(const CHBCharacterExpansion &entry, unsigned character) __asm__("FUN_08c7a1da");
int compare(const CHBWidePair &entry, unsigned character) __asm__("FUN_08c7a1f0");
int compare(const CHBWideRange &entry, unsigned character) __asm__("FUN_08c7a204");
int compare(const CHBWideExpansion &entry, unsigned character) __asm__("FUN_08c7a228");

int lowerBound(const CHBCharacterPair *entries, int count, const unsigned &character, int (*compare)(const CHBCharacterPair &, unsigned)) __asm__("FUN_08c7a23c");
int lowerBound(const CHBCharacterRange *entries, int count, const unsigned &character, int (*compare)(const CHBCharacterRange &, unsigned)) __asm__("FUN_08c7a2a6");
int lowerBound(const CHBCharacterExpansion *entries, int count, const unsigned &character, int (*compare)(const CHBCharacterExpansion &, unsigned)) __asm__("FUN_08c7a314");
int lowerBound(const CHBWidePair *entries, int count, const unsigned &character, int (*compare)(const CHBWidePair &, unsigned)) __asm__("FUN_08c7a380");
int lowerBound(const CHBWideRange *entries, int count, const unsigned &character, int (*compare)(const CHBWideRange &, unsigned)) __asm__("FUN_08c7a3ec");
int lowerBound(const CHBWideExpansion *entries, int count, const unsigned &character, int (*compare)(const CHBWideExpansion &, unsigned)) __asm__("FUN_08c7a45a");

void convertCase(CHBString &string, const CHBCaseMapping &mapping) __asm__("FUN_08c7a4c8");

int compare(const CHBCharacterPair &entry, unsigned character)
{
    return character - entry.m_from;
}

int compare(const CHBCharacterRange &entry, unsigned character)
{
    int order = 0;
    if (character < entry.m_first)
        order = -1;
    else if (character >= entry.m_first + entry.m_count)
        order = 1;
    return order;
}

int compare(const CHBCharacterExpansion &entry, unsigned character)
{
    return character - entry.m_from;
}

int compare(const CHBWidePair &entry, unsigned character)
{
    return character - entry.m_from;
}

int compare(const CHBWideRange &entry, unsigned character)
{
    int order = 0;
    if (character < entry.m_first)
        order = -1;
    else if (character >= entry.m_first + entry.m_count)
        order = 1;
    return order;
}

int compare(const CHBWideExpansion &entry, unsigned character)
{
    return character - entry.m_from;
}

template <class T> inline int findLowerBound(const T *entries, int count, const unsigned &character, int (*compare)(const T &, unsigned))
{
    int first = 0;
    while (count > 0) {
        int half = count / 2;
        int rest = half;
        if (compare(entries[first + half], character) > 0) {
            ++rest;
            first += rest;
            count -= rest;
            rest = count;
        }
        count = rest;
    }
    return first;
}

int lowerBound(const CHBCharacterPair *entries, int count, const unsigned &character, int (*compare)(const CHBCharacterPair &, unsigned))
{
    return findLowerBound(entries, count, character, compare);
}

int lowerBound(const CHBCharacterRange *entries, int count, const unsigned &character, int (*compare)(const CHBCharacterRange &, unsigned))
{
    return findLowerBound(entries, count, character, compare);
}

int lowerBound(const CHBCharacterExpansion *entries, int count, const unsigned &character, int (*compare)(const CHBCharacterExpansion &, unsigned))
{
    return findLowerBound(entries, count, character, compare);
}

int lowerBound(const CHBWidePair *entries, int count, const unsigned &character, int (*compare)(const CHBWidePair &, unsigned))
{
    return findLowerBound(entries, count, character, compare);
}

int lowerBound(const CHBWideRange *entries, int count, const unsigned &character, int (*compare)(const CHBWideRange &, unsigned))
{
    return findLowerBound(entries, count, character, compare);
}

int lowerBound(const CHBWideExpansion *entries, int count, const unsigned &character, int (*compare)(const CHBWideExpansion &, unsigned))
{
    return findLowerBound(entries, count, character, compare);
}

void convertCase(CHBString &string, const CHBCaseMapping &mapping)
{
    int i = string.length();
    CHBString replacement(6u);
    while (--i != -1) {
        unsigned character = string.at(i);
        CHBStringIterator at = string.begin();
        at.advance(at, i);
        bool replaced = false;
        if (character <= 0xffff) {
            if (mapping.m_pairs.m_entries) {
                int index = lowerBound(mapping.m_pairs.m_entries, mapping.m_pairs.m_count, character, compare);
                if (index >= 0 && index < mapping.m_pairs.m_count) {
                    if (mapping.m_pairs.m_entries[index].m_from == character) {
                        assign(replacement, &mapping.m_pairs.m_entries[index].m_to, 1);
                        string.replace(at, 1, replacement);
                        replaced = true;
                    }
                }
            }
            if (mapping.m_ranges.m_entries && !replaced) {
                int index = lowerBound(mapping.m_ranges.m_entries, mapping.m_ranges.m_count, character, compare);
                if (index >= 0 && index < mapping.m_ranges.m_count) {
                    if (mapping.m_ranges.m_entries[index].m_first <= character && mapping.m_ranges.m_entries[index].m_first + mapping.m_ranges.m_entries[index].m_count > character) {
                        unsigned short converted = character - mapping.m_ranges.m_entries[index].m_first + mapping.m_ranges.m_entries[index].m_offset;
                        assign(replacement, &converted, 1);
                        string.replace(at, 1, replacement);
                        replaced = true;
                    }
                }
            }
            if (mapping.m_expansions.m_entries && !replaced) {
                int index = lowerBound(mapping.m_expansions.m_entries, mapping.m_expansions.m_count, character, compare);
                if (index >= 0 && index < mapping.m_expansions.m_count) {
                    if (mapping.m_expansions.m_entries[index].m_from == character) {
                        replacement.reserve(mapping.m_expansions.m_entries[index].m_length * 3);
                        assign(replacement, mapping.m_expansions.m_entries[index].m_text, mapping.m_expansions.m_entries[index].m_length);
                        string.replace(at, 1, replacement);
                    }
                }
            }
        } else {
            if (mapping.m_widePairs.m_entries) {
                int index = lowerBound(mapping.m_widePairs.m_entries, mapping.m_widePairs.m_count, character, compare);
                if (index >= 0 && index < mapping.m_widePairs.m_count) {
                    if (mapping.m_widePairs.m_entries[index].m_from == character) {
                        assign(replacement, &mapping.m_widePairs.m_entries[index].m_to, 1);
                        string.replace(at, 1, replacement);
                        replaced = true;
                    }
                }
            }
            if (mapping.m_wideRanges.m_entries && !replaced) {
                int index = lowerBound(mapping.m_wideRanges.m_entries, mapping.m_wideRanges.m_count, character, compare);
                if (index >= 0 && index < mapping.m_wideRanges.m_count) {
                    if (mapping.m_wideRanges.m_entries[index].m_first <= character && mapping.m_wideRanges.m_entries[index].m_first + mapping.m_wideRanges.m_entries[index].m_count > character) {
                        unsigned converted = mapping.m_wideRanges.m_entries[index].m_offset + (character - mapping.m_wideRanges.m_entries[index].m_first);
                        assign(replacement, &converted, 1);
                        string.replace(at, 1, replacement);
                        replaced = true;
                    }
                }
            }
            if (mapping.m_wideExpansions.m_entries && !replaced) {
                int index = lowerBound(mapping.m_wideExpansions.m_entries, mapping.m_wideExpansions.m_count, character, compare);
                if (index >= 0 && index < mapping.m_wideExpansions.m_count) {
                    if (mapping.m_wideExpansions.m_entries[index].m_from == character) {
                        replacement.reserve(mapping.m_wideExpansions.m_entries[index].m_length * 6);
                        assign(replacement, mapping.m_wideExpansions.m_entries[index].m_text, mapping.m_wideExpansions.m_entries[index].m_length);
                        string.replace(at, 1, replacement);
                    }
                }
            }
        }
    }
}
