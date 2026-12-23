#ifndef WAYNAMES_H
#define WAYNAMES_H

struct SWayNames {
    int m_first;
    unsigned m_unknown4 : 16;
    unsigned m_heading : 3;
    unsigned m_isMain : 1;
    unsigned m_isGeneric : 1;
    unsigned m_hasLetter : 1;
    unsigned m_unused : 2;
    char m_text[225];
    int m_id;
    char m_isShield;
    char m_prefixLength;
    char m_numberStart;
    char m_numberLength;
    char m_isRoman;
    char m_numberEnd;
};

struct SNameLanguages {
    int m_language;
    int m_count;
};

char *copyText(char *to, const char *from, int size) __asm__("FUN_08edb6a0");
char *appendText(char *to, const char *from, int size) __asm__("FUN_08edb6e4");

#endif
