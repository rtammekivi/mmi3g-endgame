#ifndef CGDBNAMELANGUAGE_H
#define CGDBNAMELANGUAGE_H

#pragma interface

enum { LanguageMark = 31, NameEnd = '~' };

struct SGdbNameOptions {
    int isAccentKept() const { return m_value & 1; }
    int isTypeRead() const { return !(m_value & 1); }
    int isLanguageUsed() const { return !(m_value >> 1 & 1); }
    int isUnaccented() const { return !(m_value >> 2 & 1); }
    int isRussianSkipped() const { return m_value >> 3 & 1; }

    unsigned m_value;
};

void selectNameLanguage(SGdbNameOptions options, const char *&name, char *language) __asm__("FUN_0924cd1c");
void unaccentName(char *name, int isUnicode) __asm__("FUN_092504a4");

#endif
