/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
#include "CLevenshteinMatcher.h"

void CLevenshteinMatcher::reset()
{
    for (int i = 0; i < TextAmount; i++) {
        m_texts[i][0] = 0;
        m_8236[i] = 0;
        m_8268[i] = 0;
        m_6180[i] = 0;
        m_lengths[i] = 0;
    }
}

unsigned CLevenshteinMatcher::getCharacterSize(const char *text) const
{
    if (!m_isUtf8)
        return text != 0;
    signed char lead;
    if (!text || (lead = *text) == 0)
        return 0;
    if (lead >= 0)
        return 1;
    unsigned size = 0;
    do {
        lead <<= 1;
        size++;
    } while ((lead & 0xc0) == 0x80);
    return size;
}

static inline int isInside(unsigned index, unsigned firstSize, unsigned secondSize)
{
    return index < secondSize && index < firstSize;
}

int CLevenshteinMatcher::isSameCharacter(const char *first, unsigned firstSize, const char *second, unsigned secondSize) const
{
    if (!m_isUtf8) {
        int isEqual = 0;
        int isGiven = first && second;
        if (isGiven) {
            if (*first == *second)
                isEqual = 1;
        }
        return isEqual;
    }
    int isSame = 0;
    {
        int isGiven = first && second;
        if (isGiven) {
            if (firstSize == secondSize) {
                isSame = 1;
                for (unsigned i = 0; isSame && isInside(i, secondSize, firstSize); i++) {
                    if (first[i] != second[i])
                        isSame = 0;
                }
            }
        }
    }
    return isSame;
}

unsigned CLevenshteinMatcher::getCharacter(const char *text, unsigned size) const
{
    unsigned character = 0;
    int index = 0;
    if (text) {
        switch (size) {
        case 4:
            character = text[index++] << 24;
        case 3:
            character += (unsigned char)text[index++] << 16;
        case 2:
            character += text[index++] << 8 & 0xff00;
        case 1:
            character += (unsigned char)text[index];
        }
    }
    return character;
}
