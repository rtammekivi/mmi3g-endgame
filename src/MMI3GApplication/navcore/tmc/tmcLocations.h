#ifndef TMCLOCATIONS_H
#define TMCLOCATIONS_H

#include "tmcMessage.h"

enum {
    TMC_COORDINATE_FIRST = 0x23,
    TMC_COORDINATE_SECOND = 0xc4
};

typedef struct TmcCoordinates {
    int m_x;
    int m_y;
    short m_reserved8;
    unsigned short m_angle;
} TmcCoordinates;

typedef struct TmcLocation {
    short m_reserved0;
    unsigned short m_code;
    unsigned short m_type;
    unsigned short m_next;
    unsigned short m_previous;
    unsigned short m_line;
    unsigned short m_area;
    short m_reserved14;
    unsigned m_roadNumber;
    int m_reserved20;
    unsigned m_name;
    int m_reserved28;
    int m_previousDistance;
    int m_nextDistance;
} TmcLocation;

typedef struct TmcLocationName {
    unsigned char m_country;
    unsigned char m_table;
    unsigned short m_code;
    unsigned short m_line;
    unsigned short m_negative;
    unsigned short m_positive;
    unsigned short m_previous;
    unsigned short m_next;
    short m_reserved14;
    unsigned m_roadNumber;
    int m_reserved20;
    unsigned m_name;
    unsigned m_secondName;
    int m_reserved32[2];
    char m_reserved40;
    signed char m_flags;
    unsigned short m_class;
    unsigned short m_type;
    unsigned short m_subtype;
} TmcLocationName;

int tmcAffectedLocations(const TmcMessage *message, int mode, unsigned short *locations, unsigned short *flags, int capacity,
                         int reverse) __asm__("FUN_0824caf4");
int tmcReadLocation(unsigned countryCode, unsigned tableNumber, unsigned location, TmcLocation *data)
    __asm__("FUN_0824d7f0");
int tmcReadCoordinates(unsigned countryCode, unsigned tableNumber, unsigned location, TmcCoordinates *first,
                       TmcCoordinates *second) __asm__("FUN_0824d8f8");
int tmcLocationNames(const TmcMessage *message, TmcLocationName *names, unsigned capacity) __asm__("FUN_0824e504");
int tmcIsRoad(unsigned short type) __asm__("FUN_08275a24");
int tmcIsArea(unsigned short type) __asm__("FUN_08275a50");
int tmcSplitType(int type, unsigned short *locationClass, unsigned short *locationType, unsigned short *subtype)
    __asm__("FUN_08275a7c");
int tmcReadText(unsigned countryCode, unsigned tableNumber, unsigned text, char *buffer, unsigned size)
    __asm__("FUN_08277504");

static __inline__ TmcCoordinates *tmcAffectedCoordinates(const unsigned short flags, TmcCoordinates *const first,
                                                         TmcCoordinates *const second)
{
    if (flags & TMC_COORDINATE_FIRST)
        return first;
    if (flags & TMC_COORDINATE_SECOND)
        return second;
    return 0;
}

#endif
