#ifndef CSWDLSTRING_H
#define CSWDLSTRING_H

#pragma interface

#include "CHBString.h"

class CSwdlString : public CHBString {
public:
    CSwdlString();
    CSwdlString(const char *s);
    CSwdlString(const CHBString &s);
    CSwdlString(const CSwdlString &s);
    ~CSwdlString();
    CSwdlString &operator=(const CSwdlString &s) __asm__("FUN_08609dd0");
    CSwdlString &operator+=(const CSwdlString &s) __asm__("FUN_08609df0");
    CSwdlString &operator+=(int value) __asm__("FUN_086e3d10");
    CSwdlString &operator+=(unsigned value) __asm__("FUN_086e3a00");
    CSwdlString &append(const CSwdlString &s) __asm__("FUN_08609cd4");
    CSwdlString &operator<<(const CSwdlString &s) __asm__("FUN_08609df0");
    CSwdlString &operator<<(int value) __asm__("FUN_086e3d10");
    CSwdlString &operator<<(unsigned value) __asm__("FUN_086e3a00");
    bool operator==(const char *s) const __asm__("FUN_08609d2c");
    bool operator==(const CSwdlString &s) const __asm__("FUN_08609cf4");
    CSwdlString substr(int from, int to) const __asm__("FUN_08609bb0");
    CSwdlString substr(int from) const __asm__("FUN_08609c34");
    CSwdlString replaced(char from, char to) const __asm__("FUN_086e3844");
    CSwdlString replaced(const CSwdlString &from, const CSwdlString &to) const __asm__("FUN_086e3924");
    CSwdlString &setDecimal(int decimal) __asm__("FUN_08609dbc");
    CSwdlString &setWidth(int width) __asm__("FUN_086e4020");
    bool operator!=(const char *s) const __asm__("FUN_08609d74");
    bool operator!=(const CSwdlString &s) const __asm__("FUN_08609d08");
    void trim() __asm__("FUN_08651420");
    CSwdlString trimmed() const __asm__("FUN_08609e5c");
    int at(int i) const __asm__("FUN_08609e48");
    int charAt(int i) const __asm__("FUN_086e3694");
    int lastIndexOf(const CSwdlString &s) const __asm__("FUN_08609b40");
    CSwdlString toUpper() const __asm__("FUN_086e353c");
    CSwdlString toLower() const __asm__("FUN_086e34c8");
    int startsWith(const CSwdlString &s, int from = 0) const __asm__("FUN_086e35b0");
    int endsWith(const CSwdlString &s) const __asm__("FUN_086e3630");
    int indexOf(const CSwdlString &s, int from = 0) const __asm__("FUN_086e37c4");
    int find(const CSwdlString &s, int from) const __asm__("FUN_086e3724");
    int compare(const CSwdlString &s, int ignoreCase) const __asm__("FUN_086e36d8");
    int length() const __asm__("FUN_08609b70");
    int isEmpty() const __asm__("FUN_08609c70");
    const char *c_str() const __asm__("FUN_08609c86");
    const CHBString &toHBString() const __asm__("FUN_08609d1c");

private:
    int m_decimal;
    int m_width;
};

CSwdlString operator+(const CSwdlString &a, const CSwdlString &b) __asm__("FUN_08609c98");

#endif
