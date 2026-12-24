#ifndef CLEVENSHTEINMATCHER_H
#define CLEVENSHTEINMATCHER_H

#pragma interface

class CLevenshteinMatcher {
public:
    CLevenshteinMatcher(char wordSeparator, char separator, int editCost, int insertionCost, int isUtf8, int deletionCost, int swapCost, int umlautCost, int caseCost, int isPrefix);
    ~CLevenshteinMatcher();
    void reset() __asm__("FUN_09385ac6");
    unsigned getDistance(const char *name, const char *text, const char *nextText, int index, unsigned maximum) __asm__("FUN_09385f20");

    int isSameCharacter(const char *first, unsigned firstSize, const char *second, unsigned secondSize) const __asm__("FUN_09385b6a");
    unsigned getCharacterSize(const char *text) const __asm__("FUN_09385b20");
    unsigned getCharacter(const char *text, unsigned size) const __asm__("FUN_09385be4");

    int countCharacters(const char *text, int *reason) __asm__("FUN_09385dd8");
    int isPair(const char *text, unsigned size, unsigned nextSize, const char *other, unsigned otherSize, unsigned otherNextSize) const __asm__("FUN_09385c40");

    enum { TextAmount = 8, TextSize = 256, PairAmount = 4, NoPrefix = 0xffff };

    unsigned char m_rows[TextAmount][2][TextSize];
    unsigned char m_columns[TextAmount][TextSize];
    int m_6144;
    int m_lengths[TextAmount];
    char m_6180[TextAmount];
    char m_texts[TextAmount][TextSize];
    int m_8236[TextAmount];
    int m_8268[TextAmount];
    int m_8300[802];
    unsigned m_pairAmount;
    unsigned m_pairs[PairAmount][4];
    char m_isExact;
    char m_separator;
    char m_wordSeparatorText[2];
    char m_separatorText[2];
    unsigned m_insertionCost;
    int m_hasPairs;
    int m_isUtf8;
    unsigned m_gapCost;
    unsigned m_replaceCost;
    int m_11604;
    int m_separatorReason;
    int m_isPrefix;
};

#endif
