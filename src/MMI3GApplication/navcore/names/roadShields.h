#ifndef ROADSHIELDS_H
#define ROADSHIELDS_H

#include "wayNames.h"

enum { SHIELD_IS_MAJOR = 0, SHIELD_HAS_HEADING = 1, SHIELD_IS_SINGLE = 2 };

struct SShieldPattern {
    char m_prefix[5];
    unsigned m_hasLetter : 1;
    unsigned m_isLetterNumber : 1;
    unsigned m_isMain : 1;
    unsigned m_isDescending : 1;
    unsigned m_isRoman : 1;
    unsigned m_isMajorOnly : 1;
    unsigned m_first : 7;
    unsigned m_last : 14;
    unsigned m_table : 8;
};

struct SShieldSource {
    unsigned m_way;
    const char *m_text;
    unsigned m_flags;
};

struct SShieldList {
    SWayNames **m_names;
    unsigned m_capacity;
    unsigned m_count;
};

int readShieldNames(SShieldList *list, const SShieldSource *source, const SShieldPattern *patterns, int count)
    __asm__("FUN_08edc3f8");
void addShield(SShieldList *list, const SShieldSource *source, const SShieldPattern *pattern, const char *text, int id)
    __asm__("FUN_08edc08c");
int headingOf(const char *text) __asm__("FUN_08edbffc");
void trimHeading(char *text) __asm__("FUN_08edc06c");

static inline int isSet(unsigned flags, int bit)
{
    return flags >> bit & 1;
}

#endif
