#ifndef CHBPARANUMBERINFO_H
#define CHBPARANUMBERINFO_H

#pragma interface

enum CHBParaNumberType {
    NUMBER_UINT8 = 1,
    NUMBER_INT8 = 2,
    NUMBER_UINT16 = 3,
    NUMBER_INT16 = 4,
    NUMBER_UINT32 = 5,
    NUMBER_INT32 = 6
};

union CHBParaNumberValue {
    unsigned char m_uint8;
    signed char m_int8;
    unsigned short m_uint16;
    short m_int16;
    unsigned m_uint32;
    int m_int32;
};

class CHBParaNumberInfo {
public:
    virtual ~CHBParaNumberInfo();

    int type() const { return m_type; }
    unsigned size() const __asm__("FUN_0809c500");
    void setDefaultRange(int type) __asm__("FUN_0809bf84");
    int setRange(signed char min, signed char max) __asm__("FUN_0809c04c");
    int setRange(unsigned char min, unsigned char max) __asm__("FUN_0809c110");
    int setRange(short min, short max) __asm__("FUN_0809c1dc");
    int setRange(unsigned short min, unsigned short max) __asm__("FUN_0809c2a0");
    int setRange(int min, int max) __asm__("FUN_0809c36c");
    int setRange(unsigned min, unsigned max) __asm__("FUN_0809c41c");
    int isInRange(signed char value) const
    {
        int inRange = 0;
        if (m_min.m_int8 <= value && m_max.m_int8 >= value)
            inRange = 1;
        return inRange;
    }
    int isInRange(unsigned char value) const
    {
        int inRange = 0;
        if (m_min.m_uint8 <= value && m_max.m_uint8 >= value)
            inRange = 1;
        return inRange;
    }
    int isInRange(short value) const
    {
        int inRange = 0;
        if (m_min.m_int16 <= value && m_max.m_int16 >= value)
            inRange = 1;
        return inRange;
    }
    int isInRange(unsigned short value) const
    {
        int inRange = 0;
        if (m_min.m_uint16 <= value && m_max.m_uint16 >= value)
            inRange = 1;
        return inRange;
    }
    int isInRange(int value) const
    {
        int inRange = 0;
        if (value >= m_min.m_int32 && value <= m_max.m_int32)
            inRange = 1;
        return inRange;
    }
    int isInRange(unsigned value) const
    {
        int inRange = 0;
        if (value >= m_min.m_uint32 && value <= m_max.m_uint32)
            inRange = 1;
        return inRange;
    }

    int m_type;
    CHBParaNumberValue m_max;
    CHBParaNumberValue m_min;
};

#endif
