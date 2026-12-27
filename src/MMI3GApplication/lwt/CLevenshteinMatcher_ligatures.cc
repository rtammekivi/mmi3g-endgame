/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
struct SLigature {
    int m_first;
    int m_second;
    int m_combined;
    int m_fourth;
};

class CLevenshteinMatcher {
public:
    void initialize() __asm__("FUN_093858d4");
    int countCharacters(const char *text, int *reason) __asm__("FUN_09385dd8");

private:
    enum { Latin = 0, OtherLatin = 2, LigatureAmount = 4 };

    unsigned getCharacterSize(const char *text) const __asm__("FUN_09385b20");
    int isSameCharacter(const char *first, unsigned firstSize, const char *second, unsigned secondSize) const
        __asm__("FUN_09385b6a");

    int m_0[2877];
    int m_ligatureAmount;
    int m_ligatures[LigatureAmount][4];
    char m_11576[2];
    char m_separator[2];
    char m_terminator[4];
    int m_11584[2];
    int m_encoding;
    int m_11596[2];
    int m_separatorReason;
    int m_terminatorReason;
};

void CLevenshteinMatcher::initialize()
{
    m_ligatureAmount = 0;
    if (m_encoding == Latin) {
        int index = 0;
        m_ligatures[index][0] = 'U';
        m_ligatures[index][1] = 'E';
        m_ligatures[index][2] = 0xdc;
        m_ligatures[index][3] = 0;
        index++;
        m_ligatures[index][0] = 'A';
        m_ligatures[index][1] = 'E';
        m_ligatures[index][2] = 0xc4;
        m_ligatures[index][3] = 0;
        index++;
        m_ligatures[index][0] = 'O';
        m_ligatures[index][1] = 'E';
        m_ligatures[index][2] = 0xd6;
        m_ligatures[index][3] = 0;
        index++;
        m_ligatures[index][0] = 'S';
        m_ligatures[index][1] = 'S';
        m_ligatures[index][2] = 0xdf;
        m_ligatures[index][3] = 0;
        m_ligatureAmount = 4;
    } else if (m_encoding == OtherLatin) {
        int index = 0;
        m_ligatures[index][0] = 'U';
        m_ligatures[index][1] = 'E';
        m_ligatures[index][2] = 0xdc;
        m_ligatures[index][3] = 0;
        index++;
        m_ligatures[index][0] = 'A';
        m_ligatures[index][1] = 'E';
        m_ligatures[index][2] = 0xc4;
        m_ligatures[index][3] = 0;
        index++;
        m_ligatures[index][0] = 'O';
        m_ligatures[index][1] = 'E';
        m_ligatures[index][2] = 0xd6;
        m_ligatures[index][3] = 0;
        index++;
        m_ligatures[index][0] = 'S';
        m_ligatures[index][1] = 'S';
        m_ligatures[index][2] = 0xdf;
        m_ligatureAmount = 4;
    } else {
        int index = 0;
        m_ligatures[index][0] = 'A';
        m_ligatures[index][1] = 'E';
        m_ligatures[index][2] = 0xc384;
        m_ligatures[index][3] = 0;
        index++;
        m_ligatures[index][0] = 'O';
        m_ligatures[index][1] = 'E';
        m_ligatures[index][2] = 0xc396;
        m_ligatures[index][3] = 0;
        index++;
        m_ligatures[index][0] = 'U';
        m_ligatures[index][1] = 'E';
        m_ligatures[index][2] = 0xc39c;
        m_ligatures[index][3] = 0;
        index++;
        m_ligatures[index][0] = 'S';
        m_ligatures[index][1] = 'S';
        m_ligatures[index][2] = 0xc39f;
        m_ligatures[index][3] = 0;
        m_ligatureAmount = 4;
    }
}

int CLevenshteinMatcher::countCharacters(const char *text, int *reason)
{
    if (!text)
        return 0;
    unsigned offset = 0;
    unsigned sepSize = getCharacterSize(m_separator);
    unsigned termSize = getCharacterSize(m_terminator);
    unsigned charSize = getCharacterSize(text);
    int count = 0;
    while (charSize && text[offset]) {
        if (!text[offset]) {
            charSize = 0;
        } else if (isSameCharacter(text + offset, charSize, m_separator, sepSize)) {
            *reason = m_separatorReason;
            charSize = 0;
        } else if (isSameCharacter(text + offset, charSize, m_terminator, termSize)) {
            *reason = m_terminatorReason;
            charSize = 0;
        } else {
            offset += charSize;
            count++;
            charSize = getCharacterSize(text + offset);
        }
    }
    return count;
}
