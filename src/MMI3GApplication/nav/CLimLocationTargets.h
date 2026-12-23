#ifndef CLIMLOCATIONTARGETS_H
#define CLIMLOCATIONTARGETS_H

#pragma interface

#include "CLimLocationSearch.h"

struct SLimNames {
    enum { MaximumNames = 32 };

    short m_count;
    unsigned m_names[MaximumNames];
};

struct SLimNameTarget {
    enum Kind { House = 3, Crossing = 4, Place = 11 };

    SLimNames m_names;
    SLimNames m_crossings;
    int m_houseNumber;
    SNavPoint m_position;
    int m_radius;
    int m_kind;
    SNavPoint m_center;
};

struct SRouteOption {
    enum { Criteria = 8 };

    char m_0[3];
    char m_flags;
    char m_mode;
    char m_isShort;
    char m_6;
    char m_criteria[Criteria];
    char m_15[8];
};

int fillStreetTarget(const CLimLocation *location, SLimNameTarget *target) __asm__("FUN_08f09e00");
void readRouteOptions(const int *options, int amount, SRouteOption *result) __asm__("FUN_08f0a030");
int fillPlaceTarget(const CLimLocation *location, SLimNameTarget *target) __asm__("FUN_08f0ad30");
int fillPoiTarget(const CLimLocation *location, SLimNameTarget *target) __asm__("FUN_08f0ae68");

#endif
