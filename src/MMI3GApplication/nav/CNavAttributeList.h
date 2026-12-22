#ifndef CNAVATTRIBUTELIST_H
#define CNAVATTRIBUTELIST_H

#include "CNavTelegram.h"

class CNavAttribute {
public:
    enum Type {
        None = 0,
        Int32 = 2,
        Int16 = 3,
        Int8 = 4,
        UInt32 = 5,
        UInt16 = 6,
        Date = 8,
        Time = 9,
        Float = 10,
        Pointer = 11,
        Bool = 12,
        Enum = 13,
        Range = 16,
        Handle = 17,
        SByte = 24,
        Short = 25,
        UByte = 26,
        Word = 27,
        Byte = 28,
        Flag = 29
    };

    CNavAttribute() __asm__("FUN_08f35502");
    int type() const __asm__("FUN_08f3551c");
    int bits() const __asm__("FUN_08f3552c");
    int valueOf(int isUpper) const __asm__("FUN_08f35778");
    int compact() __asm__("FUN_08f357fc");

private:
    Type m_type;
    union {
        int m_int;
        unsigned int m_word;
        short m_short;
        unsigned short m_ushort;
        signed char m_char;
        unsigned char m_byte;
        long long m_wide;
    };
};

int bitCount(int value) __asm__("FUN_08f35704");
int bitCount(unsigned int value) __asm__("FUN_08f35748");

class CNavAttributeList {
public:
    int isEmpty() const __asm__("FUN_08f35580");
    CNavAttribute first() const __asm__("FUN_08f35594");
    void removeFirst() __asm__("FUN_08f355d8");

private:
    int m_0;
    CNavAttribute *m_attributes;
    int m_count;
};

class CNavAttributeTelegram : public CNavTelegram {
public:
    int encode() __asm__("FUN_08f34da4");
    void putAttributes() __asm__("FUN_08f35628");

private:
    int m_number;
    const char *m_name;
    int m_40[27];
    CNavAttributeList m_attributes;
};

#endif
