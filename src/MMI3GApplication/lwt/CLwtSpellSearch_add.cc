/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct SLwtSpellCharacters {
    enum { CharacterAmount = 256 };

    unsigned short m_characters[CharacterAmount + 1];
    unsigned short m_amount;

    int add(int character) __asm__("FUN_0939145c");
};

int SLwtSpellCharacters::add(int character)
{
    int isKnown = 0;
    for (unsigned short i = 0; i < m_amount; i++) {
        if (m_characters[i] == character) {
            isKnown = 1;
            break;
        }
    }
    if (!isKnown && m_amount < CharacterAmount) {
        m_characters[m_amount] = character;
        m_amount++;
    }
    return isKnown;
}
