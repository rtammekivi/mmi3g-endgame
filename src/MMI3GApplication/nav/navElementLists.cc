/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN12CNavLaneInfoC1Ev=0x085cc16c _ZN15CNavListElementC1Ev=0x08574b88 _ZN15CNavListElementD1Ev=0x08574ba4 */
#include "CHBString.h"

struct CNavLaneInfo {
    CNavLaneInfo();

    unsigned char m_laneType;
    signed char m_direction1;
    int m_attribute1;
    signed char m_direction2;
    int m_attribute2;
    signed char m_direction3;
    int m_attribute3;
    signed char m_direction4;
    int m_attribute4;
    signed char m_direction5;
    int m_attribute5;
    signed char m_direction6;
    int m_attribute6;
    unsigned char m_restriction;
    unsigned char m_recommended;
};

class CHmiLaneInfoList {
public:
    int count() const { return m_count; }
    const CNavLaneInfo &operator[](int index) const __asm__("FUN_080c1678");

private:
    int m_count;
};

class CNavLaneInfoList {
public:
    void clear() __asm__("FUN_085cd920");
    void append(const CNavLaneInfo &info) __asm__("FUN_085cda8c");
};

struct CNavPosition {
    int longitude() const __asm__("FUN_080c0766");
    int latitude() const __asm__("FUN_080c0776");
    int m_0[2];
};

struct CHmiListElement {
    CHBString m_data;
    int m_isValidDestination;
    int m_toReference;
    int m_12;
    int m_16;
    int m_realDistance;
    int m_criterionNumber;
    int m_28;
    int m_32;
    CNavPosition m_position;
    CHBString m_countryAbbreviation;
    CHBString m_town;
    int m_subIconIndex;
    int m_56;
    CHBString m_street;
    int m_iconIndex;
};

class CHmiListElementList {
public:
    int count() const { return m_count; }
    const CHmiListElement &operator[](int index) const __asm__("FUN_08132350");

private:
    int m_count;
};

struct CNavListElement {
    CNavListElement();
    ~CNavListElement();

    CHBString m_data;
    int m_isValidDestination;
    int m_toReference;
    int m_realDistance;
    int m_criterionNumber;
    int m_subIconIndex;
    int m_longitude;
    int m_latitude;
    CHBString m_countryAbbreviation;
    int m_28;
    int m_32;
    int m_additionalFlags;
    int m_iconIndex;
    CHBString m_town;
    CHBString m_street;
};

class CNavListElementList {
public:
    void clear() __asm__("FUN_085ce2a0");
    void append(const CNavListElement &element) __asm__("FUN_08593398");
};

void convertLaneInfo(const CHmiLaneInfoList &from, CNavLaneInfoList &to) __asm__("FUN_085cdaa8");
void convertListElements(const CHmiListElementList &from, CNavListElementList &to) __asm__("FUN_085ce2dc");

void convertLaneInfo(const CHmiLaneInfoList &from, CNavLaneInfoList &to)
{
    to.clear();
    for (unsigned char i = 0; i < from.count(); i++) {
        CNavLaneInfo info;
        info.m_laneType = from[i].m_laneType;
        info.m_direction1 = from[i].m_direction1;
        info.m_attribute1 = from[i].m_attribute1;
        info.m_direction2 = from[i].m_direction2;
        info.m_attribute2 = from[i].m_attribute2;
        info.m_direction3 = from[i].m_direction3;
        info.m_attribute3 = from[i].m_attribute3;
        info.m_direction4 = from[i].m_direction4;
        info.m_attribute4 = from[i].m_attribute4;
        info.m_direction5 = from[i].m_direction5;
        info.m_attribute5 = from[i].m_attribute5;
        info.m_direction6 = from[i].m_direction6;
        info.m_attribute6 = from[i].m_attribute6;
        info.m_restriction = from[i].m_restriction;
        info.m_recommended = from[i].m_recommended;
        to.append(info);
    }
}

void convertListElements(const CHmiListElementList &from, CNavListElementList &to)
{
    to.clear();
    for (short i = 0; i < from.count(); i++) {
        CNavListElement element;
        element.m_data = from[i].m_data;
        element.m_isValidDestination = from[i].m_isValidDestination;
        element.m_toReference = from[i].m_toReference;
        element.m_realDistance = from[i].m_realDistance;
        element.m_criterionNumber = from[i].m_criterionNumber;
        element.m_longitude = from[i].m_position.longitude();
        element.m_latitude = from[i].m_position.latitude();
        element.m_28 = from[i].m_28;
        element.m_32 = from[i].m_32;
        element.m_countryAbbreviation = from[i].m_countryAbbreviation;
        element.m_town = from[i].m_town;
        element.m_street = from[i].m_street;
        element.m_additionalFlags = 0;
        element.m_subIconIndex = from[i].m_subIconIndex;
        if (from[i].m_iconIndex != 0)
            element.m_iconIndex = from[i].m_iconIndex;
        else
            element.m_iconIndex = from[i].m_criterionNumber;
        to.append(element);
    }
}
