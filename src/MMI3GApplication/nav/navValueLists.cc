/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN12CNavPositionC1ERKiS1_=0x080c0750 _ZN12CNavPositionD1Ev=0x0834043a _ZN16CHmiValueElementC1Ev=0x0833ca18 _ZN16CHmiValueElementD1Ev=0x0833caf4 */
#include "CHBString.h"

struct CNavPosition {
    CNavPosition(const int &longitude, const int &latitude);
    ~CNavPosition();
    CNavPosition &operator=(const CNavPosition &other) __asm__("FUN_08340678");
    int m_0[2];
};

struct CNavValueElement {
    CHBString m_data;
    int m_isValidDestination;
    int m_toReference;
    int m_realDistance;
    int m_criterionNumber;
    int m_subIconIndex;
    int m_longitude;
    int m_latitude;
    CHBString m_countryAbbreviation;
    int m_36;
    int m_40;
    int m_additionalFlags;
    int m_iconIndex;
    CHBString m_town;
    CHBString m_street;
};

class CNavValueElementList {
public:
    int count() const { return m_count; }
    const CNavValueElement &operator[](int index) const __asm__("FUN_085cd22c");

private:
    int m_count;
};

struct CHmiValueElement {
    CHmiValueElement();
    ~CHmiValueElement();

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

class CHmiValueElementList {
public:
    void clear() __asm__("FUN_085cd564");
    void append(const CHmiValueElement &element) __asm__("FUN_08140a98");
};

struct CNavManeuverElement {
    int m_element;
    signed char m_direction;
    signed char m_attribute;
};

class CHmiManeuverElementList {
public:
    int count() const __asm__("FUN_0833fac0");
    const CNavManeuverElement &at(int index) const __asm__("FUN_0833fbf4");
};

class CNavManeuverElementList {
public:
    void resize(int count, const CNavManeuverElement &value) __asm__("FUN_085cdda4");
    void append(const CNavManeuverElement &element) __asm__("FUN_08576954");
};

void convertValueList(const CNavValueElementList &from, CHmiValueElementList &to) __asm__("FUN_085cd5e8");
void convertManeuverElements(const CHmiManeuverElementList &from, CNavManeuverElementList &to) __asm__("FUN_085cde20");

void convertValueList(const CNavValueElementList &from, CHmiValueElementList &to)
{
    to.clear();
    for (short i = 0; i < from.count(); i++) {
        CHmiValueElement element;
        element.m_data = from[i].m_data;
        element.m_isValidDestination = from[i].m_isValidDestination;
        element.m_toReference = from[i].m_toReference;
        element.m_realDistance = from[i].m_realDistance;
        element.m_criterionNumber = from[i].m_criterionNumber;
        element.m_countryAbbreviation = from[i].m_countryAbbreviation;
        element.m_position = CNavPosition(from[i].m_longitude, from[i].m_latitude);
        element.m_iconIndex = from[i].m_iconIndex;
        element.m_subIconIndex = from[i].m_subIconIndex;
        element.m_town = from[i].m_town;
        element.m_street = from[i].m_street;
        to.append(element);
    }
}

void convertManeuverElements(const CHmiManeuverElementList &from, CNavManeuverElementList &to)
{
    to.resize(0, CNavManeuverElement());
    for (short i = 0; i < from.count(); i++) {
        CNavManeuverElement element;
        element.m_element = from.at(i).m_element;
        element.m_direction = from.at(i).m_direction;
        element.m_attribute = from.at(i).m_attribute;
        to.append(element);
    }
}
