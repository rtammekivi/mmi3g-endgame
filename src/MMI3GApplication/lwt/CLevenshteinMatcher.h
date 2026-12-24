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

    enum { TextAmount = 8, TextSize = 256 };

    int m_0[1537];
    int m_lengths[TextAmount];
    char m_6180[TextAmount];
    char m_texts[TextAmount][TextSize];
    int m_8236[TextAmount];
    int m_8268[TextAmount];
    int m_8300[819];
    char m_isExact;
    char m_separator;
    unsigned m_editCost;
    unsigned m_insertionCost;
    int m_11588;
    int m_isUtf8;
    int m_11596[4];
    int m_isPrefix;
};

#endif
