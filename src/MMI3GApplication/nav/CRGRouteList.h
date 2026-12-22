#ifndef NAV_CRGROUTELIST_H
#define NAV_CRGROUTELIST_H

struct SRouteElement {
    unsigned int m_id;
    unsigned int m_4;
    unsigned int m_attributes;
    unsigned int m_12;
    unsigned int m_direction;
};

struct SRouteFlags {
    unsigned short m_0 : 3;
    unsigned short m_kind : 4;
    unsigned short m_7 : 1;
    unsigned short m_road100 : 1;
    unsigned short m_ramp : 2;
    unsigned short m_11 : 2;
    unsigned short m_motorway : 1;
    unsigned short m_14 : 2;
    unsigned short m_guidance1 : 1;
    unsigned short m_guidance2 : 1;
    unsigned short m_guidance4 : 1;
    unsigned short m_19 : 3;
    unsigned short m_guidance40 : 1;
    unsigned short m_23 : 1;
    unsigned short m_guidance100 : 1;
    unsigned short m_25 : 7;
};

struct SRouteAttributes {
    char m_data[4];
};

class CRGRouteList {
public:
    typedef int (*ElementTest)(const SRouteElement *element);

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
};

#endif
