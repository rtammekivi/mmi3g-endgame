#ifndef CSTREETINFOLIST_H
#define CSTREETINFOLIST_H

#pragma interface

#include "CHBString.h"

struct CStreetInfo {
    enum Type {
        Reserved = 0x0,
        StreetName = 0x1,
        ExitNumber = 0x2,
        NormalInfo = 0x3,
        StreetNo = 0x4,
        StreetDir = 0x5,
        StreetPost = 0x6,
        StreetPre = 0x7,
        Country = 0x1001,
        State = 0x1002,
        UnknownStreet = 0x2000,
        NoStreetname = 0x2001,
        Motorway = 0x2002,
        MotorwayExit = 0x2003,
        NationalRoad = 0x2004,
        NationalRoadExit = 0x2005,
        EURoad = 0x2006,
        EURoadExit = 0x2007,
        Regionalroad = 0x2008,
        LocalRoad = 0x200a,
        Freeway = 0x200b,
        FreewayExit = 0x200c,
        StateRoute = 0x2080,
        Interstate = 0x2081,
        TurnTo = 0x3000,
        FromInfo = 0x3001
    };

    const char *typeName(int type) const __asm__("FUN_08340b70");
    CHBString toString() const __asm__("FUN_08340d10");

    int m_type;
    CHBString m_text;
};

struct CStreetDescription {
#ifdef CSTREETDESCRIPTION_OUT_OF_LINE
    CStreetDescription();
    ~CStreetDescription();

#endif
    CHBString m_exitNumber;
    CHBString m_streetNumber;
    CHBString m_street;
    CHBString m_direction;
    CHBString m_country;
    CHBString m_state;
    int m_roadClass;
};

class CStreetInfoList {
public:
    const CStreetInfo &operator[](int index) const __asm__("FUN_08340e94");
    int operator==(const CStreetInfoList &other) const __asm__("FUN_08341368");

    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CStreetInfo *m_infos;
    CStreetInfo m_default;
};

class CStreetInfoMessage : public CStreetInfoList {
public:
    const CStreetInfoList &infos() const __asm__("FUN_08340e30");
    int getRoadClass() const __asm__("FUN_08340ecc");
    CHBString getText(int type) const __asm__("FUN_08340ff0");
    void getDescription(CStreetDescription &description) const __asm__("FUN_08341064");
    CHBString toString() const __asm__("FUN_083411ac");
    int operator==(const CStreetInfoMessage &other) const __asm__("FUN_08341394");

    unsigned short m_id;
};

#endif
