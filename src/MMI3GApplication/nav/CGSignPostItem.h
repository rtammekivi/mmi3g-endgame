#ifndef CGSIGNPOSTITEM_H
#define CGSIGNPOSTITEM_H

#pragma interface

#include "CHBList.h"
#include "CHBString.h"

enum ESignPostElementType {
    SPET_STREETNAME = 1,
    SPET_EXITNUMBER = 2,
    SPET_NORMALINFO = 3,
    SPET_STREETNUMBER = 4,
    SPET_COMPASS = 5,
    SPET_POSTFIX = 6,
    SPET_ROADICON = 7,
    SPET_STATE = 8,
    SPET_SUFFIX = 9,
    SPET_COUNTRYCODE = 0x1001,
    SPET_STATECODE = 0x1002,
    SPET_ROADTYPE = 0x2000,
    SPET_MOTORWAY = 0x2001,
    SPET_MOTORWAYEXIT = 0x2002,
    SPET_NATIONALROAD = 0x2003,
    SPET_NATIONALROADEXIT = 0x2004,
    SPET_EUROPEANROAD = 0x2005,
    SPET_EUROPEANROADEXIT = 0x2006,
    SPET_REGIONALROAD = 0x2007,
    SPET_LOCALROAD = 0x2008,
    SPET_STATEROUTE = 0x200a,
    SPET_FREEWAYEXIT = 0x200b,
    SPET_FREEWAYINTERSECTION = 0x200c,
    SPET_INTERSTATE = 0x2080,
    SPET_INTERSTATEEXIT = 0x2081,
    SPET_TURNTO = 0x3000,
    SPET_FROM = 0x3001
};

enum ESignPostRoadType {
    RT_Undefined,
    RT_None,
    RT_Motorway,
    RT_MotorwayExit,
    RT_NationalRoad,
    RT_NationalRoadExit,
    RT_EuropeanRoad,
    RT_EuropeanRoadExit,
    RT_RegionalRoad,
    RT_LocalRoad,
    RT_StateRoute,
    RT_InterState,
    RT_FreewayExit,
    RT_FreewayIntersection
};

enum ESignPostItemType {
    SPIT_Unknown,
    SPIT_StreetName,
    SPIT_NormalSignPostInfo,
    SPIT_ExitSign
};

struct CGSignPostRoadIcon {
    CGSignPostRoadIcon();
#ifdef CGSIGNPOST_INLINE_ICON_DTOR
    ~CGSignPostRoadIcon() {}
#else
    ~CGSignPostRoadIcon();
#endif

    CHBString m_prefix;
    CHBString m_postfix;
    CHBString m_compass;
    CHBString m_state;
    CHBString m_streetNumber;
    CHBString m_suffix;
};

class CGSignPostElement {
public:
    CGSignPostElement(const CGSignPostElement &element);
    virtual ~CGSignPostElement();
    int type() const __asm__("FUN_08336a08");
    const CHBString &text() const __asm__("FUN_08336a18");

private:
    int m_type;
    CHBString m_text;
};

class CGSignPostItem {
public:
    CGSignPostItem();
    virtual ~CGSignPostItem();
    int isEmpty() const __asm__("FUN_08336a5c");
    void clear() __asm__("FUN_08337f8c");
    void add(int type, const CHBString &text) __asm__("FUN_0833812c");
    int elementCount() const __asm__("FUN_08336a4c");
    int hasElement(int type) const __asm__("FUN_08336f4c");
    const CHBString &elementText(int type) const __asm__("FUN_08336fa8");
    const CHBString &exitNumber() const __asm__("FUN_08337050");
    const CHBString &normalInfo() const __asm__("FUN_08337068");
    const CHBString &streetName() const __asm__("FUN_08337080");
    int getRoadIcon(CGSignPostRoadIcon &icon) const __asm__("FUN_08337098");
    CGSignPostRoadIcon roadIcon() const __asm__("FUN_083371e4");
    int hasRoadIcon() const __asm__("FUN_08337218");
    int isTurnTo() const __asm__("FUN_08337270");
    int isFrom() const __asm__("FUN_083372f0");
    ESignPostRoadType roadType() const __asm__("FUN_08337308");
    ESignPostItemType itemType() const __asm__("FUN_08337404");
    void dump() const __asm__("FUN_08337b90");

private:
    CHBList<CGSignPostElement> m_elements;
};

template <> const CGSignPostElement &CHBList<CGSignPostElement>::operator[](int i) const __asm__("FUN_08336f14");

#endif
