#ifndef CSWDLTYPES_H
#define CSWDLTYPES_H

#include "CHBString.h"

void hbAssert(int line, const char *file) __asm__("FUN_08084cfc");

class CSwdlStringList {
public:
    CSwdlStringList();
    CSwdlStringList(const CSwdlStringList &list);
    ~CSwdlStringList();
    int count() const { return m_count; }
    const CHBString &operator[](int i) const __asm__("FUN_0806c590");
    const CHBString &at(int i) const __asm__("FUN_0860eaf8");
    CHBString &operator[](int i) __asm__("FUN_080643b4");
    CSwdlStringList &operator=(const CSwdlStringList &list) __asm__("FUN_080b1208");
    int operator==(const CSwdlStringList &list) const __asm__("FUN_081d7d04");
    void append(const CHBString &value) __asm__("FUN_08064d54");
    int indexOf(const CHBString &value) const __asm__("FUN_080af8b8");
    void remove(int first, int last) __asm__("FUN_080b4860");
    void removeValue(const CHBString &value) __asm__("FUN_0830aa4c");
    void clear() __asm__("FUN_0806e1c4");
    void squeeze() __asm__("FUN_0807b074");

private:
    int m_count;
    int m_capacity;
    CHBString *m_data;
    CHBString m_default;
};

class CSwdlIntList {
public:
    CSwdlIntList();
    CSwdlIntList(const CSwdlIntList &list);
    ~CSwdlIntList();
    int count() const { return m_count; }
    int operator==(const CSwdlIntList &list) const __asm__("FUN_0860e960");
    const int &operator[](int i) const __asm__("FUN_080d3950");
    const int &at(int i) const __asm__("FUN_0860de48");
    int &value(int i) __asm__("FUN_0806baf8");
    const int &state(int i) const __asm__("FUN_080a0610");
    void append(const int &value) __asm__("FUN_0806bec8");

private:
    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
};

class CSwdlUnsignedList {
public:
    CSwdlUnsignedList();
    ~CSwdlUnsignedList();
    int count() const { return m_count; }
    void append(const unsigned &value) __asm__("FUN_0806dfe8");
    int indexOf(const unsigned &value) const __asm__("FUN_08080b28");

private:
    int m_count;
    int m_capacity;
    unsigned *m_data;
    unsigned m_default;
};

class CSwdlByteList {
public:
    CSwdlByteList();
    CSwdlByteList(const CSwdlByteList &list);
    ~CSwdlByteList();
    int count() const { return m_count; }
    const unsigned char &operator[](int i) const __asm__("FUN_08085ec0");
    unsigned char &at(int i) __asm__("FUN_08085ef4");
    CSwdlByteList &operator=(const CSwdlByteList &list) __asm__("FUN_08086194");
    void append(const unsigned char &value) __asm__("FUN_08066ae0");
    void remove(int first, int last) __asm__("FUN_08412a04");

private:
    int m_count;
    int m_capacity;
    unsigned char *m_data;
    unsigned char m_default;
};

class CSwdlBuffer {
public:
    signed char operator[](int i) const { return at(i); }
    signed char &at(int i) const __asm__("FUN_0832be04");
    int count() const { return m_count; }

private:
    int m_count;
};

class CSwdlString {
public:
    CSwdlString();
    CSwdlString(const char *s);
    CSwdlString(const CHBString &s);
    CSwdlString(const CSwdlString &s);
    ~CSwdlString();
    int isEmpty() const __asm__("FUN_08609c70");
    bool operator==(const CSwdlString &s) const __asm__("FUN_08609cf4");
    bool operator==(const char *s) const __asm__("FUN_08609d2c");
    CSwdlString &operator=(const CSwdlString &s) __asm__("FUN_08609dd0");
    CSwdlString &operator+=(const CSwdlString &s) __asm__("FUN_08609cd4");
    CSwdlString &append(const CSwdlString &s) __asm__("FUN_08609df0");
    CSwdlString &append(unsigned value) __asm__("FUN_086e3a00");
    CSwdlString &append(int value) __asm__("FUN_086e3d10");
    bool operator!=(const char *s) const __asm__("FUN_08609d74");
    bool operator!=(const CSwdlString &s) const __asm__("FUN_08609d08");
    CSwdlString mid(int pos) const __asm__("FUN_08609c34");
    CSwdlString mid(int pos, int count) const __asm__("FUN_08609bb0");
    CSwdlString toUpper() const __asm__("FUN_086e353c");
    CSwdlString toLower() const __asm__("FUN_086e34c8");
    char at(int i) const __asm__("FUN_086e3694");
    CSwdlString &setFormat(int format) __asm__("FUN_08609dbc");
    int length() const __asm__("FUN_08609b70");
    int startsWith(const CSwdlString &s) const __asm__("FUN_086e3630");
    int compare(const CSwdlString &s, int ignoreCase) const __asm__("FUN_086e36d8");
    CSwdlString trimmed() const __asm__("FUN_08609e5c");
    int contains(const CSwdlString &s, int from) const __asm__("FUN_086e35b0");
    int indexOf(const CSwdlString &s) const __asm__("FUN_08609b40");
    CSwdlString replaced(const CSwdlString &from, const CSwdlString &to) const __asm__("FUN_086e3924");
    int indexOf(const CSwdlString &s, int from) const __asm__("FUN_086e37c4");
    int lastIndexOf(const CSwdlString &s, int from) const __asm__("FUN_086e3724");
    CSwdlString devicePath() const __asm__("FUN_0863ba08");
    const CHBString &string() const __asm__("FUN_08609d1c");
    const char *c_str() const __asm__("FUN_08609c86");

private:
    CHBString m_string;
    int m_4;
    int m_8;
};

class CSwdlDeviceName : public CSwdlString {
public:
    CHBString toString() const __asm__("FUN_086237c8");
};

static inline CSwdlString toSwdlString(const CHBString &s)
{
    return CSwdlString(s);
}

CSwdlString operator+(const CSwdlString &a, const CSwdlString &b) __asm__("FUN_08609c98");

#endif
