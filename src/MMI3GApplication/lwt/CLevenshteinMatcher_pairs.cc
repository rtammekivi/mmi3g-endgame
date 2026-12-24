/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */

struct SCharacterPair {
    unsigned m_first;
    unsigned m_second;
    unsigned m_third;
    unsigned m_fourth;
};

class CLevenshteinMatcher {
public:
    int isPair(const unsigned char *text, unsigned size, unsigned nextSize, const unsigned char *other, unsigned otherSize,
               unsigned otherNextSize) const __asm__("FUN_09385c40");

private:
    enum { PairAmount = 5 };

    enum { AeUmlaut = 0x4145c4, OeUmlaut = 0x4f45d6, UeUmlaut = 0x5545dc, SharpS = 0x5353df };

    unsigned getCharacter(const unsigned char *text, unsigned size) const __asm__("FUN_09385be4");

    int m_0[2877];
    unsigned m_pairAmount;
    SCharacterPair m_pairs[PairAmount];
    int m_isLatin;
};

int CLevenshteinMatcher::isPair(const unsigned char *text, unsigned size, unsigned nextSize, const unsigned char *other,
                                unsigned otherSize, unsigned otherNextSize) const
{
    int isMissing = text == 0 || other == 0;
    if (isMissing)
        return 0;
    if (m_isLatin) {
        unsigned first = text[0] << 16 | text[1] << 8 | other[0];
        unsigned second = other[0] << 16 | other[1] << 8 | text[0];
        return first == AeUmlaut || first == OeUmlaut || first == UeUmlaut || first == SharpS || second == AeUmlaut
            || second == OeUmlaut || second == UeUmlaut || second == SharpS;

    } else {
        int isUsable = size && otherSize;
        if (!isUsable)
            return 0;
        unsigned characters[4];
        characters[0] = getCharacter(text, size);
        characters[1] = getCharacter(text + size, nextSize);
        characters[2] = getCharacter(other, otherSize);
        characters[3] = getCharacter(other + otherSize, otherNextSize);
        for (unsigned i = 0; i < m_pairAmount; i++) {
            if (characters[0] == m_pairs[i].m_first && (!m_pairs[i].m_second || characters[1] == m_pairs[i].m_second)
                && (!m_pairs[i].m_third || characters[2] == m_pairs[i].m_third)
                && (!m_pairs[i].m_fourth || characters[3] == m_pairs[i].m_fourth))
                return 1;
            if (characters[2] == m_pairs[i].m_first && (!m_pairs[i].m_second || characters[3] == m_pairs[i].m_second)
                && (!m_pairs[i].m_third || characters[0] == m_pairs[i].m_third)
                && (!m_pairs[i].m_fourth || characters[1] == m_pairs[i].m_fourth))
                return 1;
        }
    }
    return 0;
}
