#ifndef CSWSTRING_H
#define CSWSTRING_H

#pragma interface

#include "CHBString.h"

class CSWString {
public:
    CSWString();
    CSWString(const char *text);
    CSWString(const CHBString &other);
    CSWString(const CSWString &other);
    ~CSWString();
    int length() const __asm__("FUN_08609b70");
    bool empty() const __asm__("FUN_08609c70");
    const char *c_str() const __asm__("FUN_08609c86");
    const CHBString &str() const __asm__("FUN_08609d1c");
    int at(int index) const __asm__("FUN_08609e48");
    char charAt(int index) const __asm__("FUN_086e3694");
    CSWString from(int index) const __asm__("FUN_08609c34");
    CSWString middle(int from, int to) const __asm__("FUN_08609bb0");
    CSWString replace(const CSWString &from, const CSWString &to) const __asm__("FUN_086e3924");
    bool operator!=(const char *text) const __asm__("FUN_08609d74");
    bool operator!=(const CSWString &other) const __asm__("FUN_08609d08");
    bool operator==(const CSWString &other) const __asm__("FUN_08609cf4");
    bool operator==(const char *text) const __asm__("FUN_08609d2c");
    CSWString &operator=(const CSWString &other) __asm__("FUN_08609dd0");
    CSWString &operator+=(const CSWString &other) __asm__("FUN_08609df0");
    CSWString &append(const CSWString &other) __asm__("FUN_08609cd4");
    CSWString &operator<<(const CSWString &other) __asm__("FUN_08609df0");
    CSWString &operator<<(unsigned value) __asm__("FUN_086e3a00");
    CSWString &operator<<(int value) __asm__("FUN_086e3d10");
    CSWString &operator<<(unsigned long long value) __asm__("FUN_086e3b84");
    CSWString &operator<<(long long value) __asm__("FUN_086e3e94");
    CSWString &setWidth(int width) __asm__("FUN_08609dbc");
    CSWString &setHex(int isHex) __asm__("FUN_086e4020");

private:
    CHBString m_string;
    int m_width;
    int m_precision;
};

CSWString operator+(const CSWString &left, const CSWString &right) __asm__("FUN_08609c98");

#endif
