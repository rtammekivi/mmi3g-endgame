/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
typedef struct SMostNamePattern {
    int m_length;
    char m_text[256];
    int m_260;
    int m_264;
    int m_268;
} SMostNamePattern;

typedef struct SMostNameSearch {
    int m_0[5];
    int m_20;
    int m_24;
    SMostNamePattern m_pattern;
    int m_300;
} SMostNameSearch;

void mostInitNameSearch(SMostNameSearch *search) __asm__("FUN_08ef289c");

static inline void initPattern(SMostNamePattern *pattern)
{
    pattern->m_length = 0;
    pattern->m_260 = 0;
    pattern->m_264 = -1;
    pattern->m_268 = 7;
}

void mostInitNameSearch(SMostNameSearch *search)
{
    search->m_0[0] = 0;
    search->m_0[1] = 0;
    search->m_0[2] = 0;
    search->m_0[3] = 0;
    search->m_0[4] = 0;
    search->m_20 = -1;
    search->m_24 = 0;
    initPattern(&search->m_pattern);
    search->m_300 = 5;
}
