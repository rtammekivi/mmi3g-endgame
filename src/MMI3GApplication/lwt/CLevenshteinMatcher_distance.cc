/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "CLevenshteinMatcher.h"

const unsigned &smallest(const unsigned &first, const unsigned &second) __asm__("FUN_09385ecc");
const unsigned &smallest(const unsigned &first, const unsigned &second, const unsigned &third, const unsigned &fourth) __asm__("FUN_09385ee8");

static inline int isInside(unsigned size, unsigned offset)
{
    return size && offset < 255;
}

enum { AeUmlaut = 0x4145c4, OeUmlaut = 0x4f45d6, UeUmlaut = 0x5545dc, SharpS = 0x5353df };

unsigned CLevenshteinMatcher::getDistance(const char *name, const char *text, const char *nextText, int index, unsigned maximum)
{
    char column[TextSize];
    int reason = 0;
    unsigned pairs;
    unsigned nameLength = 0;
    unsigned textLength = 0;
    unsigned prefixLength = 0;
    unsigned prefixPairs = 0;
    unsigned i;
    unsigned j;
    unsigned cost;
    if ((unsigned)index >= TextAmount)
        return ~0u;
    int isMissing = name == 0 || text == 0;
    if (isMissing)
        return 255;
    if (name) {
        if (m_8236[index]) {
            nameLength = m_8236[index];
            reason = m_8268[index];
        } else {
            nameLength = m_8236[index] = countCharacters(name, &reason);
            m_8268[index] = reason;
        }
    }
    int previous = m_lengths[index];
    m_lengths[index] = 0;
    if (text) {
        int isDone = 0;
        unsigned offset = 0;
        unsigned wordSeparatorSize = getCharacterSize(m_wordSeparatorText);
        unsigned separatorSize = getCharacterSize(m_separatorText);
        unsigned size = getCharacterSize(text);
        unsigned nextOffset = 0;
        unsigned lastOffset = 0;
        while (isInside(size, offset) && text[offset]
            && !isSameCharacter(text + offset, size, m_wordSeparatorText, wordSeparatorSize)
            && !isSameCharacter(text + offset, size, m_separatorText, separatorSize)) {
            if (!isDone) {
                if (nextText) {
                    unsigned nextSize = getCharacterSize(nextText + nextOffset);
                    if (isSameCharacter(text + offset, size, nextText + nextOffset, nextSize)) {
                        m_lengths[index]++;
                        lastOffset = nextOffset;
                        nextOffset += nextSize;
                    } else {
                        isDone = 1;
                    }
                }
            }
            offset += size;
            textLength++;
            size = getCharacterSize(text + offset);
        }
        if (offset < 255 && text[offset]) {
            if (isSameCharacter(text + offset, size, m_wordSeparatorText, wordSeparatorSize))
                reason = m_separatorReason;
            else if (isSameCharacter(text + offset, size, m_separatorText, separatorSize))
                reason = m_separatorReason;
        }
        if (nextText) {
            unsigned lastSize = getCharacterSize(nextText + lastOffset);
            unsigned nextSize = getCharacterSize(nextText + nextOffset);
            unsigned last = getCharacter(nextText + lastOffset, lastSize);
            unsigned next = getCharacter(nextText + nextOffset, nextSize);
            for (i = 0; i < m_pairAmount; i++) {
                if ((last == m_pairs[i][0] && (next == m_pairs[i][1] || !m_pairs[i][1]))
                    || (last == m_pairs[i][2] && (next == m_pairs[i][3] || !m_pairs[i][3]))) {
                    m_lengths[index]--;
                    i = m_pairAmount;
                }
            }
        }
    }
    int isCompared = textLength && nameLength;
    if (isCompared && m_isPrefix) {
        if (!isSameCharacter(name, getCharacterSize(name), text, getCharacterSize(text))) {
            if (m_hasPairs) {
                unsigned nameSize = getCharacterSize(name);
                unsigned textSize = getCharacterSize(text);
                unsigned nameNextSize = getCharacterSize(name + nameSize);
                unsigned textNextSize = getCharacterSize(text + textSize);
                if (isPair(name, nameSize, nameNextSize, text, textSize, textNextSize))
                    reason += m_isPrefix;
            } else {
                reason += m_isPrefix;
            }
        }
    }
    int isUnused = m_lengths[index] < previous || nextText == 0;
    if (isUnused)
        m_lengths[index] = 0;
    if (m_insertionCost != NoPrefix && textLength > nameLength + m_insertionCost)
        prefixLength = nameLength + m_insertionCost;
    m_rows[index][0][0] = 0;
    unsigned last = 0;
    for (j = 1; j <= textLength; j++)
        last = m_rows[index][0][j] = smallest(last + m_gapCost, 255);
    if (previous == 0) {
        m_6180[index] = 0;
        m_columns[index][0] = 0;
        unsigned last = 0;
        for (i = 1; i <= nameLength; i++)
            last = m_columns[index][i] = smallest(last + m_gapCost, 255);
    }
    if (previous == textLength)
        return m_columns[index][nameLength] + reason;
    if (textLength <= nameLength ? m_gapCost * (nameLength - textLength) >= maximum : maximum == 0) {
        if (m_lengths[index] > previous)
            m_lengths[index] = previous;
        return maximum;
    }
    if (previous < 0)
        previous = 0;
    column[0] = m_rows[index][0][m_lengths[index]];
    pairs = (unsigned char)m_6180[index];
    unsigned row = 1;
    unsigned lastRow = 0;
    if (m_isUtf8 == 1) {
        unsigned nameOffset = 0;
        unsigned textOffset = 0;
        unsigned textStep = 0;
        unsigned nameNextSize = getCharacterSize(name);
        unsigned textNextSize = getCharacterSize(text);
        for (i = 0; i < previous; i++)
            textOffset += getCharacterSize(text + textOffset);
        unsigned startOffset = textOffset;
        for (i = 1; i <= nameLength; i++) {
            m_rows[index][row][previous] = m_columns[index][i];
            unsigned nameSize = nameNextSize;
            const char *character = name + nameOffset;
            nameNextSize = getCharacterSize(character + nameSize);
            for (j = previous + 1; j <= textLength; j++) {
                textOffset += textStep;
                textStep = textNextSize;
                textNextSize = getCharacterSize(text + textOffset + textStep);
                if (isSameCharacter(character, nameSize, text + textOffset, textStep)) {
                    cost = 0;
                } else if (m_hasPairs && isPair(character, nameSize, nameNextSize, text + textOffset, textStep, textNextSize)) {
                    cost = 0;
                    pairs++;
                    if (j < prefixLength)
                        prefixPairs++;
                    if (j < m_lengths[index])
                        m_6180[index]++;
                } else {
                    cost = m_replaceCost;
                }
                m_rows[index][row][j] = smallest(m_rows[index][lastRow][j - 1] + cost, m_rows[index][lastRow][j] + m_gapCost,
                    m_rows[index][row][j - 1] + m_gapCost, 255);
                if (j == m_lengths[index])
                    column[i] = m_rows[index][row][j];
            }
            lastRow = row;
            row ^= 1;
            nameOffset += nameSize;
            textOffset = startOffset;
            textStep = 0;
            textNextSize = getCharacterSize(text + textOffset);
        }
    } else {
        for (i = 1; i <= nameLength; i++) {
            m_rows[index][row][previous] = m_columns[index][i];
            for (j = previous + 1; j <= textLength; j++) {
                if (name[i - 1] == text[j - 1]) {
                    cost = 0;
                } else if (m_hasPairs) {
                    unsigned first = (unsigned char)name[i - 1] << 16 | (unsigned char)name[i] << 8 | (unsigned char)text[j - 1];
                    unsigned second = (unsigned char)text[j - 1] << 16 | (unsigned char)text[j] << 8 | (unsigned char)name[i - 1];
                    if ((first == AeUmlaut || first == OeUmlaut || first == UeUmlaut || first == SharpS || second == AeUmlaut
                            || second == OeUmlaut || second == UeUmlaut || second == SharpS)
                        != 0) {
                        cost = 0;
                        pairs++;
                        if (j < prefixLength)
                            prefixPairs++;
                        if (j < m_lengths[index])
                            m_6180[index]++;
                    } else {
                        cost = m_replaceCost;
                    }
                } else {
                    cost = m_replaceCost;
                }
                m_rows[index][row][j] = smallest(m_rows[index][lastRow][j - 1] + cost, m_rows[index][lastRow][j] + m_gapCost,
                    m_rows[index][row][j - 1] + m_gapCost, 255);
                if (j == m_lengths[index])
                    column[i] = m_rows[index][row][j];
            }
            lastRow = row;
            row ^= 1;
        }
    }
    if (m_lengths[index] > previous) {
        for (i = 0; i <= nameLength; i++)
            m_columns[index][i] = column[i];
    } else {
        m_6180[index] = 0;
    }
    unsigned distance = m_rows[index][lastRow][textLength];
    int isReducible = distance < 255 && pairs;
    if (isReducible) {
        if (pairs * m_gapCost <= distance)
            distance -= pairs * m_gapCost;
    }
    distance += reason;
    if (prefixLength) {
        unsigned prefixDistance = m_rows[index][lastRow][prefixLength] + m_insertionCost * m_gapCost;
        int isPrefixReducible = prefixDistance < 255 && prefixPairs;
        if (isPrefixReducible) {
            if (prefixPairs * m_gapCost <= prefixDistance)
                prefixDistance -= prefixPairs * m_gapCost;
        }
        if (prefixDistance < distance)
            distance = prefixDistance;
    }
    return distance > 255 ? 255 : distance;
}
