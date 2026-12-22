#ifndef CMANEUVERINFO_H
#define CMANEUVERINFO_H

#pragma interface

#include "CManeuverListCalculator.h"

class CSignTexts {
public:
    int assign(const void *texts) __asm__("FUN_0821eb28");

private:
    int m_data[86];
};

class CManeuverSign : public CSignTexts {
public:
    CManeuverSign();
};

class CTextAddress {
public:
    CTextAddress();

private:
    int m_data[3];
};

class CNavText {
public:
    CNavText();

private:
    int m_data[40];
};

struct SManeuverReference {
    SManeuverReference()
    {
        m_longitude = 0;
        m_latitude = 0;
        m_8 = 0;
        m_12 = 0;
        m_16 = 0;
        m_distance = 0;
        m_direction = -1;
        m_number = 0;
        m_28 = 1;
    }

    int m_longitude;
    int m_latitude;
    int m_8;
    int m_12;
    int m_16;
    int m_distance;
    short m_direction;
    short m_number;
    int m_28;
};

class CManeuverInfo : public SManeuverReference {
public:
    CManeuverInfo();

    void assign(const CListManeuver *maneuver) __asm__("FUN_0821eb60");
    int readTexts(const CManeuverRouteList *list) __asm__("FUN_0821ebe0");

private:
    CManeuverSign m_sign;
    short m_hasSign;
    CTextAddress m_address;
    CNavText m_text;
};

#endif
