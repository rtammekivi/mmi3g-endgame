#ifndef CASWDLSTRING_H
#define CASWDLSTRING_H

#include "CHBString.h"

class CASWDLString {
public:
    CASWDLString();
    CASWDLString(const char *s);
    CASWDLString(const CASWDLString &s);
#ifdef CASWDLSTRING_FROM_CHARACTER
    explicit CASWDLString(char c);
#endif
#ifdef CASWDLSTRING_FROM_TEXT
    CASWDLString(const CHBString &s);
#endif
    ~CASWDLString();
    const char *c_str() const __asm__("FUN_08609c86");
    int length() const __asm__("FUN_08609b70");
    int isEmpty() const __asm__("FUN_08609c70");
    const CHBString &text() const __asm__("FUN_08609d1c");
    int find(const CASWDLString &s) const __asm__("FUN_08609b40");
    CASWDLString mid(int from) const __asm__("FUN_08609c34");

    CHBString m_text;
    int m_4;
    int m_8;
};

#endif
