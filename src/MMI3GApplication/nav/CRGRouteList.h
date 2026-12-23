#ifndef NAV_CRGROUTELIST_H
#define NAV_CRGROUTELIST_H

#include "navPoint.h"

struct SRouteAttributes {
    unsigned short m_0 : 8;
    unsigned short m_restriction : 2;
    unsigned short m_type : 3;
    unsigned short m_13 : 3;
    unsigned short m_16;
};

struct SRouteElementState {
    unsigned int m_direction : 1;
    unsigned int m_isStreet : 1;
    unsigned int m_isAgainstOneway : 1;
    unsigned int m_isTarget : 1;
    unsigned int m_isTargetWay : 1;
    unsigned int m_5 : 1;
    unsigned int m_heading : 9;
    unsigned int m_15 : 17;
};

struct SRouteElement {
    unsigned int m_id;
    int m_distance;
    union {
        unsigned int m_attributes;
        SRouteAttributes m_attributeBits;
    };
    unsigned int m_12;
    union {
        unsigned int m_direction;
        SRouteElementState m_state;
    };
};

struct SRouteFlags {
    unsigned short m_0 : 3;
    unsigned short m_3 : 1;
    unsigned short m_4 : 1;
    unsigned short m_5 : 2;
    unsigned short m_7 : 1;
    unsigned short m_road100 : 1;
    unsigned short m_ramp : 2;
    unsigned short m_11 : 2;
    unsigned short m_motorway : 1;
    unsigned short m_14 : 2;
    unsigned short m_guidance1 : 1;
    unsigned short m_guidance2 : 1;
    unsigned short m_guidance4 : 1;
    unsigned short m_guidance8 : 1;
    unsigned short m_20 : 2;
    unsigned short m_guidance40 : 1;
    unsigned short m_guidance80 : 1;
    unsigned short m_guidance100 : 1;
    unsigned short m_25 : 7;
};

class CRGElementStore {
public:
    CRGElementStore();

    int m_0;
    SRouteElement m_elements[4096];
};

class CRGRouteIds {
public:
    CRGRouteIds();

    int m_0[4];
};

class CRGRouteHistory {
public:
    CRGRouteHistory();

    int m_0[14];
};

class CRGRouteList : public CRGElementStore {
public:
    typedef int (*ElementTest)(const SRouteElement *element);

    CRGRouteList(int first, int second, int third);

    int readPosition(SNavPoint *position) __asm__("FUN_08297434");
    int readStart(SNavPoint *position) __asm__("FUN_08297478");
    int checkCount(int first, int last) __asm__("FUN_08297534");
    int checkFirst(int index) __asm__("FUN_08297590");
    int count() __asm__("FUN_08297724");
    int isSpecial(int index) __asm__("FUN_082981ec");
    int isInsideTown(int index) __asm__("FUN_08298308");
    int isOutsideTown(int index) __asm__("FUN_08298380");
    int isFast(int index) __asm__("FUN_08298924");
    int length(int index) __asm__("FUN_08298a14");
    int elementId(int index) __asm__("FUN_08298b58");
    void copyIds(int first, int last, void *target) __asm__("FUN_08298b90");
    int streetId(int index) __asm__("FUN_08298b18");
    int isEnd(int index) __asm__("FUN_08298c28");
    int isStreetChange(const int *street, int index, int limit) __asm__("FUN_08298c68");
    int isValid() const __asm__("FUN_082972a4");
    SRouteElement *element(int index) __asm__("FUN_082972f0");
    SRouteFlags *flags(int index) __asm__("FUN_08297310");
    int checkIndex(int index) __asm__("FUN_08298124");
    int find(int first, int last, unsigned int id) __asm__("FUN_08298150");
    int isMotorwayLike(int index) __asm__("FUN_0829827c");
    int isRoadFlag100(int index) __asm__("FUN_08298344");
    int isJoined(int index) __asm__("FUN_082983c0");
    int isJoined(int first, int last) __asm__("FUN_08298400");
    int isGuidanceFlag2(int index) __asm__("FUN_08298480");
    int hasRoadKind(int index) __asm__("FUN_082984c0");
    int isGuidanceFlag4(int index) __asm__("FUN_082984fc");
    int isRestricted(int index) __asm__("FUN_08298600");
    int isGuidanceFlag100(int index) __asm__("FUN_0829865c");
    int category(int index) __asm__("FUN_08298878");
    SRouteAttributes attributes(int index) __asm__("FUN_082988b8");
    int direction(int index) __asm__("FUN_082989d4");
    int isSkipped(int index) __asm__("FUN_08298d18");
    int next(int index, int limit) __asm__("FUN_08298d5c");
    int all(ElementTest test, int first, int last) __asm__("FUN_08298da4");

    int m_14004;
    int m_first;
    int m_complete;
    int m_14010;
    int m_14014;
    CNavPoint m_start;
    int m_14024;
    CNavPoint m_position;
    short m_14034;
    int m_length;
    int m_1403c;
    int m_14040;
    int m_14044;
    int m_14048;
    int m_1404c;
    int m_14050;
    CRGRouteIds m_ids;
    CRGRouteHistory m_history;
    int m_1409c;
};

#endif
