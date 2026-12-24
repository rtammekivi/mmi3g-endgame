/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN19CLevenshteinMatcherC1Ecciiiiiiii=0x09385a38 */
#pragma interface

class CLevenshteinMatcher {
public:
    CLevenshteinMatcher(char wordSeparator, char separator, int editCost, int insertionCost, int isUtf8, int deletionCost,
        int swapCost, int umlautCost, int caseCost, int isPrefix);

private:
    enum { TextAmount = 8 };

    void initialize() __asm__("FUN_093858d4");

    int m_0[1536];
    int m_textAmount;
    int m_lengths[TextAmount];
    int m_6180[1349];
    char m_wordSeparator;
    char m_separator;
    char m_wordSeparatorText[2];
    char m_separatorText[2];
    int m_editCost;
    int m_insertionCost;
    int m_isUtf8;
    int m_deletionCost;
    int m_swapCost;
    int m_umlautCost;
    int m_caseCost;
    int m_isPrefix;
};

CLevenshteinMatcher::CLevenshteinMatcher(char wordSeparator, char separator, int editCost, int insertionCost, int isUtf8,
    int deletionCost, int swapCost, int umlautCost, int caseCost, int isPrefix)
    : m_wordSeparator(wordSeparator), m_separator(separator), m_editCost(editCost), m_insertionCost(insertionCost),
      m_isUtf8(isUtf8), m_deletionCost(deletionCost), m_swapCost(swapCost), m_umlautCost(umlautCost), m_caseCost(caseCost),
      m_isPrefix(isPrefix)
{
    m_textAmount = 0;
    for (int i = 0; i < TextAmount; i++)
        m_lengths[i] = 0;
    initialize();
    m_wordSeparatorText[0] = m_wordSeparator;
    m_wordSeparatorText[1] = 0;
    m_separatorText[0] = m_separator;
    m_separatorText[1] = 0;
}
