#ifndef NAVSTREAMVALUES_H
#define NAVSTREAMVALUES_H

#include "navStreamObject.h"

#pragma interface

void writeSignedByte(CNavDataBuffer *buffer, signed char value) __asm__("FUN_08df0460");
void writeSignedShort(CNavDataBuffer *buffer, short value) __asm__("FUN_08df04e8");

class CNavValueBase {
public:
    CNavValueBase();
};

class CNavManeuverValue : public CNavValueBase {
public:
    CNavManeuverValue();
    virtual ~CNavManeuverValue();
    virtual bool read(CNavDataBuffer &buffer);
    virtual bool write(CNavDataBuffer &buffer) const __asm__("FUN_08e3cde4");

private:
    int m_kind;
    unsigned char m_width;
    unsigned char m_height;
    short m_angle;
    unsigned char m_type;
    signed char m_level;
};

class CNavDateTimeValue : public CNavValueBase {
public:
    CNavDateTimeValue();
    virtual ~CNavDateTimeValue();
    virtual bool read(CNavDataBuffer &buffer);
    virtual bool write(CNavDataBuffer &buffer) const __asm__("FUN_08e3ea28");

private:
    unsigned short m_validParam;
    unsigned short m_year;
    unsigned char m_month;
    unsigned char m_day;
    unsigned char m_hour;
    unsigned char m_minute;
    unsigned char m_second;
    signed char m_13;
    signed char m_14;
    signed char m_15;
    signed char m_16;
    signed char m_17;
    signed char m_18;
    unsigned char m_19;
};

class CNavDateValue : public CNavValueBase {
public:
    CNavDateValue();
    virtual ~CNavDateValue();
    virtual bool read(CNavDataBuffer &buffer);
    virtual bool write(CNavDataBuffer &buffer) const __asm__("FUN_08e3ec74");

private:
    unsigned short m_year;
    unsigned char m_month;
    unsigned char m_day;
};

class CNavTimeValue : public CNavValueBase {
public:
    CNavTimeValue();
    virtual ~CNavTimeValue();
    virtual bool read(CNavDataBuffer &buffer);
    virtual bool write(CNavDataBuffer &buffer) const __asm__("FUN_08e3f368");

private:
    unsigned char m_hour;
    unsigned char m_minute;
    unsigned char m_second;
};

#endif
