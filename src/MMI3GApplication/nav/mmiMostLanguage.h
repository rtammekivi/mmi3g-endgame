#ifndef MMIMOSTLANGUAGE_H
#define MMIMOSTLANGUAGE_H

#include "mmiMostOrder.h"

typedef struct SMostLanguage {
    int m_id;
    const char *m_name;
    char m_code[4];
    const char *m_country;
    unsigned short m_countryCode;
} SMostLanguage;

typedef struct SMostSpokenLanguage {
    char m_high;
    char m_low;
    short m_country;
} SMostSpokenLanguage;

int mostFindLanguage(int high, int low, int country) __asm__("FUN_08ef9e10");
int mostFindLanguageCode(const char *code) __asm__("FUN_08ef9e80");
const SMostLanguage *mostGetLanguage(int index) __asm__("FUN_08ef9eec");

#endif
