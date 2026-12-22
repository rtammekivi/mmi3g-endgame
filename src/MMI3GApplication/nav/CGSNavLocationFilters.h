#ifndef CGSNAVLOCATIONFILTERS_H
#define CGSNAVLOCATIONFILTERS_H

#pragma interface
#include "CNavLocation.h"

class CGSNavDescription : public CNavLocation {
public:
    CGSNavDescription(const CNavLocation &location);
};

class CGSNavStateLocation : public CNavLocation {
public:
    CGSNavStateLocation(const CNavLocation &location);
    void filter(CNavLocation &location) __asm__("FUN_08db7ff0");
};

class CGSNavGeoLocation : public CNavLocation {
public:
    CGSNavGeoLocation(const CNavLocation &location);
};

class CGSNavDetailLocation : public CNavLocation {
public:
    CGSNavDetailLocation(const CNavLocation &location);
};

class CGSNavTownFilterLocation : public CNavLocation {
public:
    CGSNavTownFilterLocation(const CNavLocation &location);
    void filter(CNavLocation &location) __asm__("FUN_08dc4a1c");
};

class CGSNavStreetFilterLocation : public CNavLocation {
public:
    CGSNavStreetFilterLocation(const CNavLocation &location);
    void filter(CNavLocation &location) __asm__("FUN_08dc4aa8");
};

class CGSNavRegionLocation : public CNavLocation {
public:
    CGSNavRegionLocation(const CNavLocation &location);
    void filter(CNavLocation &location) __asm__("FUN_08dc5ca4");
};

class CGSNavPoiPositionInserter {
public:
    void insert(CNavLocation &location, const CNavGeoPos &position) __asm__("FUN_08dc4ca0");
};

class CGSNavPositionInserter {
public:
    void insert(CNavLocation &location, const CNavGeoPos &position) __asm__("FUN_08dc4d38");
};

class CGSNavRadiusInserter {
public:
    void insert(CNavLocation &location, const CHBString &radius) __asm__("FUN_08dc4e64");
};

class CGSNavLimitInserter {
public:
    void insert(CNavLocation &location, const CHBString &limit) __asm__("FUN_08dc4dcc");
};

#endif
